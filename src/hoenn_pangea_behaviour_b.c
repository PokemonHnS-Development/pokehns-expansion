// Hoenn & Seek 2.2-09: Pangea's behaviours, the ones that stay in place or come
// in pairs, and talking to a Pokémon. Design: hoenn-docs/2.2-plan.md, section 5.4.
// Data: tools/hoenn/gen_hoenn_pangea.py (a member's "behaviour"; a vignette's
// "line").
//
// These run from the same per-frame pass as 2.2-08's moving behaviours
// (src/hoenn_pangea_behaviour.c, HoennPangeaBehaviourUpdate): that pass finds
// each streamed member's object, waits out its timer and any step it's taking,
// then hands the members with a behaviour from this file to
// HoennPangeaBehaviourB. RIDE is the exception: a rider is moved every frame,
// before any of that (HoennPangeaRide), so it never lags its carrier.
//
// The behaviours (enum HoennPangeaBehaviour, include/hoenn_pangea.h):
//   POP      Diglett: underground (invisible) a while, then pops up with a puff
//            of dust, looks about, and sinks again, sometimes coming up on
//            another tile within `range`. Talking to one that's down brings it up.
//   SPLASH   Magikarp: hops in place on the water with a splash, now and then
//            swims a tile (staying within `range`).
//   DOZE     Snorlax, Slakoth, Slowpoke: asleep, a slow breath in place now and
//            then; once in a long while it wakes, looks about and dozes off. It
//            doesn't turn to you when you talk to it, and it doesn't cry.
//   BOUNCE   Spoink: never stops hopping; every few hops it jumps a tile,
//            staying within `range`.
//   FACEOFF  Zangoose and Seviper: each keeps its partner two or three tiles
//            away and faces it; every so often one bristles (a hop toward the
//            other) and the other answers. Both members name each other.
//   PLAY     Plusle and Minun: each skips round its partner, landing next to it
//            and hopping when they meet.
//   RIDE     Lotad on Lapras: drawn on its carrier's back (the vignette's
//            "role": "carrier", which swims laps), moving with it every frame.
//            Its object stands on the carrier's tile, so nothing else walks
//            into it, and its template follows the carrier, so they leave and
//            come back into view together.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "hoenn_pangea.h"
#include "random.h"
#include "script.h"
#include "sprite.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"

#if IS_HNS

// How far a rider sits up on its carrier's back, in pixels.
#define RIDE_LIFT 7

static void Dust(struct ObjectEvent *obj, u32 effect)
{
    gFieldEffectArguments[0] = obj->currentCoords.x;
    gFieldEffectArguments[1] = obj->currentCoords.y;
    gFieldEffectArguments[2] = obj->previousElevation;
    gFieldEffectArguments[3] = gSprites[obj->spriteId].oam.priority;
    FieldEffectStart(effect);
}

static void FaceTo(struct ObjectEvent *obj, u32 dir)
{
    ObjectEventSetHeldMovement(obj, GetFaceDirectionMovementAction(dir));
}

// A free tile within `range` of the member's own tile, one step from `obj`
// (or any tile of that kind for a jump of one).
static bool32 HomeAllows(const struct HoennPangeaMember *m, struct ObjectEvent *obj, u32 dir)
{
    s32 x = obj->currentCoords.x - MAP_OFFSET, y = obj->currentCoords.y - MAP_OFFSET;
    switch (dir)
    {
    case DIR_SOUTH: y++; break;
    case DIR_NORTH: y--; break;
    case DIR_WEST:  x--; break;
    case DIR_EAST:  x++; break;
    }
    return (x > m->x ? x - m->x : m->x - x) + (y > m->y ? y - m->y : m->y - y) <= m->range;
}

static void Pop(struct ObjectEvent *obj, const struct HoennPangeaMember *m, const struct HoennPangeaVignette *v, u8 *wait, u8 *step)
{
    if (obj->invisible)
    {
        // Up it comes, on a nearby tile now and then.
        u32 dir = (Random() % 4) + 1;
        s32 dx = 0, dy = 0;

        // 2.2 fixes (Dec 4): underground it doesn't block its tile
        // (HoennPangeaPassesThrough), so you or another member may be standing
        // on it. Stay down until the tile is clear.
        if (GetObjectObjectCollidesWith(obj, obj->currentCoords.x, obj->currentCoords.y, FALSE) < OBJECT_EVENTS_COUNT)
        {
            *wait = 30;
            return;
        }
        if (Random() % 2 && HomeAllows(m, obj, dir))
        {
            switch (dir)
            {
            case DIR_SOUTH: dy = 1; break;
            case DIR_NORTH: dy = -1; break;
            case DIR_WEST:  dx = -1; break;
            case DIR_EAST:  dx = 1; break;
            }
            if (GetCollisionAtCoords(obj, obj->currentCoords.x + dx, obj->currentCoords.y + dy, dir) == COLLISION_NONE)
                MoveObjectEventToMapCoords(obj, obj->currentCoords.x + dx, obj->currentCoords.y + dy);
        }
        obj->invisible = FALSE;
        Dust(obj, FLDEFF_DUST);
        ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(dir));
        *step = 2 + Random() % 3; // looks about this many times before it sinks
        *wait = 20;
        return;
    }
    if (*step)
    {
        (*step)--;
        FaceTo(obj, (Random() % 4) + 1);
        *wait = 30 + Random() % 40;
        return;
    }
    Dust(obj, FLDEFF_DUST);
    obj->invisible = TRUE;
    *wait = 90 + Random() % 150;
}

static void Splash(struct ObjectEvent *obj, const struct HoennPangeaMember *m, const struct HoennPangeaVignette *v, u8 *wait)
{
    u32 dir = (Random() % 4) + 1;
    if (Random() % 4 == 0 && HomeAllows(m, obj, dir) && HoennPangeaTryStep(obj, v, dir, HOENN_PANGEA_SPEED_SLOW, FALSE))
    {
        *wait = 40 + Random() % 40;
        return;
    }
    ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(obj->facingDirection));
    Dust(obj, FLDEFF_JUMP_SMALL_SPLASH);
    *wait = 30 + Random() % 90;
}

static void Doze(struct ObjectEvent *obj, const struct HoennPangeaMember *m, u8 *wait, u8 *step)
{
    if (*step)
    {
        // Awake for a moment: look about, then settle back down.
        (*step)--;
        FaceTo(obj, *step ? (Random() % 4) + 1 : DIR_SOUTH);
        *wait = 50 + Random() % 40;
        return;
    }
    if (Random() % 12 == 0)
    {
        *step = 2 + Random() % 2;
        *wait = 20;
        return;
    }
    ObjectEventSetHeldMovement(obj, GetWalkInPlaceSlowMovementAction(DIR_SOUTH));
    *wait = 120 + Random() % 120;
}

static void Bounce(struct ObjectEvent *obj, const struct HoennPangeaMember *m, const struct HoennPangeaVignette *v, u8 *wait, u8 *step)
{
    u32 dir = (Random() % 4) + 1;
    s32 dx = 0, dy = 0;

    (*step)++;
    if (*step >= 4 && HomeAllows(m, obj, dir))
    {
        switch (dir)
        {
        case DIR_SOUTH: dy = 1; break;
        case DIR_NORTH: dy = -1; break;
        case DIR_WEST:  dx = -1; break;
        case DIR_EAST:  dx = 1; break;
        }
        if (GetCollisionAtCoords(obj, obj->currentCoords.x + dx, obj->currentCoords.y + dy, dir) == COLLISION_NONE
         && HoennPangeaClaimTile(obj->currentCoords.x - MAP_OFFSET + dx, obj->currentCoords.y - MAP_OFFSET + dy))
        {
            ObjectEventSetHeldMovement(obj, GetJumpMovementAction(dir));
            *step = 0;
            *wait = 4;
            return;
        }
    }
    ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(obj->facingDirection));
    *wait = 2; // straight on to the next hop
}

static void Faceoff(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                    const struct HoennPangeaVignette *v, u8 *wait)
{
    struct ObjectEvent *other = HoennPangeaObjectOfMember(map, v->first + m->partner);
    s32 tx, ty, d;
    u32 toward;

    if (other == NULL)
    {
        FaceTo(obj, (Random() % 4) + 1);
        *wait = 60;
        return;
    }
    tx = other->currentCoords.x - MAP_OFFSET;
    ty = other->currentCoords.y - MAP_OFFSET;
    d = HoennPangeaDistance(obj, tx, ty);
    toward = HoennPangeaDirectionToward(obj, tx, ty);
    if (d < 2)
    {
        // Too close: back off a step, still facing it.
        u32 back = GetOppositeDirection(toward);
        if (HoennPangeaTryStep(obj, v, back, HOENN_PANGEA_SPEED_NORMAL, FALSE))
        {
            *wait = 30;
            return;
        }
    }
    else if (d > 3 && HoennPangeaStepToward(obj, v, tx, ty, HOENN_PANGEA_SPEED_SLOW, FALSE))
    {
        *wait = 20;
        return;
    }
    if (obj->facingDirection != toward)
    {
        FaceTo(obj, toward);
        *wait = 20;
        return;
    }
    // Now and then circle a step sideways, keeping the distance (it turns back next time).
    if (Random() % 3 == 0)
    {
        u32 side = (toward == DIR_NORTH || toward == DIR_SOUTH) ? ((Random() % 2) ? DIR_EAST : DIR_WEST)
                                                                : ((Random() % 2) ? DIR_NORTH : DIR_SOUTH);
        if (HoennPangeaTryStep(obj, v, side, HOENN_PANGEA_SPEED_SLOW, FALSE))
        {
            *wait = 30;
            return;
        }
    }
    // Bristle, and the other one answers if it's free to.
    ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(toward));
    if (!other->frozen && (!ObjectEventIsMovementOverridden(other) || ObjectEventClearHeldMovementIfFinished(other)))
        ObjectEventSetHeldMovement(other, GetJumpInPlaceMovementAction(GetOppositeDirection(toward)));
    *wait = 80 + Random() % 120;
}

static void Play(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                 const struct HoennPangeaVignette *v, u8 *wait)
{
    struct ObjectEvent *other = HoennPangeaObjectOfMember(map, v->first + m->partner);
    s32 tx, ty, d;

    if (other == NULL)
    {
        ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(obj->facingDirection));
        *wait = 60;
        return;
    }
    tx = other->currentCoords.x - MAP_OFFSET;
    ty = other->currentCoords.y - MAP_OFFSET;
    d = HoennPangeaDistance(obj, tx, ty);
    if (d == 1)
    {
        // Together: a hop facing each other, or dash off (it chases back next time).
        // One held movement at a time: a step given straight after the hop is refused.
        if (Random() % 2 && HoennPangeaTryStep(obj, v, (Random() % 4) + 1, HOENN_PANGEA_SPEED_FAST, FALSE))
            return;
        ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(HoennPangeaDirectionToward(obj, tx, ty)));
        *wait = 40 + Random() % 30;
        return;
    }
    if (d > 4 || Random() % 2)
    {
        if (!HoennPangeaStepToward(obj, v, tx, ty, HOENN_PANGEA_SPEED_FAST, FALSE))
            *wait = 10;
        return;
    }
    // Skip sideways round it.
    if (!HoennPangeaTryStep(obj, v, (Random() % 4) + 1, HOENN_PANGEA_SPEED_FAST, FALSE))
        *wait = 8;
}

void HoennPangeaBehaviourB(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                           const struct HoennPangeaVignette *v, u8 *wait, u8 *step)
{
    switch (m->behaviour)
    {
    case HOENN_PANGEA_BEH_POP:     Pop(obj, m, v, wait, step); break;
    case HOENN_PANGEA_BEH_SPLASH:  Splash(obj, m, v, wait); break;
    case HOENN_PANGEA_BEH_DOZE:    Doze(obj, m, wait, step); break;
    case HOENN_PANGEA_BEH_BOUNCE:  Bounce(obj, m, v, wait, step); break;
    case HOENN_PANGEA_BEH_FACEOFF: Faceoff(map, obj, m, v, wait); break;
    case HOENN_PANGEA_BEH_PLAY:    Play(map, obj, m, v, wait); break;
    }
}

// Every frame: put the rider on its carrier's back. Its sprite's base y is set
// one tile lower (and its y2 that much higher) so the engine's subpriority, which
// it works out from the base y, draws the rider in front of the carrier.
void HoennPangeaRide(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                     struct ObjectEventTemplate *template)
{
    struct ObjectEvent *carrier = HoennPangeaObjectOfMember(map, map->vignettes[m->vignette].first + m->partner);
    struct Sprite *rider, *back;
    s32 riderH, carrierH;

    if (carrier == NULL)
    {
        obj->invisible = TRUE; // it can't be anywhere without its carrier
        return;
    }
    obj->invisible = carrier->invisible;
    obj->currentCoords = carrier->currentCoords;
    obj->previousCoords = carrier->previousCoords;
    obj->facingDirection = carrier->facingDirection;
    obj->movementDirection = carrier->movementDirection;
    template->x = carrier->currentCoords.x - MAP_OFFSET;
    template->y = carrier->currentCoords.y - MAP_OFFSET;
    rider = &gSprites[obj->spriteId];
    back = &gSprites[carrier->spriteId];
    riderH = GetObjectEventGraphicsInfo(obj->graphicsId)->height;
    carrierH = GetObjectEventGraphicsInfo(carrier->graphicsId)->height;
    rider->x = back->x;
    rider->x2 = back->x2;
    // Feet on the middle of the carrier's back.
    rider->y = back->y + 16;
    rider->y2 = back->y2 - 16 - RIDE_LIFT - (riderH - carrierH) / 2;
    if (rider->animNum != back->animNum && back->animNum < 4)
        StartSpriteAnim(rider, back->animNum); // face the way it faces
}

// Talking to a streamed Pokémon (HoennSeek_EventScript_PangeaSlot): it turns to
// you unless it's asleep, one that's underground pops up, and its vignette's
// line goes in data[0] for `callstd MSGBOX_DEFAULT` (VAR_RESULT TRUE, as the
// hint NPCs do). VAR_0x8004 is FALSE for a sleeper, which doesn't cry.
// VAR_0x8005 is TRUE for THE HEART's CELEBI (2.2-38), whose talk asks about
// day and night instead (HoennSeek_EventScript_PangeaTimeCelebi).
void HoennSeek_PangeaTalk(struct ScriptContext *ctx)
{
    const struct HoennPangeaStreamMap *map = HoennPangeaCurrentStreamMap();
    const struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    const struct HoennPangeaMember *m = NULL;
    u8 id;
    u32 i, count = gMapHeader.events->objectEventCount;

    gSpecialVar_Result = FALSE;
    gSpecialVar_0x8004 = TRUE;
    gSpecialVar_0x8005 = FALSE; // 2.2-38: TRUE for THE HEART's CELEBI, which can flip day and night
    if (map == NULL)
        return;
    for (i = map->firstSlot; i < count; i++)
        if (templates[i].localId == gSpecialVar_LastTalked && templates[i].filler != 0)
            m = &map->members[templates[i].filler - 1];
    if (m == NULL)
        return;
    gSpecialVar_0x8005 = HoennPangeaIsTimeCelebi(m->graphicsId);
    if (!TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_LastTalked, gSaveBlock1Ptr->location.mapNum,
                                            gSaveBlock1Ptr->location.mapGroup, &id))
    {
        struct ObjectEvent *obj = &gObjectEvents[id];
        if (m->behaviour == HOENN_PANGEA_BEH_DOZE)
        {
            gSpecialVar_0x8004 = FALSE;
        }
        else if (m->behaviour != HOENN_PANGEA_BEH_RIDE)
        {
            if (obj->invisible)
            {
                obj->invisible = FALSE;
                Dust(obj, FLDEFF_DUST);
            }
            ObjectEventClearHeldMovementIfActive(obj);
            ObjectEventTurn(obj, GetOppositeDirection(gObjectEvents[gPlayerAvatar.objectEventId].facingDirection));
        }
    }
    // 2.2-35b: every other talk is the species' voice line instead (the same lines as
    // everywhere else, with PANGEA's biome weather). A sleeper keeps its vignette's
    // line (voice lines are awake), and so does THE HEART's CELEBI, whose talk is the
    // day-and-night question. A vignette without a line always gets the voice line.
    if (gSpecialVar_0x8004 && !gSpecialVar_0x8005)
    {
        const u8 *voice;
        u16 species = m->graphicsId & OBJ_EVENT_MON_SPECIES_MASK;

        if (HoennPangeaMonVoiceLine(species, map->vignettes[m->vignette].line == NULL, &voice))
        {
            ctx->data[0] = (u32)voice;
            gSpecialVar_Result = TRUE;
            return;
        }
    }
    if (map->vignettes[m->vignette].line != NULL)
    {
        ctx->data[0] = (u32)map->vignettes[m->vignette].line;
        gSpecialVar_Result = TRUE;
    }
}

#endif // IS_HNS
