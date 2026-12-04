// Hoenn & Seek 2.2-07: scene streaming, the runtime half.
// Design: hoenn-docs/2.2-plan.md, section 5. Data: tools/hoenn/gen_hoenn_pangea.py
// (its header explains zones, neighbours and the checks it runs).
//
// The problem. A map loads at most 64 object templates (OBJECT_EVENT_TEMPLATES_COUNT)
// and a Pangea biome has far more Pokémon than that. Only the ones near you can be
// seen, though, so a streamed map is cut into ZONES, and the templates always hold
// the Pokémon of your zone and of its neighbours (zones close enough that something
// in them could come into view while you stand in yours).
//
// The pool. The generator gives each streamed map's map.json its fixed objects
// first, then POOL SLOTS up to 64: objects running HoennSeek_EventScript_PangeaSlot
// with FLAG_HOENN_PANGEA_POOL_EMPTY, which is set on every map load, so a slot that
// holds nothing never spawns. The ROM header's object count includes the slots,
// which is what makes the engine look at them at all.
//
// A slot's content. The RAM copy of a slot's template (gSaveBlock1Ptr->
// objectEventTemplates[i]) is rewritten to hold a member: graphics, place,
// movement and its day/night flag. Which member it holds is kept in the template's
// own spare u16 (`filler`, always 0 in the ROM): member index + 1, 0 = empty. That
// field is saved with the templates, so a game continued from a save knows what its
// slots hold without anything extra.
//
// The update. HoennPangeaStreamUpdate runs every overworld frame (one hook line in
// src/overworld.c's OverworldBasic, next to 2.1-09's) and does nothing until the
// tile under the camera (gSaveBlock1Ptr->pos, which follows a scripted camera too,
// so a pan streams what it shows) is in another zone or on another map. Then:
//   1. slots whose member's zone isn't wanted any more are emptied (their object is
//      removed if it's out; it's out of view, by the neighbour rule);
//   2. every wanted member not in a slot takes an empty one.
// New members aren't spawned here: they're outside the view, and the engine spawns
// any template that enters the view as the camera moves (TrySpawnObjectEvents).
// Walking, running, cycling, surfing, sliding on ice and scripted moves all move
// the camera, so all of them stream.
//
// Day and night. A day-only member keeps FLAG_DAY_POKEMON (set by HnS at night) and
// a night-only one FLAG_NIGHT_POKEMON, exactly like HnS's own day/night Pokémon,
// so the engine hides the half that isn't out. Both halves hold slots; the
// generator counts them together.
//
// Behaviours (2.2-08). After streaming, the same frame hook runs
// src/hoenn_pangea_behaviour.c over the members that are out.
//
// Loading a map. HoennPangeaOnMapLoad (src/hoenn_pangea.c) calls
// HoennPangeaStreamOnMapLoad after the ROM templates are loaded and before objects
// spawn, so the first frame already has the right Pokémon.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "hoenn.h"
#include "hoenn_pangea.h"
#include "field_player_avatar.h"
#include "overworld.h"
#include "rtc.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/species.h"
#include "constants/trainer_types.h"

#if IS_HNS

#include "data/hoenn_pangea_vignettes.h"

#define NO_ZONE 0xFF
#define MEMBER_WORDS 16  // a bitmap of loaded members: up to 512 per map

extern const u8 HoennSeek_EventScript_PangeaSlot[];

// What the last update streamed for. Reset on every map load; after a soft reset
// it may hold anything, which costs at most one extra (idempotent) update.
static EWRAM_DATA const struct HoennPangeaStreamMap *sStreamMap = NULL;
static EWRAM_DATA u8 sStreamZone = 0;
static EWRAM_DATA s16 sStreamX = 0;
static EWRAM_DATA s16 sStreamY = 0;

static const struct HoennPangeaStreamMap *FindStreamMap(void)
{
    u32 i;
    u16 id = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    for (i = 0; i < ARRAY_COUNT(sPangeaStreamMaps); i++)
        if (sPangeaStreamMaps[i].mapId == id)
            return &sPangeaStreamMaps[i];
    return NULL;
}

static u32 ZoneAt(const struct HoennPangeaStreamMap *map, s32 x, s32 y)
{
    u32 i;
    for (i = 0; i < map->zoneCount; i++)
    {
        const struct HoennPangeaZone *z = &map->zones[i];
        if (x >= z->x0 && x <= z->x1 && y >= z->y0 && y <= z->y1)
            return i;
    }
    return NO_ZONE; // off the map (a camera pan past the edge): keep what's loaded
}

static u32 ZoneOfMember(const struct HoennPangeaStreamMap *map, u32 member)
{
    u32 i;
    for (i = 0; i < map->zoneCount; i++)
        if (member >= map->zones[i].first && member < map->zones[i].first + map->zones[i].count)
            return i;
    return NO_ZONE;
}

static void EmptySlot(struct ObjectEventTemplate *t)
{
    HoennPangeaBehaviourReset(t - gSaveBlock1Ptr->objectEventTemplates);
    t->graphicsId = OBJ_EVENT_GFX_MON_BASE + SPECIES_NONE;
    t->kind = OBJ_KIND_NORMAL;
    t->x = t->y = 0;
    t->elevation = 0;
    t->movementType = MOVEMENT_TYPE_NONE;
    t->movementRangeX = t->movementRangeY = 0;
    t->trainerType = TRAINER_TYPE_NONE;
    t->trainerRange_berryTreeId = 0;
    t->script = HoennSeek_EventScript_PangeaSlot;
    t->flagId = FLAG_HOENN_PANGEA_POOL_EMPTY;
    t->filler = 0;
}

// 2.2-37: the biome's shiny of the day, or -1. One day in SHINY_DAYS a biome
// has one, a member picked from the generator's list (members alone in their
// species on their spot, so the shiny's own sprite sheet replaces the normal
// one instead of adding to it). It follows the game's day count, so it stays
// the same all day and changes at midnight (on the next map load).
#define SHINY_DAYS 8

static s32 ShinyMemberToday(const struct HoennPangeaStreamMap *map)
{
    u32 h;

    if (map->shinyCount == 0)
        return -1;
    RtcCalcLocalTime();
    h = (u32)gLocalTime.days * 2654435761u ^ (u32)map->mapId * 40503u;
    h ^= h >> 15;
    h *= 2246822519u;
    h ^= h >> 13;
    if (h % SHINY_DAYS != 0)
        return -1;
    return map->shinies[(h / SHINY_DAYS) % map->shinyCount];
}

static void FillSlot(struct ObjectEventTemplate *t, const struct HoennPangeaMember *m, u32 member, s32 shiny)
{
    HoennPangeaBehaviourReset(t - gSaveBlock1Ptr->objectEventTemplates);
    t->graphicsId = m->graphicsId | ((s32)member == shiny ? OBJ_EVENT_MON_SHINY : 0);
    t->kind = OBJ_KIND_NORMAL;
    t->x = m->x;
    t->y = m->y;
    t->elevation = m->elevation;
    t->movementType = m->movementType;
    t->movementRangeX = t->movementRangeY = m->range;
    t->trainerType = TRAINER_TYPE_NONE;
    t->trainerRange_berryTreeId = 0;
    t->script = HoennSeek_EventScript_PangeaSlot;
    t->flagId = m->flagId;
    t->filler = member + 1;
}

// Remove a slot's object if it's out. Not RemoveObjectEventByLocalIdAndMap: that
// sets the template's flag, which for a day/night member is FLAG_DAY/NIGHT_POKEMON
// and would hide every other member of that half.
static void RemoveSlotObject(const struct ObjectEventTemplate *t)
{
    u8 objectEventId;
    if (!TryGetObjectEventIdByLocalIdAndMap(t->localId, gSaveBlock1Ptr->location.mapNum,
                                            gSaveBlock1Ptr->location.mapGroup, &objectEventId))
        RemoveObjectEvent(&gObjectEvents[objectEventId]);
}

static void Stream(const struct HoennPangeaStreamMap *map, u32 zone, bool32 spawned)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 loaded[MEMBER_WORDS] = {0};
    u32 want = (1u << zone) | map->zones[zone].neighbours;
    u32 slotCount = gMapHeader.events->objectEventCount;
    u32 i, z, next = map->firstSlot;
    s32 shiny = -2; // not looked up yet (2.2-37)

    // 1. Let go of members that aren't wanted; note the ones that stay.
    for (i = map->firstSlot; i < slotCount; i++)
    {
        u32 id = templates[i].filler;
        if (id == 0)
            continue;
        if (want & (1u << ZoneOfMember(map, id - 1)))
        {
            loaded[(id - 1) / 32] |= 1u << ((id - 1) % 32);
            continue;
        }
        if (spawned)
            RemoveSlotObject(&templates[i]);
        EmptySlot(&templates[i]);
    }

    // 2. Give every wanted member that isn't loaded an empty slot.
    for (z = 0; z < map->zoneCount; z++)
    {
        if (!(want & (1u << z)))
            continue;
        for (i = map->zones[z].first; i < map->zones[z].first + map->zones[z].count; i++)
        {
            if (loaded[i / 32] & (1u << (i % 32)))
                continue;
            while (next < slotCount && templates[next].filler != 0)
                next++;
            if (next >= slotCount)
                return; // can't happen: the generator checks every zone set fits the pool
            if (shiny == -2)
                shiny = ShinyMemberToday(map);
            FillSlot(&templates[next], &map->members[i], i, shiny);
        }
    }
}

static void ResetAllBehaviours(void)
{
    u32 i;
    for (i = 0; i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
        HoennPangeaBehaviourReset(i);
}

static void Update(bool32 spawned)
{
    const struct HoennPangeaStreamMap *map = sStreamMap;
    s16 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u32 zone;

    if (map == NULL || (x == sStreamX && y == sStreamY))
        return;
    sStreamX = x;
    sStreamY = y;
    zone = ZoneAt(map, x, y);
    if (zone == NO_ZONE || zone == sStreamZone)
        return;
    sStreamZone = zone;
    Stream(map, zone, spawned);
}

// 2.2-37: a biome you've visited with a shiny out today (the first, in the
// stream table's order), or -1. For the journal's TODAY page.
s32 HoennPangeaShinyBiomeToday(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sPangeaStreamMaps); i++)
    {
        const struct HoennPangeaStreamMap *map = &sPangeaStreamMaps[i];
        u32 sec = Overworld_GetMapHeaderByGroupAndId(map->mapId >> 8, map->mapId & 0xFF)->regionMapSectionId;
        if (sec < HOENN_PANGEA_MAPSEC_FIRST || sec >= HOENN_PANGEA_MAPSEC_FIRST + HOENN_PANGEA_BIOME_COUNT)
            continue; // the test maps
        if (FlagGet(FLAG_HOENN_PANGEA_VISITED_FIRST + sec - HOENN_PANGEA_MAPSEC_FIRST) && ShinyMemberToday(map) >= 0)
            return sec - HOENN_PANGEA_MAPSEC_FIRST;
    }
    return -1;
}

// The stream table of the map you're on, or NULL (2.2-09's talk script reads it).
// 2.2 fixes (Dec 4): a hidden member doesn't block its tile. On a streamed map
// the only invisible objects are members out of sight: a DIGLETT underground
// (2.2-09's POP) or a rider whose carrier is gone. They used to stop you (and
// other members) on an empty-looking tile. The collision check in
// event_object_movement.c (GetObjectObjectCollidesWith) skips them; POP waits
// for its tile to be clear before it surfaces. The player never counts.
bool32 HoennPangeaPassesThrough(const struct ObjectEvent *obj)
{
    return obj->invisible
        && sStreamMap != NULL
        && obj != &gObjectEvents[gPlayerAvatar.objectEventId]
        && sStreamMap->mapId == ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum);
}

const struct HoennPangeaStreamMap *HoennPangeaCurrentStreamMap(void)
{
    return FindStreamMap();
}

void HoennPangeaStreamOnMapLoad(void)
{
    sStreamMap = FindStreamMap();
    if (sStreamMap == NULL)
        return;
    FlagSet(FLAG_HOENN_PANGEA_POOL_EMPTY);
    ResetAllBehaviours();
    HoennPangeaReactionsReset(); // 2.2-10: a new visit
    sStreamZone = NO_ZONE;
    sStreamX = sStreamY = -1;
    Update(FALSE); // nothing has spawned yet
}

void HoennPangeaStreamUpdate(void)
{
    // A game continued from a save skips the map-load hook (CB2_ContinueSavedGame):
    // find the map again if it changed. Its slots were saved with their contents.
    if (sStreamMap == NULL || sStreamMap->mapId != ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum))
    {
        const struct HoennPangeaStreamMap *map = FindStreamMap();
        if (map == NULL)
        {
            sStreamMap = NULL;
            return;
        }
        sStreamMap = map;
        ResetAllBehaviours();
        HoennPangeaReactionsReset();
        sStreamZone = NO_ZONE;
        sStreamX = sStreamY = -1;
    }
    Update(TRUE);
    HoennPangeaBehaviourUpdate(sStreamMap); // 2.2-08: the members that move on their own
    HoennPangeaReactionsUpdate(sStreamMap); // 2.2-10: your follower reacts to them
}

#endif // IS_HNS
