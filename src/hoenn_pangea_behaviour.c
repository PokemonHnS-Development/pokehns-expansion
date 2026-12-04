// Hoenn & Seek 2.2-08: Pangea's behaviours, the moving ones.
// Design: hoenn-docs/2.2-plan.md, section 5.4. Data: tools/hoenn/gen_hoenn_pangea.py
// (a member's "behaviour", "range", "path" and "perches"; vignette roles).
//
// Which Pokémon. Only streamed members (src/hoenn_pangea_stream.c) that are out:
// HoennPangeaBehaviourUpdate runs right after the stream, every overworld frame,
// and walks the map's pool slots. A slot whose member is ENGINE is left to its
// template's movement type (the engine's wander, look-around, facing); the rest
// have MOVEMENT_TYPE_NONE and get their steps here as held movements, as 30b's
// stampede does. A step is only given once the last one has finished.
//
// Out of view. A driven member's template follows its object, so walking out of
// view puts it away where it is, and it waits there (members only move while
// they're out) until you come back. The stream puts it home again whenever it
// fills the slot anew.
//
// When nothing moves. While a script holds the field (talking, cutscenes,
// menus) or an object is frozen, nothing here runs, so a script's applymovement
// on a member is never fought over.
//
// State. One timer and one counter per template slot (sWait, sStep), cleared
// whenever the stream fills or empties a slot, and which object is out for each
// slot (sObjectOfSlot, rebuilt every frame): 192 bytes of EWRAM in all.
// Everything else is worked out from where the objects stand. The plan's "one
// task per vignette" became this single pass: the game has 16 tasks and many
// vignettes, and a pass over 16 objects costs less than any task.
//
// Cost (measured, 2.2-08): the stream and this pass take 2-4 scanlines a frame on
// average on Pangea_Test's busiest screens, at most PEAK_LINES; see the CLAUDE.md
// note for how it was measured.
//
// The behaviours (enum HoennPangeaBehaviour, include/hoenn_pangea.h):
//   GRAZE      waits, then looks about, nibbles (a slow step in place) or takes
//              one step, staying within `range` of its own tile.
//   FOLLOW     the young trailing their evolved form in single file: each
//              steps toward the one ahead of it (the leader, or the follower
//              before it) whenever that one is more than a tile away, into its
//              footsteps, faster when it falls behind; else it turns to face it
//              now and then. A follower in the leader's way steps aside
//              (MakeWay). If the one ahead isn't out, it grazes.
//   PATROL     walks its waypoints in order, a pause at each, then loops.
//   SWIM_LAPS  swims its waypoints round and round, never stopping.
//   FLY        sits on a perch a while, then flies (fast, over anything but other
//              objects) to another perch.
//   CHASE      runs after its partner; when it catches up it hops, the partner
//              scampers a step away, and the chaser catches its breath.
// Every walker keeps inside its vignette's area and goes round other objects
// and you (the engine's collision check); a blocked step just waits a moment.
#include "global.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "hoenn_pangea.h"
#include "random.h"
#include "script.h"
#include "constants/event_object_movement.h"

#if IS_HNS

static EWRAM_DATA u8 sWait[OBJECT_EVENT_TEMPLATES_COUNT] = {0};
static EWRAM_DATA u8 sStep[OBJECT_EVENT_TEMPLATES_COUNT] = {0};

enum { SPEED_SLOW, SPEED_NORMAL, SPEED_FAST };

void HoennPangeaBehaviourReset(u32 slot)
{
    if (slot < OBJECT_EVENT_TEMPLATES_COUNT)
        sWait[slot] = sStep[slot] = 0;
}

// Which object is out for each slot, worked out once a frame (FindObjects):
// looking objects up by local ID each time cost more than all the rest.
static EWRAM_DATA u8 sObjectOfSlot[OBJECT_EVENT_TEMPLATES_COUNT] = {0};

static void FindObjects(u32 firstSlot, u32 count)
{
    const struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 i, slot;

    for (slot = firstSlot; slot < count; slot++)
        sObjectOfSlot[slot] = OBJECT_EVENTS_COUNT;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *obj = &gObjectEvents[i];
        if (!obj->active || obj->isPlayer || obj->mapNum != gSaveBlock1Ptr->location.mapNum
         || obj->mapGroup != gSaveBlock1Ptr->location.mapGroup)
            continue;
        // Local IDs are template index + 1 (tools/mapjson); check, and search if not.
        slot = obj->localId - 1;
        if (slot >= count || templates[slot].localId != obj->localId)
            for (slot = firstSlot; slot < count && templates[slot].localId != obj->localId; slot++)
                ;
        if (slot >= firstSlot && slot < count)
            sObjectOfSlot[slot] = i;
    }
}

static struct ObjectEvent *ObjectOfSlot(u32 slot)
{
    u32 id = sObjectOfSlot[slot];
    return id < OBJECT_EVENTS_COUNT ? &gObjectEvents[id] : NULL;
}

// The object out for member `member`, if its slot holds it and it has spawned.
static struct ObjectEvent *ObjectOfMember(const struct HoennPangeaStreamMap *map, u32 member)
{
    const struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 i, count = gMapHeader.events->objectEventCount;
    for (i = map->firstSlot; i < count; i++)
        if (templates[i].filler == member + 1)
            return ObjectOfSlot(i);
    return NULL;
}

static u8 WalkAction(u32 dir, u32 speed)
{
    if (speed == SPEED_SLOW)
        return GetWalkSlowMovementAction(dir);
    if (speed == SPEED_FAST)
        return GetWalkFastMovementAction(dir);
    return GetWalkNormalMovementAction(dir);
}

static bool32 InArea(const struct HoennPangeaVignette *v, s32 x, s32 y)
{
    return x >= v->x0 && x <= v->x1 && y >= v->y0 && y <= v->y1;
}

static void Delta(u32 dir, s32 *dx, s32 *dy)
{
    *dx = *dy = 0;
    switch (dir)
    {
    case DIR_SOUTH: *dy = 1; break;
    case DIR_NORTH: *dy = -1; break;
    case DIR_WEST:  *dx = -1; break;
    case DIR_EAST:  *dx = 1; break;
    }
}

// One step in `dir` if the tile is in the area and free. `flying` only minds
// other objects and you, not the ground.
// Tiles stepped onto this frame (2.2-09). A step given now starts moving the object
// (and its currentCoords) only when the objects update later in the frame, so until
// then another member would see the tile as free and both would walk onto it.
#define MAX_CLAIMS 8
static EWRAM_DATA u8 sClaimed[MAX_CLAIMS][2] = {0};
static EWRAM_DATA u8 sClaimCount = 0;

static bool32 Claimed(s32 x, s32 y)
{
    u32 i;

    for (i = 0; i < sClaimCount; i++)
        if (sClaimed[i][0] == x && sClaimed[i][1] == y)
            return TRUE;
    return FALSE;
}

// FALSE if another member is stepping onto (x, y) this frame; otherwise claims it.
bool32 HoennPangeaClaimTile(s32 x, s32 y)
{
    if (Claimed(x, y))
        return FALSE;
    if (sClaimCount < MAX_CLAIMS)
    {
        sClaimed[sClaimCount][0] = x;
        sClaimed[sClaimCount][1] = y;
        sClaimCount++;
    }
    return TRUE;
}

static bool32 TryStep(struct ObjectEvent *obj, const struct HoennPangeaVignette *v, u32 dir, u32 speed, bool32 flying)
{
    s32 dx, dy, x, y;
    u32 collision;

    Delta(dir, &dx, &dy);
    x = obj->currentCoords.x - MAP_OFFSET + dx;
    y = obj->currentCoords.y - MAP_OFFSET + dy;
    if (!flying && !InArea(v, x, y))
        return FALSE;
    collision = GetCollisionAtCoords(obj, obj->currentCoords.x + dx, obj->currentCoords.y + dy, dir);
    if (flying ? collision == COLLISION_OBJECT_EVENT : collision != COLLISION_NONE)
        return FALSE;
    if (!HoennPangeaClaimTile(x, y))
        return FALSE;
    ObjectEventSetHeldMovement(obj, WalkAction(dir, speed));
    return TRUE;
}

// A step toward (tx, ty): along the longer axis first, the other if that's blocked.
static bool32 StepToward(struct ObjectEvent *obj, const struct HoennPangeaVignette *v, s32 tx, s32 ty, u32 speed, bool32 flying)
{
    s32 x = obj->currentCoords.x - MAP_OFFSET, y = obj->currentCoords.y - MAP_OFFSET;
    s32 dx = tx - x, dy = ty - y;
    u32 h = dx > 0 ? DIR_EAST : DIR_WEST, vdir = dy > 0 ? DIR_SOUTH : DIR_NORTH;
    bool32 horizontalFirst = (dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy);

    if (dx == 0 && dy == 0)
        return FALSE;
    if (horizontalFirst)
        return (dx != 0 && TryStep(obj, v, h, speed, flying)) || (dy != 0 && TryStep(obj, v, vdir, speed, flying));
    return (dy != 0 && TryStep(obj, v, vdir, speed, flying)) || (dx != 0 && TryStep(obj, v, h, speed, flying));
}

static s32 Distance(const struct ObjectEvent *a, s32 x, s32 y)
{
    s32 dx = a->currentCoords.x - MAP_OFFSET - x, dy = a->currentCoords.y - MAP_OFFSET - y;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

static u32 DirectionToward(const struct ObjectEvent *obj, s32 tx, s32 ty)
{
    s32 dx = tx - (obj->currentCoords.x - MAP_OFFSET), dy = ty - (obj->currentCoords.y - MAP_OFFSET);
    if ((dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy))
        return dx > 0 ? DIR_EAST : DIR_WEST;
    return dy > 0 ? DIR_SOUTH : DIR_NORTH;
}

// The slot of the member standing on (x, y), or -1.
static s32 SlotAt(const struct HoennPangeaStreamMap *map, s32 x, s32 y)
{
    const struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 i, count = gMapHeader.events->objectEventCount;
    for (i = map->firstSlot; i < count; i++)
    {
        struct ObjectEvent *obj;
        if (templates[i].filler == 0)
            continue;
        obj = ObjectOfSlot(i);
        if (obj != NULL && obj->currentCoords.x - MAP_OFFSET == x && obj->currentCoords.y - MAP_OFFSET == y)
            return i;
    }
    return -1;
}

// A walker of vignette `v` is blocked going `dir`. If one of its own followers is
// in the way (they bunch up round the leader whenever it stops), that follower
// steps aside, or else one step on ahead, and the walker goes on next time.
static void MakeWay(const struct HoennPangeaStreamMap *map, struct ObjectEvent *walker, const struct HoennPangeaVignette *v, u32 dir)
{
    const struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    s32 dx, dy, slot;
    u32 side;
    struct ObjectEvent *obj;
    const struct HoennPangeaMember *m;

    Delta(dir, &dx, &dy);
    slot = SlotAt(map, walker->currentCoords.x - MAP_OFFSET + dx, walker->currentCoords.y - MAP_OFFSET + dy);
    if (slot < 0)
        return;
    m = &map->members[templates[slot].filler - 1];
    if (m->behaviour != HOENN_PANGEA_BEH_FOLLOW || &map->vignettes[m->vignette] != v)
        return;
    obj = ObjectOfSlot(slot);
    if (obj == NULL || obj->frozen || (ObjectEventIsMovementOverridden(obj) && !ObjectEventClearHeldMovementIfFinished(obj)))
        return;
    side = (dir == DIR_NORTH || dir == DIR_SOUTH) ? DIR_WEST : DIR_NORTH;
    if (Random() & 1)
        side = (side == DIR_WEST) ? DIR_EAST : DIR_SOUTH;
    if (TryStep(obj, v, side, SPEED_NORMAL, FALSE)
     || TryStep(obj, v, (side == DIR_WEST) ? DIR_EAST : (side == DIR_EAST) ? DIR_WEST : (side == DIR_NORTH) ? DIR_SOUTH : DIR_NORTH, SPEED_NORMAL, FALSE)
     || TryStep(obj, v, dir, SPEED_NORMAL, FALSE))
        sWait[slot] = 24; // and lets the walker by before it follows again
}

static void Graze(struct ObjectEvent *obj, const struct HoennPangeaMember *m, const struct HoennPangeaVignette *v, u32 slot)
{
    u32 dir = (Random() % 4) + 1; // DIR_SOUTH .. DIR_EAST
    s32 dx, dy;

    switch (Random() % 4)
    {
    case 0:
    case 1: // look about
        ObjectEventSetHeldMovement(obj, GetFaceDirectionMovementAction(dir));
        sWait[slot] = 50 + Random() % 90;
        break;
    case 2: // nibble
        ObjectEventSetHeldMovement(obj, GetWalkInPlaceSlowMovementAction(obj->facingDirection));
        sWait[slot] = 40 + Random() % 40;
        break;
    default: // a step, but not too far from home
        Delta(dir, &dx, &dy);
        if (Distance(obj, m->x - dx, m->y - dy) <= m->range)
            TryStep(obj, v, dir, SPEED_SLOW, FALSE);
        sWait[slot] = 60 + Random() % 100;
        break;
    }
}

static void Follow(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                   const struct HoennPangeaVignette *v, u32 slot)
{
    struct ObjectEvent *leader = ObjectOfMember(map, v->first + m->partner);
    s32 lx, ly, d;

    if (leader == NULL)
    {
        Graze(obj, m, v, slot);
        return;
    }
    lx = leader->currentCoords.x - MAP_OFFSET;
    ly = leader->currentCoords.y - MAP_OFFSET;
    d = Distance(obj, lx, ly);
    if (d > 1)
    {
        // Head for where the leader just was, so the young walk in its footsteps.
        s32 px = leader->previousCoords.x - MAP_OFFSET, py = leader->previousCoords.y - MAP_OFFSET;
        if (Distance(obj, px, py) == 0 || !StepToward(obj, v, px, py, d > 3 ? SPEED_FAST : SPEED_NORMAL, FALSE))
            if (!StepToward(obj, v, lx, ly, d > 3 ? SPEED_FAST : SPEED_NORMAL, FALSE))
                sWait[slot] = 8;
    }
    else if (Random() % 4 == 0)
    {
        ObjectEventSetHeldMovement(obj, GetFaceDirectionMovementAction(DirectionToward(obj, lx, ly)));
        sWait[slot] = 30;
    }
    else
    {
        sWait[slot] = 6;
    }
}

static void Patrol(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                   const struct HoennPangeaVignette *v, u32 slot, bool32 laps)
{
    const u8 *wp;

    if (m->pathLen == 0)
        return;
    if (sStep[slot] >= m->pathLen)
        sStep[slot] = 0;
    wp = map->waypoints[m->path + sStep[slot]];
    if (Distance(obj, wp[0], wp[1]) == 0)
    {
        sStep[slot] = (sStep[slot] + 1) % m->pathLen;
        if (!laps)
        {
            ObjectEventSetHeldMovement(obj, GetFaceDirectionMovementAction((Random() % 4) + 1));
            sWait[slot] = 60 + Random() % 60;
        }
        return;
    }
    if (!StepToward(obj, v, wp[0], wp[1], laps ? SPEED_SLOW : SPEED_NORMAL, FALSE))
    {
        MakeWay(map, obj, v, DirectionToward(obj, wp[0], wp[1]));
        sWait[slot] = 16; // someone in the way: wait for them to move
    }
}

static void Fly(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                const struct HoennPangeaVignette *v, u32 slot)
{
    const u8 *perch;

    if (m->pathLen == 0)
        return;
    if (sStep[slot] >= m->pathLen)
        sStep[slot] = 0;
    perch = map->waypoints[m->path + sStep[slot]];
    if (Distance(obj, perch[0], perch[1]) == 0)
    {
        // Sitting: look about for a while, then pick another perch.
        if (Random() % 3)
        {
            ObjectEventSetHeldMovement(obj, GetFaceDirectionMovementAction((Random() % 4) + 1));
            sWait[slot] = 40 + Random() % 80;
        }
        else if (m->pathLen > 1)
        {
            sStep[slot] = (sStep[slot] + 1 + Random() % (m->pathLen - 1)) % m->pathLen;
        }
        return;
    }
    if (!StepToward(obj, v, perch[0], perch[1], SPEED_FAST, TRUE))
    {
        // Someone is sitting there (another flier, or you): try another perch.
        if (Distance(obj, perch[0], perch[1]) <= 1 && m->pathLen > 1)
            sStep[slot] = (sStep[slot] + 1 + Random() % (m->pathLen - 1)) % m->pathLen;
        sWait[slot] = 12;
    }
}

static void Chase(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                  const struct HoennPangeaVignette *v, u32 slot)
{
    struct ObjectEvent *target = ObjectOfMember(map, v->first + m->partner);
    s32 tx, ty;

    if (target == NULL)
    {
        Graze(obj, m, v, slot);
        return;
    }
    tx = target->currentCoords.x - MAP_OFFSET;
    ty = target->currentCoords.y - MAP_OFFSET;
    if (Distance(obj, tx, ty) <= 1)
    {
        // Caught: a hop of triumph, and the other one scampers off if it's free to.
        u32 away = DirectionToward(target, 2 * tx - (obj->currentCoords.x - MAP_OFFSET), 2 * ty - (obj->currentCoords.y - MAP_OFFSET));
        ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(DirectionToward(obj, tx, ty)));
        if (!ObjectEventIsMovementOverridden(target) || ObjectEventClearHeldMovementIfFinished(target))
            TryStep(target, v, away, SPEED_FAST, FALSE);
        sWait[slot] = 50 + Random() % 60;
        return;
    }
    if (!StepToward(obj, v, tx, ty, SPEED_FAST, FALSE))
        sWait[slot] = 10;
}

void HoennPangeaBehaviourUpdate(const struct HoennPangeaStreamMap *map)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 slot, count = gMapHeader.events->objectEventCount;

    if (ArePlayerFieldControlsLocked() || HoennPangeaReactionBusy()) // 2.2 fixes: reactions no longer lock you
        return;
    sClaimCount = 0;
    FindObjects(map->firstSlot, count);
    for (slot = map->firstSlot; slot < count; slot++)
    {
        const struct HoennPangeaMember *m;
        const struct HoennPangeaVignette *v;
        struct ObjectEvent *obj;
        u32 id = templates[slot].filler;

        if (id == 0)
            continue;
        m = &map->members[id - 1];
        if (m->behaviour == HOENN_PANGEA_BEH_ENGINE)
        {
            // A chaser may have pushed it a step (Chase): hand it back to its
            // movement type once that step is done.
            obj = ObjectOfSlot(slot);
            if (obj != NULL && obj->heldMovementActive)
                ObjectEventClearHeldMovementIfFinished(obj);
            continue;
        }
        obj = ObjectOfSlot(slot);
        if (m->behaviour == HOENN_PANGEA_BEH_RIDE)
        {
            // 2.2-09: a rider moves with its carrier every frame.
            if (obj != NULL)
                HoennPangeaRide(map, obj, m, &templates[slot]);
            continue;
        }
        if (obj != NULL)
        {
            // The template goes where the object goes (as 30b's stampede does):
            // one that walks out of view is put away there and comes back there,
            // instead of the engine spawning it again at its first place.
            templates[slot].x = obj->currentCoords.x - MAP_OFFSET;
            templates[slot].y = obj->currentCoords.y - MAP_OFFSET;
        }
        if (sWait[slot])
        {
            sWait[slot]--;
            continue;
        }
        if (obj == NULL || obj->frozen)
            continue;
        if (ObjectEventIsMovementOverridden(obj) && !ObjectEventClearHeldMovementIfFinished(obj))
            continue;
        v = &map->vignettes[m->vignette];
        switch (m->behaviour)
        {
        case HOENN_PANGEA_BEH_GRAZE:     Graze(obj, m, v, slot); break;
        case HOENN_PANGEA_BEH_FOLLOW:    Follow(map, obj, m, v, slot); break;
        case HOENN_PANGEA_BEH_PATROL:    Patrol(map, obj, m, v, slot, FALSE); break;
        case HOENN_PANGEA_BEH_SWIM_LAPS: Patrol(map, obj, m, v, slot, TRUE); break;
        case HOENN_PANGEA_BEH_FLY:       Fly(map, obj, m, v, slot); break;
        case HOENN_PANGEA_BEH_CHASE:     Chase(map, obj, m, v, slot); break;
        default: HoennPangeaBehaviourB(map, obj, m, v, &sWait[slot], &sStep[slot]); break; // 2.2-09
        }
    }
}

// What 2.2-09's behaviours (src/hoenn_pangea_behaviour_b.c) build on.
bool32 HoennPangeaTryStep(struct ObjectEvent *obj, const struct HoennPangeaVignette *v, u32 dir, u32 speed, bool32 flying)
{
    return TryStep(obj, v, dir, speed, flying);
}

bool32 HoennPangeaStepToward(struct ObjectEvent *obj, const struct HoennPangeaVignette *v, s32 tx, s32 ty, u32 speed, bool32 flying)
{
    return StepToward(obj, v, tx, ty, speed, flying);
}

struct ObjectEvent *HoennPangeaObjectOfMember(const struct HoennPangeaStreamMap *map, u32 member)
{
    return ObjectOfMember(map, member);
}

s32 HoennPangeaDistance(const struct ObjectEvent *obj, s32 x, s32 y)
{
    return Distance(obj, x, y);
}

u32 HoennPangeaDirectionToward(const struct ObjectEvent *obj, s32 tx, s32 ty)
{
    return DirectionToward(obj, tx, ty);
}

#endif // IS_HNS
