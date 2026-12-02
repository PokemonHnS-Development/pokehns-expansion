// Hoenn & Seek 2.2-10: your follower reacts to Pangea's Pokémon.
// Design: hoenn-docs/2.2-plan.md, section 5.5.
//
// While you stand within REACT_DISTANCE (Manhattan) of a streamed member you
// can see (looked for every 8 frames, so one that wanders up to you counts), your follower Pokémon reacts to that member's vignette:
// once per vignette per visit (a bit per vignette, cleared on every map load).
// The reaction is picked by the first rule that matches, in the plan's order:
//
//   FAMILY   the follower and the member are one evolution family: a heart, and
//            the two hop to each other ("they gather round").
//   PAIR     a special pair (sPairs: Zangoose bristles at Seviper, Pikachu and
//            Plusle make music...): the pair's emote, and both hop.
//   LEGEND   the member is a legendary or mythical Pokémon: a "!!" and the
//            follower stares, no hop. (Before TYPE: a Water type isn't "happy"
//            to see Kyogre.)
//   TYPE     they share a type: a happy note and one hop.
//   GENERIC  anything else: curious, or surprised, facing it.
//
// A reaction locks your controls for about a second (a task, like a short
// scene): the follower's movements are its held movements, which the follower
// system would otherwise replace on your next step. The member turns and hops
// only if it's free (not dozing, underground, riding, or mid-step). Everything
// else waits: 2.2-08's behaviour pass skips while your controls are locked.
//
// The stare (2.2-37). Between reactions, while you stand still with a
// legendary or mythical member within STARE_DISTANCE that's out, your follower
// keeps facing it: it turns as the legend moves, and lets go when you walk on.
//
// Hook: HoennPangeaStreamUpdate calls HoennPangeaReactionsUpdate after the
// behaviours; HoennPangeaStreamOnMapLoad calls HoennPangeaReactionsReset.
#include "global.h"
#include "data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "follower_helper.h"
#include "hoenn.h"
#include "hoenn_pangea.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/field_effects.h"
#include "constants/species.h"

#if IS_HNS

#define REACT_DISTANCE 3
#define STARE_DISTANCE 7 // 2.2-37: about a screen's half-width
#define MAX_VIGNETTES  64 // per map; the generator's maps have far fewer

enum
{
    REACT_FAMILY,
    REACT_PAIR,
    REACT_LEGEND,
    REACT_TYPE,
    REACT_GENERIC,
};

struct PangeaPair
{
    u16 a, b;   // either way round
    u8 emotion; // enum FollowerEmotion
    u8 hops;
};

static const struct PangeaPair sPairs[] =
{
    {SPECIES_ZANGOOSE,  SPECIES_SEVIPER,   FOLLOWER_EMOTION_ANGRY, 3},
    {SPECIES_PLUSLE,    SPECIES_MINUN,     FOLLOWER_EMOTION_MUSIC, 2},
    {SPECIES_PIKACHU,   SPECIES_PLUSLE,    FOLLOWER_EMOTION_MUSIC, 2},
    {SPECIES_PIKACHU,   SPECIES_MINUN,     FOLLOWER_EMOTION_MUSIC, 2},
    {SPECIES_VOLBEAT,   SPECIES_ILLUMISE,  FOLLOWER_EMOTION_LOVE,  2},
    {SPECIES_NIDOKING,  SPECIES_NIDOQUEEN, FOLLOWER_EMOTION_LOVE,  1},
    {SPECIES_SOLROCK,   SPECIES_LUNATONE,  FOLLOWER_EMOTION_CURIOUS, 1},
    {SPECIES_HERACROSS, SPECIES_PINSIR,    FOLLOWER_EMOTION_ANGRY, 3},
    {SPECIES_HITMONLEE, SPECIES_HITMONCHAN, FOLLOWER_EMOTION_ANGRY, 2},
    {SPECIES_TAUROS,    SPECIES_MILTANK,   FOLLOWER_EMOTION_LOVE,  1},
    {SPECIES_LATIAS,    SPECIES_LATIOS,    FOLLOWER_EMOTION_LOVE,  2},
    {SPECIES_KYOGRE,    SPECIES_GROUDON,   FOLLOWER_EMOTION_ANGRY, 3},
    {SPECIES_MEW,       SPECIES_MEWTWO,    FOLLOWER_EMOTION_CURIOUS, 1},
};

static EWRAM_DATA u8 sReacted[MAX_VIGNETTES / 8] = {0};
static EWRAM_DATA u8 sTick = 0;
EWRAM_DATA u32 gHoennPangeaLastReaction = 0; // vignette << 8 | kind, read by the emulator test
static EWRAM_DATA bool8 sBusy = FALSE;

void HoennPangeaReactionsReset(void)
{
    memset(sReacted, 0, sizeof(sReacted));
    sBusy = FALSE;
}

static u32 FamilyRoot(u32 species)
{
    u32 i, pre;

    for (i = 0; i < 4 && (pre = GetSpeciesPreEvolution(species)) != SPECIES_NONE; i++)
        species = pre;
    return species;
}

static bool32 IsLegend(u32 species)
{
    return gSpeciesInfo[species].isRestrictedLegendary || gSpeciesInfo[species].isSubLegendary
        || gSpeciesInfo[species].isMythical;
}

static bool32 ShareType(u32 a, u32 b)
{
    u32 a0 = GetSpeciesType(a, 0), a1 = GetSpeciesType(a, 1);
    u32 b0 = GetSpeciesType(b, 0), b1 = GetSpeciesType(b, 1);
    return a0 == b0 || a0 == b1 || a1 == b0 || a1 == b1;
}

// The reaction to `member` (species), its emote in *emotion and hops in *hops.
static u32 PickReaction(u32 follower, u32 member, u8 *emotion, u8 *hops)
{
    u32 i;

    if (FamilyRoot(follower) == FamilyRoot(member))
    {
        *emotion = FOLLOWER_EMOTION_LOVE;
        *hops = 2;
        return REACT_FAMILY;
    }
    for (i = 0; i < ARRAY_COUNT(sPairs); i++)
    {
        if ((sPairs[i].a == follower && sPairs[i].b == member) || (sPairs[i].b == follower && sPairs[i].a == member))
        {
            *emotion = sPairs[i].emotion;
            *hops = sPairs[i].hops;
            return REACT_PAIR;
        }
    }
    if (IsLegend(member))
    {
        *emotion = FOLLOWER_EMOTION_SURPRISE;
        *hops = 0;
        return REACT_LEGEND;
    }
    if (ShareType(follower, member))
    {
        *emotion = FOLLOWER_EMOTION_HAPPY;
        *hops = 1;
        return REACT_TYPE;
    }
    *emotion = (Random() % 2) ? FOLLOWER_EMOTION_CURIOUS : FOLLOWER_EMOTION_SURPRISE;
    *hops = 0;
    return REACT_GENERIC;
}

static bool32 IsFree(struct ObjectEvent *obj)
{
    return !obj->frozen && (!obj->heldMovementActive || obj->heldMovementFinished);
}

// ---- The reaction, as a task -------------------------------------------------

#define tState    data[0]
#define tHops     data[1]
#define tDir      data[2]
#define tMemberId data[3] // the member's object event id, or OBJECT_EVENTS_COUNT
#define tKind     data[4]
#define tTimer    data[5]
#define tAnswers  data[6] // the member may turn and hop (not dozing, underground or riding)

static void Task_React(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct ObjectEvent *follower = GetFollowerObject();
    struct ObjectEvent *member = tMemberId < OBJECT_EVENTS_COUNT ? &gObjectEvents[tMemberId] : NULL;

    if (follower == NULL)
        tState = 3;
    switch (tState)
    {
    case 0: // turn to it; the emote is already up
        ObjectEventClearHeldMovementIfFinished(follower);
        ObjectEventSetHeldMovement(follower, GetFaceDirectionMovementAction(tDir));
        if (member != NULL && tAnswers && member->active && IsFree(member) && !member->invisible)
        {
            ObjectEventClearHeldMovementIfFinished(member);
            ObjectEventSetHeldMovement(member, GetFaceDirectionMovementAction(GetOppositeDirection(tDir)));
        }
        else
        {
            tMemberId = OBJECT_EVENTS_COUNT;
        }
        tTimer = 24;
        tState = 1;
        break;
    case 1: // the hops, the member answering family and pairs
        if (tTimer != 0)
        {
            tTimer--;
            break;
        }
        if (!ObjectEventClearHeldMovementIfFinished(follower) && follower->heldMovementActive)
            break;
        if (tHops == 0)
        {
            tTimer = tKind == REACT_LEGEND ? 40 : 16; // a legend gets a longer stare
            tState = 2;
            break;
        }
        tHops--;
        ObjectEventSetHeldMovement(follower, GetJumpInPlaceMovementAction(tDir));
        if (member != NULL && (tKind == REACT_FAMILY || tKind == REACT_PAIR) && IsFree(member))
        {
            ObjectEventClearHeldMovementIfFinished(member);
            ObjectEventSetHeldMovement(member, GetJumpInPlaceMovementAction(GetOppositeDirection(tDir)));
        }
        break;
    case 2:
        if (tTimer != 0)
        {
            tTimer--;
            break;
        }
        if (!ObjectEventClearHeldMovementIfFinished(follower) && follower->heldMovementActive)
            break;
        tState = 3;
        // fallthrough
    case 3:
        if (member != NULL)
            ObjectEventClearHeldMovementIfFinished(member);
        UnlockPlayerFieldControls();
        sBusy = FALSE;
        DestroyTask(taskId);
        break;
    }
}

static void StartReaction(struct ObjectEvent *follower, struct ObjectEvent *member, u32 behaviour, u32 kind, u8 emotion, u8 hops)
{
    u8 taskId;
    s16 *data;
    u8 localId, mapNum, mapGroup;

    LockPlayerFieldControls();
    sBusy = TRUE;
    // The emote is a field effect over the follower (what HnS's follower talk uses).
    ObjectEventGetLocalIdAndMap(follower, &localId, &mapNum, &mapGroup);
    gFieldEffectArguments[0] = localId;
    gFieldEffectArguments[1] = mapNum;
    gFieldEffectArguments[2] = mapGroup;
    gFieldEffectArguments[7] = emotion;
    FieldEffectStart(FLDEFF_EMOTE);

    taskId = CreateTask(Task_React, 80);
    data = gTasks[taskId].data;
    tState = 0;
    tHops = hops;
    tKind = kind;
    tDir = HoennPangeaDirectionToward(follower, member->currentCoords.x - MAP_OFFSET, member->currentCoords.y - MAP_OFFSET);
    tMemberId = member - gObjectEvents;
    tAnswers = behaviour != HOENN_PANGEA_BEH_DOZE && behaviour != HOENN_PANGEA_BEH_POP && behaviour != HOENN_PANGEA_BEH_RIDE;
}

#undef tState
#undef tHops
#undef tDir
#undef tMemberId
#undef tKind
#undef tTimer
#undef tAnswers

// ---- Watching for a vignette -------------------------------------------------

void HoennPangeaReactionsUpdate(const struct HoennPangeaStreamMap *map)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    struct ObjectEvent *player, *follower, *best = NULL;
    u32 slot, count = gMapHeader.events->objectEventCount, followerSpecies, bestVig = 0, bestMember = 0;
    s32 px, py, bestD = REACT_DISTANCE + 1, stareD = STARE_DISTANCE + 1;
    struct ObjectEvent *stare = NULL;
    u8 emotion, hops, kind;

    if (map == NULL || sBusy || ArePlayerFieldControlsLocked())
        return;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    // Standing on a tile. (The player's held movement stays active while it
    // stands, so it isn't a test of "not moving".)
    if (gPlayerAvatar.tileTransitionState != T_NOT_MOVING)
        return;
    if (++sTick % 8 != 0)
        return; // a look every 8 frames is plenty
    px = player->currentCoords.x - MAP_OFFSET;
    py = player->currentCoords.y - MAP_OFFSET;

    // The follower finishes its step a frame or two after you.
    follower = GetFollowerObject();
    if (follower == NULL || follower->invisible || !IsFree(follower))
        return;
    followerSpecies = OW_SPECIES(follower);
    if (followerSpecies == SPECIES_NONE || followerSpecies >= NUM_SPECIES)
        return; // not a Pokémon (2.0 part 30a's Kangaskhan baby is drawn as SPECIES_NONE)

    for (slot = map->firstSlot; slot < count; slot++)
    {
        u32 id = templates[slot].filler, vig;
        struct ObjectEvent *obj;
        s32 d;

        if (id == 0)
            continue;
        obj = HoennPangeaObjectOfMember(map, id - 1);
        if (obj == NULL || obj->invisible)
            continue;
        d = HoennPangeaDistance(obj, px, py);
        // 2.2-37: the nearest legend in sight, reacted to or not.
        if (d < stareD && IsLegend(map->members[id - 1].graphicsId & OBJ_EVENT_MON_SPECIES_MASK))
        {
            stareD = d;
            stare = obj;
        }
        vig = map->members[id - 1].vignette;
        if (vig >= MAX_VIGNETTES || (sReacted[vig / 8] & (1 << (vig % 8))))
            continue;
        if (d < bestD)
        {
            bestD = d;
            best = obj;
            bestVig = vig;
            bestMember = id - 1;
        }
    }
    if (best == NULL)
    {
        // 2.2-37: nothing new to react to; keep an eye on the legend.
        if (stare != NULL)
        {
            u32 dir = HoennPangeaDirectionToward(follower, stare->currentCoords.x - MAP_OFFSET, stare->currentCoords.y - MAP_OFFSET);
            if (follower->facingDirection != dir)
                ObjectEventTurn(follower, dir);
        }
        return;
    }
    sReacted[bestVig / 8] |= 1 << (bestVig % 8);
    kind = PickReaction(followerSpecies, map->members[bestMember].graphicsId & OBJ_EVENT_MON_SPECIES_MASK, &emotion, &hops);
    gHoennPangeaLastReaction = (bestVig << 8) | kind;
    StartReaction(follower, best, map->members[bestMember].behaviour, kind, emotion, hops);
}

#endif // IS_HNS
