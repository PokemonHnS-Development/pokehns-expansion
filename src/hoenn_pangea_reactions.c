// Hoenn & Seek 2.2-10: your follower reacts to Pangea's Pokémon.
// Design: hoenn-docs/2.2-plan.md, section 5.5; reworked in the 2.2 review (Dec 2,
// Brock: every group reacts, special when your Pokémon belongs to the group or
// is a legend meeting its own kind, and all of them interesting).
//
// While you stand within REACT_DISTANCE (Manhattan) of a streamed member you
// can see (looked for every 8 frames, so one that wanders up to you counts), your
// follower Pokémon reacts to that member's vignette, once per vignette per visit
// (a bit per vignette, cleared on every map load). The reaction is the first rule
// that matches:
//
//   SELF     your follower is a legendary or mythical Pokémon and the group has
//            one of its own species: both flash "!!", stare at each other a long
//            while, hop together three times, then a note each.
//   GROUP    your follower's evolution family is in the group (any of its
//            vignettes: the group shares a spot): a heart over it and the
//            nearest of its kin, and every member of the group in sight turns to
//            it and hops twice, a welcome. The whole group counts as reacted.
//   PAIR     a special pair (sPairs: Zangoose and Seviper, the beasts and HO-OH,
//            the birds, the Regis...): each shows the pair's emote, both hop.
//   LEGEND   the member is a legendary or mythical Pokémon: "!!" and a long stare
//            (both flash "!!" when your follower is a legend too).
//   ASLEEP   the member dozes or sleeps: "..." and your follower keeps still.
//   JOIN IN  the member plays, chases or bounces: a happy note and your follower
//            hops along with it.
//   WARY     the member bristles at a partner (face-off), or one of its types hits
//            your follower's super effectively: your follower frets, the member
//            puffs up (one hop).
//   BOLD     your follower's type hits the member super effectively: your
//            follower hops once, happy, and the member gets a fright ("!").
//   TYPE     they share a type: a happy note each, and both hop.
//   WATCH    fliers, swimmers and the one popping up out of the ground: your
//            follower watches, curious.
//   GENERIC  anything else: curious or surprised, facing it.
//
// A reaction is a task of about a second (SELF about three). It starts only
// while you stand still, and since the 2.2 fixes (Dec 4) it doesn't lock your
// controls, except SELF, a legend meeting its own kind, which plays as a short
// scene. Walk on (or anything else takes your controls) and the reaction ends
// on the spot: the follower's hop is its held movement, which would keep the
// follower system from moving it, so it's cleared that same frame, before the
// follower takes its step. The member turns and hops only if it's free (not
// dozing, underground, riding, or mid-step). Everything else waits: 2.2-08's
// behaviour pass skips while a reaction runs (HoennPangeaReactionBusy).
//
// While you SURF or DIVE your follower is in its ball (HnS hides it on water),
// so the groups you can only meet from the water, and all of THE DEEP's, react
// to it from there: the emote shows over you, the member still answers.
//
// The stare (2.2-37). Between reactions, while you stand still with a
// legendary or mythical member within STARE_DISTANCE that's out, your follower
// keeps facing it: it turns as the legend moves, and lets go when you walk on.
//
// Hook: HoennPangeaStreamUpdate calls HoennPangeaReactionsUpdate after the
// behaviours; HoennPangeaStreamOnMapLoad calls HoennPangeaReactionsReset.
#include "global.h"
#include "data.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "battle_util.h"
#include "follower_helper.h"
#include "metatile_behavior.h"
#include "fpmath.h"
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
#define CROWD_DISTANCE 6 // GROUP: how far the welcoming members may be
#define MAX_VIGNETTES  64 // per map; the generator's maps have far fewer
#define MAX_CROWD      6
#define NO_EMOTE       0xFF

// The first five keep 2.2-10's numbers (the emulator test reads them).
enum
{
    REACT_GROUP,
    REACT_PAIR,
    REACT_LEGEND,
    REACT_TYPE,
    REACT_GENERIC,
    REACT_SELF,
    REACT_ASLEEP,
    REACT_JOIN_IN,
    REACT_WARY,
    REACT_BOLD,
    REACT_WATCH,
};

struct PangeaPair
{
    u16 a, b;   // either way round (base species: forms count)
    u8 emotion; // enum FollowerEmotion, over both
    u8 hops;
};

static const struct PangeaPair sPairs[] =
{
    // Rivals.
    {SPECIES_ZANGOOSE,   SPECIES_SEVIPER,    FOLLOWER_EMOTION_ANGRY,    3},
    {SPECIES_HERACROSS,  SPECIES_PINSIR,     FOLLOWER_EMOTION_ANGRY,    3},
    {SPECIES_HITMONLEE,  SPECIES_HITMONCHAN, FOLLOWER_EMOTION_ANGRY,    2},
    {SPECIES_HITMONLEE,  SPECIES_HITMONTOP,  FOLLOWER_EMOTION_ANGRY,    2},
    {SPECIES_HITMONCHAN, SPECIES_HITMONTOP,  FOLLOWER_EMOTION_ANGRY,    2},
    {SPECIES_MAWILE,     SPECIES_SABLEYE,    FOLLOWER_EMOTION_ANGRY,    2},
    {SPECIES_KYOGRE,     SPECIES_GROUDON,    FOLLOWER_EMOTION_ANGRY,    3},
    {SPECIES_RAYQUAZA,   SPECIES_KYOGRE,     FOLLOWER_EMOTION_UPSET,    1}, // it settles their quarrel
    {SPECIES_RAYQUAZA,   SPECIES_GROUDON,    FOLLOWER_EMOTION_UPSET,    1},
    {SPECIES_DEOXYS,     SPECIES_RAYQUAZA,   FOLLOWER_EMOTION_ANGRY,    3},
    // Friends and partners.
    {SPECIES_PLUSLE,     SPECIES_MINUN,      FOLLOWER_EMOTION_MUSIC,    2},
    {SPECIES_PIKACHU,    SPECIES_PLUSLE,     FOLLOWER_EMOTION_MUSIC,    2},
    {SPECIES_PIKACHU,    SPECIES_MINUN,      FOLLOWER_EMOTION_MUSIC,    2},
    {SPECIES_VOLBEAT,    SPECIES_ILLUMISE,   FOLLOWER_EMOTION_LOVE,     2},
    {SPECIES_NIDOKING,   SPECIES_NIDOQUEEN,  FOLLOWER_EMOTION_LOVE,     1},
    {SPECIES_TAUROS,     SPECIES_MILTANK,    FOLLOWER_EMOTION_LOVE,     1},
    {SPECIES_CUBONE,     SPECIES_KANGASKHAN, FOLLOWER_EMOTION_LOVE,     2}, // a mother's care
    {SPECIES_SOLROCK,    SPECIES_LUNATONE,   FOLLOWER_EMOTION_CURIOUS,  1},
    {SPECIES_LATIAS,     SPECIES_LATIOS,     FOLLOWER_EMOTION_LOVE,     2},
    {SPECIES_MEW,        SPECIES_MEWTWO,     FOLLOWER_EMOTION_CURIOUS,  1},
    // Legends who know each other.
    {SPECIES_ARTICUNO,   SPECIES_ZAPDOS,     FOLLOWER_EMOTION_SURPRISE, 2},
    {SPECIES_ARTICUNO,   SPECIES_MOLTRES,    FOLLOWER_EMOTION_SURPRISE, 2},
    {SPECIES_ZAPDOS,     SPECIES_MOLTRES,    FOLLOWER_EMOTION_SURPRISE, 2},
    {SPECIES_LUGIA,      SPECIES_ARTICUNO,   FOLLOWER_EMOTION_HAPPY,    1}, // the birds' guardian
    {SPECIES_LUGIA,      SPECIES_ZAPDOS,     FOLLOWER_EMOTION_HAPPY,    1},
    {SPECIES_LUGIA,      SPECIES_MOLTRES,    FOLLOWER_EMOTION_HAPPY,    1},
    {SPECIES_LUGIA,      SPECIES_HO_OH,      FOLLOWER_EMOTION_SURPRISE, 2},
    {SPECIES_HO_OH,      SPECIES_RAIKOU,     FOLLOWER_EMOTION_LOVE,     2}, // it brought them back to life
    {SPECIES_HO_OH,      SPECIES_ENTEI,      FOLLOWER_EMOTION_LOVE,     2},
    {SPECIES_HO_OH,      SPECIES_SUICUNE,    FOLLOWER_EMOTION_LOVE,     2},
    {SPECIES_RAIKOU,     SPECIES_ENTEI,      FOLLOWER_EMOTION_HAPPY,    2},
    {SPECIES_RAIKOU,     SPECIES_SUICUNE,    FOLLOWER_EMOTION_HAPPY,    2},
    {SPECIES_ENTEI,      SPECIES_SUICUNE,    FOLLOWER_EMOTION_HAPPY,    2},
    {SPECIES_REGIROCK,   SPECIES_REGICE,     FOLLOWER_EMOTION_MUSIC,    1},
    {SPECIES_REGIROCK,   SPECIES_REGISTEEL,  FOLLOWER_EMOTION_MUSIC,    1},
    {SPECIES_REGICE,     SPECIES_REGISTEEL,  FOLLOWER_EMOTION_MUSIC,    1},
    {SPECIES_REGIGIGAS,  SPECIES_REGIROCK,   FOLLOWER_EMOTION_SURPRISE, 2}, // their maker
    {SPECIES_REGIGIGAS,  SPECIES_REGICE,     FOLLOWER_EMOTION_SURPRISE, 2},
    {SPECIES_REGIGIGAS,  SPECIES_REGISTEEL,  FOLLOWER_EMOTION_SURPRISE, 2},
};

static EWRAM_DATA u8 sReacted[MAX_VIGNETTES / 8] = {0};
static EWRAM_DATA u8 sTick = 0;
EWRAM_DATA u32 gHoennPangeaLastReaction = 0; // vignette << 8 | kind, read by the emulator test
static EWRAM_DATA bool8 sBusy = FALSE;
static EWRAM_DATA u8 sCrowd[MAX_CROWD] = {0}; // GROUP: the welcoming members' object ids
static EWRAM_DATA u8 sCrowdCount = 0;

static void Task_React(u8 taskId);

void HoennPangeaReactionsReset(void)
{
    u8 taskId = FindTaskIdByFunc(Task_React);

    // 2.2 fixes: reactions no longer lock you, so one can still be running when
    // you leave the map; its object ids mean nothing on the next one.
    if (taskId != TASK_NONE)
    {
        if (gTasks[taskId].data[10]) // tLocked (SELF)
            UnlockPlayerFieldControls();
        DestroyTask(taskId);
    }
    memset(sReacted, 0, sizeof(sReacted));
    sBusy = FALSE;
    sCrowdCount = 0;
}

// 2.2 fixes: TRUE while a reaction plays (2.2-08's behaviour pass waits for it).
bool32 HoennPangeaReactionBusy(void)
{
    return sBusy;
}

static u32 BaseSpecies(u32 species)
{
    return GET_BASE_SPECIES_ID(species);
}

static u32 FamilyRoot(u32 species)
{
    u32 i, pre;

    species = BaseSpecies(species);
    for (i = 0; i < 4 && (pre = GetSpeciesPreEvolution(species)) != SPECIES_NONE; i++)
        species = BaseSpecies(pre);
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

// Does one of the attacker's types hit the defender super effectively (overall)?
static bool32 HitsSuperEffectively(u32 attacker, u32 defender)
{
    u32 i, d0 = GetSpeciesType(defender, 0), d1 = GetSpeciesType(defender, 1);

    for (i = 0; i < 2; i++)
    {
        u32 t = GetSpeciesType(attacker, i);
        uq4_12_t mod = GetTypeModifier(t, d0);

        if (d1 != d0)
            mod = uq4_12_multiply(mod, GetTypeModifier(t, d1));
        if (mod > UQ_4_12(1.0))
            return TRUE;
    }
    return FALSE;
}

static const struct PangeaPair *FindPair(u32 a, u32 b)
{
    u32 i;

    a = BaseSpecies(a);
    b = BaseSpecies(b);
    for (i = 0; i < ARRAY_COUNT(sPairs); i++)
    {
        if ((sPairs[i].a == a && sPairs[i].b == b) || (sPairs[i].b == a && sPairs[i].a == b))
            return &sPairs[i];
    }
    return NULL;
}

static u32 MemberSpecies(const struct HoennPangeaMember *m)
{
    return m->graphicsId & OBJ_EVENT_MON_SPECIES_MASK;
}

static bool32 IsFree(struct ObjectEvent *obj)
{
    return !obj->frozen && (!obj->heldMovementActive || obj->heldMovementFinished);
}

// A member that's asleep (doze, or the engine's sleep: facing down, still).
static bool32 IsAsleep(const struct HoennPangeaMember *m)
{
    return m->behaviour == HOENN_PANGEA_BEH_DOZE
        || (m->behaviour == HOENN_PANGEA_BEH_ENGINE && m->movementType == MOVEMENT_TYPE_FACE_DOWN);
}

// May it turn and hop back? Not asleep, not underground, not riding.
static bool32 Answers(const struct HoennPangeaMember *m)
{
    return !IsAsleep(m) && m->behaviour != HOENN_PANGEA_BEH_POP && m->behaviour != HOENN_PANGEA_BEH_RIDE;
}

static bool32 IsOnWater(struct ObjectEvent *obj)
{
    return MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(obj->currentCoords.x, obj->currentCoords.y));
}

static void MarkReacted(u32 vig)
{
    if (vig < MAX_VIGNETTES)
        sReacted[vig / 8] |= 1 << (vig % 8);
}

static void MarkGroupReacted(const struct HoennPangeaStreamMap *map, u32 group)
{
    u32 v;

    for (v = 0; v < map->vignetteCount && v < MAX_VIGNETTES; v++)
    {
        if (map->vignettes[v].group == group)
            MarkReacted(v);
    }
}

static void Emote(struct ObjectEvent *obj, u32 emotion)
{
    u8 localId, mapNum, mapGroup;

    if (obj == NULL || emotion == NO_EMOTE)
        return;
    ObjectEventGetLocalIdAndMap(obj, &localId, &mapNum, &mapGroup);
    gFieldEffectArguments[0] = localId;
    gFieldEffectArguments[1] = mapNum;
    gFieldEffectArguments[2] = mapGroup;
    gFieldEffectArguments[7] = emotion;
    FieldEffectStart(FLDEFF_EMOTE);
}

// ---- What a reaction does ----------------------------------------------------

struct Reaction
{
    u8 kind;
    u8 carrierEmote, memberEmote; // NO_EMOTE for none
    u8 carrierHops, memberHops, crowdHops;
    u8 stare;                     // frames before the hops
    u8 finale;                    // an emote over both after the hops, or NO_EMOTE
};

static void SetReaction(struct Reaction *r, u32 kind, u32 carrierEmote, u32 memberEmote, u32 carrierHops, u32 memberHops, u32 stare)
{
    r->kind = kind;
    r->carrierEmote = carrierEmote;
    r->memberEmote = memberEmote;
    r->carrierHops = carrierHops;
    r->memberHops = memberHops;
    r->crowdHops = 0;
    r->stare = stare;
    r->finale = NO_EMOTE;
}

// The reaction to `m` once SELF, GROUP and PAIR (which look at the whole group)
// didn't apply.
static void PickOwnReaction(struct Reaction *r, u32 follower, const struct HoennPangeaMember *m, struct ObjectEvent *obj)
{
    u32 member = MemberSpecies(m);

    if (IsLegend(member))
        SetReaction(r, REACT_LEGEND, FOLLOWER_EMOTION_SURPRISE, IsLegend(follower) ? FOLLOWER_EMOTION_SURPRISE : NO_EMOTE, 0, 0, 48);
    else if (IsAsleep(m))
        SetReaction(r, REACT_ASLEEP, FOLLOWER_EMOTION_PENSIVE, NO_EMOTE, 0, 0, 40);
    else if (m->behaviour == HOENN_PANGEA_BEH_PLAY || m->behaviour == HOENN_PANGEA_BEH_CHASE || m->behaviour == HOENN_PANGEA_BEH_BOUNCE)
        SetReaction(r, REACT_JOIN_IN, FOLLOWER_EMOTION_MUSIC, FOLLOWER_EMOTION_HAPPY, 3, 1, 16);
    else if (m->behaviour == HOENN_PANGEA_BEH_FACEOFF || HitsSuperEffectively(member, follower))
        SetReaction(r, REACT_WARY, FOLLOWER_EMOTION_UPSET, FOLLOWER_EMOTION_ANGRY, 0, 1, 24);
    else if (HitsSuperEffectively(follower, member))
        SetReaction(r, REACT_BOLD, FOLLOWER_EMOTION_HAPPY, FOLLOWER_EMOTION_SURPRISE, 1, 0, 16);
    else if (ShareType(follower, member))
        SetReaction(r, REACT_TYPE, FOLLOWER_EMOTION_HAPPY, FOLLOWER_EMOTION_HAPPY, 1, 1, 16);
    else if (m->behaviour == HOENN_PANGEA_BEH_FLY || m->behaviour == HOENN_PANGEA_BEH_SWIM_LAPS
          || m->behaviour == HOENN_PANGEA_BEH_SPLASH || m->behaviour == HOENN_PANGEA_BEH_POP
          || (m->behaviour == HOENN_PANGEA_BEH_ENGINE && IsOnWater(obj)))
        SetReaction(r, REACT_WATCH, FOLLOWER_EMOTION_CURIOUS, NO_EMOTE, 0, 0, 40);
    else
        SetReaction(r, REACT_GENERIC, (Random() % 2) ? FOLLOWER_EMOTION_CURIOUS : FOLLOWER_EMOTION_SURPRISE, NO_EMOTE, 0, 0, 24);
}

// ---- The reaction, as a task -------------------------------------------------

#define tState        data[0]
#define tCarrierHops  data[1]
#define tMemberHops   data[2]
#define tCrowdHops    data[3]
#define tMemberId     data[4] // the member's object event id, or OBJECT_EVENTS_COUNT
#define tKind         data[5]
#define tTimer        data[6]
#define tFinale       data[7]
#define tOnFoot       data[8] // the carrier is the follower (FALSE: it's in its ball, the emote is over you)
#define tWait         data[9] // frames waited for a hop to land (a safety net)
#define tLocked       data[10] // SELF: your controls are locked until it ends (2.2 fixes)

static struct ObjectEvent *TaskCarrier(s16 *data)
{
    return tOnFoot ? GetFollowerObject() : &gObjectEvents[gPlayerAvatar.objectEventId];
}

static bool32 Landed(struct ObjectEvent *obj)
{
    return obj == NULL || ObjectEventClearHeldMovementIfFinished(obj) || !obj->heldMovementActive;
}

static void Hop(struct ObjectEvent *obj, u32 dir)
{
    if (obj == NULL || !obj->active || !IsFree(obj))
        return;
    ObjectEventClearHeldMovementIfFinished(obj);
    ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(dir));
}

static void Task_React(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct ObjectEvent *carrier = TaskCarrier(data);
    struct ObjectEvent *member = tMemberId < OBJECT_EVENTS_COUNT ? &gObjectEvents[tMemberId] : NULL;
    u32 i;

    if (carrier == NULL)
        tState = 4;
    if (member != NULL && !member->active)
        member = NULL, tMemberId = OBJECT_EVENTS_COUNT;
    // 2.2 fixes: you walked on (or a script, a menu or a battle took over):
    // the moment's over. Free the follower now, mid-hop or not, so the follower
    // system moves it with your step this same frame.
    if (!tLocked && tState != 4
     && (gPlayerAvatar.tileTransitionState != T_NOT_MOVING || ArePlayerFieldControlsLocked()))
    {
        if (carrier != NULL && tOnFoot)
        {
            ObjectEventClearHeldMovement(carrier);
            gSprites[carrier->spriteId].y2 = 0; // a hop cut short
        }
        tOnFoot = FALSE; // case 4 leaves it alone now
        tState = 4;
    }
    switch (tState)
    {
    case 0: // the stare (the emotes are already up)
        if (tTimer != 0)
        {
            tTimer--;
            break;
        }
        tState = 1;
        // fallthrough
    case 1: // a round of hops
        if (tCarrierHops == 0 && tMemberHops == 0 && tCrowdHops == 0)
        {
            tState = 3;
            break;
        }
        if (tOnFoot && tCarrierHops != 0)
            Hop(carrier, carrier->facingDirection);
        if (member != NULL && tMemberHops != 0)
            Hop(member, member->facingDirection);
        for (i = 0; i < sCrowdCount && tCrowdHops != 0; i++)
            Hop(&gObjectEvents[sCrowd[i]], gObjectEvents[sCrowd[i]].facingDirection);
        if (tCarrierHops != 0)
            tCarrierHops--;
        if (tMemberHops != 0)
            tMemberHops--;
        if (tCrowdHops != 0)
            tCrowdHops--;
        tWait = 0;
        tState = 2;
        break;
    case 2: // wait for everyone to land
    {
        bool32 landed = (!tOnFoot || Landed(carrier)) && Landed(member);

        for (i = 0; i < sCrowdCount; i++)
            landed &= Landed(&gObjectEvents[sCrowd[i]]);
        if (landed || ++tWait > 60)
            tState = 1;
        break;
    }
    case 3: // the finale (SELF), then a last look
        if (tFinale != NO_EMOTE)
        {
            Emote(carrier, tFinale);
            Emote(member, tFinale);
            tFinale = NO_EMOTE;
            tTimer = 40;
        }
        if (tTimer != 0)
        {
            tTimer--;
            break;
        }
        tState = 4;
        // fallthrough
    case 4:
        if (carrier != NULL && tOnFoot)
            ObjectEventClearHeldMovementIfFinished(carrier);
        if (member != NULL)
            ObjectEventClearHeldMovementIfFinished(member);
        for (i = 0; i < sCrowdCount; i++)
            ObjectEventClearHeldMovementIfFinished(&gObjectEvents[sCrowd[i]]);
        sCrowdCount = 0;
        if (tLocked)
            UnlockPlayerFieldControls();
        sBusy = FALSE;
        DestroyTask(taskId);
        break;
    }
}

static void Face(struct ObjectEvent *obj, struct ObjectEvent *toward)
{
    u32 dir;

    if (obj == NULL || toward == NULL || !IsFree(obj))
        return;
    dir = HoennPangeaDirectionToward(obj, toward->currentCoords.x - MAP_OFFSET, toward->currentCoords.y - MAP_OFFSET);
    ObjectEventClearHeldMovementIfFinished(obj);
    ObjectEventSetHeldMovement(obj, GetFaceDirectionMovementAction(dir));
}

static void StartReaction(struct ObjectEvent *carrier, bool32 onFoot, struct ObjectEvent *member, bool32 answers, const struct Reaction *r)
{
    u8 taskId;
    s16 *data;
    u32 i;

    if (r->kind == REACT_SELF) // 2.2 fixes: only SELF still locks you (a short scene)
        LockPlayerFieldControls();
    sBusy = TRUE;
    // The emotes are field effects (what HnS's follower talk uses); several can
    // be up at once.
    Emote(carrier, r->carrierEmote);
    if (answers)
        Emote(member, r->memberEmote);
    if (onFoot)
        Face(carrier, member);
    if (answers)
        Face(member, carrier);
    for (i = 0; i < sCrowdCount; i++)
        Face(&gObjectEvents[sCrowd[i]], carrier);

    taskId = CreateTask(Task_React, 80);
    data = gTasks[taskId].data;
    tState = 0;
    tKind = r->kind;
    tOnFoot = onFoot;
    tLocked = (r->kind == REACT_SELF);
    tCarrierHops = onFoot ? r->carrierHops : 0; // you don't hop on the water
    tMemberHops = answers ? r->memberHops : 0;
    tCrowdHops = r->crowdHops;
    tTimer = r->stare;
    tFinale = r->finale;
    tMemberId = answers ? member - gObjectEvents : OBJECT_EVENTS_COUNT;
    if (!answers)
        tFinale = NO_EMOTE;
}

#undef tState
#undef tCarrierHops
#undef tMemberHops
#undef tCrowdHops
#undef tMemberId
#undef tKind
#undef tTimer
#undef tFinale
#undef tOnFoot
#undef tWait
#undef tLocked

// ---- Watching for a vignette -------------------------------------------------

// Your follower and its species. While you surf or dive it's in its ball: then
// the carrier is you (the emote shows over you) and *onFoot is FALSE.
static struct ObjectEvent *FindCarrier(u32 *species, bool32 *onFoot)
{
    struct ObjectEvent *follower = GetFollowerObject();
    bool32 shiny, female;

    if (follower != NULL && !follower->invisible && IsFollowerVisible())
    {
        if (!IsFree(follower))
            return NULL; // it finishes its step a frame or two after you
        *species = OW_SPECIES(follower);
        *onFoot = TRUE;
        return follower;
    }
    if (!TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING | PLAYER_AVATAR_FLAG_UNDERWATER))
        return NULL; // no follower out (hidden, or switched off)
    if (FlagGet(B_FLAG_FOLLOWERS_DISABLED) || gSaveBlock3Ptr->challengeSettings.followerEnable == 1
     || FlagGet(FLAG_TEMP_HIDE_FOLLOWER) || !GetFollowerInfo(species, &shiny, &female))
        return NULL;
    *onFoot = FALSE;
    return &gObjectEvents[gPlayerAvatar.objectEventId];
}

void HoennPangeaReactionsUpdate(const struct HoennPangeaStreamMap *map)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    struct ObjectEvent *player, *carrier, *best = NULL, *stare = NULL, *target;
    u32 slot, count = gMapHeader.events->objectEventCount, followerSpecies = SPECIES_NONE, bestVig = 0, bestMember = 0;
    u32 group, targetMember, i;
    s32 px, py, bestD = REACT_DISTANCE + 1, stareD = STARE_DISTANCE + 1, d;
    bool32 onFoot = FALSE;
    struct Reaction r;
    const struct PangeaPair *pair = NULL;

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

    carrier = FindCarrier(&followerSpecies, &onFoot);
    if (carrier == NULL)
        return;
    if (followerSpecies == SPECIES_NONE || followerSpecies >= NUM_SPECIES)
        return; // not a Pokémon (2.0 part 30a's Kangaskhan baby is drawn as SPECIES_NONE)

    for (slot = map->firstSlot; slot < count; slot++)
    {
        u32 id = templates[slot].filler, vig;
        struct ObjectEvent *obj;

        if (id == 0)
            continue;
        obj = HoennPangeaObjectOfMember(map, id - 1);
        if (obj == NULL || obj->invisible)
            continue;
        d = HoennPangeaDistance(obj, px, py);
        // 2.2-37: the nearest legend in sight, reacted to or not.
        if (d < stareD && IsLegend(MemberSpecies(&map->members[id - 1])))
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
        if (stare != NULL && onFoot)
        {
            u32 dir = HoennPangeaDirectionToward(carrier, stare->currentCoords.x - MAP_OFFSET, stare->currentCoords.y - MAP_OFFSET);
            if (carrier->facingDirection != dir)
                ObjectEventTurn(carrier, dir);
        }
        return;
    }

    // SELF, GROUP and PAIR look at every member of the group in sight: the one
    // that matters becomes the target, even if it isn't the nearest.
    group = map->vignettes[bestVig].group;
    target = best;
    targetMember = bestMember;
    r.kind = 0xFF;
    sCrowdCount = 0;
    {
        struct ObjectEvent *selfObj = NULL, *kinObj = NULL, *pairObj = NULL;
        u32 selfMember = 0, kinMember = 0, pairMember = 0, root = FamilyRoot(followerSpecies);
        s32 selfD = 0x7FFF, kinD = 0x7FFF, pairD = 0x7FFF;
        bool32 kinInGroup = FALSE;

        for (slot = map->firstSlot; slot < count; slot++)
        {
            u32 id = templates[slot].filler, species;
            const struct HoennPangeaMember *m;
            struct ObjectEvent *obj;
            const struct PangeaPair *p;

            if (id == 0)
                continue;
            m = &map->members[id - 1];
            if (m->vignette >= MAX_VIGNETTES || map->vignettes[m->vignette].group != group)
                continue;
            species = MemberSpecies(m);
            if (FamilyRoot(species) == root)
                kinInGroup = TRUE;
            obj = HoennPangeaObjectOfMember(map, id - 1);
            if (obj == NULL || obj->invisible)
                continue;
            d = HoennPangeaDistance(obj, px, py);
            if (IsLegend(followerSpecies) && BaseSpecies(species) == BaseSpecies(followerSpecies) && d < selfD)
                selfD = d, selfObj = obj, selfMember = id - 1;
            if (FamilyRoot(species) == root && d < kinD)
                kinD = d, kinObj = obj, kinMember = id - 1;
            if ((p = FindPair(followerSpecies, species)) != NULL && d < pairD)
                pairD = d, pairObj = obj, pairMember = id - 1, pair = p;
            // The welcome: free members of the group nearby.
            if (sCrowdCount < MAX_CROWD && d <= CROWD_DISTANCE && Answers(m) && IsFree(obj))
                sCrowd[sCrowdCount++] = obj - gObjectEvents;
        }

        if (selfObj != NULL)
        {
            target = selfObj, targetMember = selfMember;
            SetReaction(&r, REACT_SELF, FOLLOWER_EMOTION_SURPRISE, FOLLOWER_EMOTION_SURPRISE, 3, 3, 56);
            r.finale = FOLLOWER_EMOTION_MUSIC;
        }
        else if (kinInGroup)
        {
            if (kinObj != NULL)
                target = kinObj, targetMember = kinMember;
            SetReaction(&r, REACT_GROUP, FOLLOWER_EMOTION_LOVE, FOLLOWER_EMOTION_LOVE, 2, 2, 24);
            r.crowdHops = 2;
        }
        else if (pairObj != NULL)
        {
            target = pairObj, targetMember = pairMember;
            SetReaction(&r, REACT_PAIR, pair->emotion, pair->emotion, pair->hops, pair->hops, 24);
        }
    }
    if (r.kind == REACT_SELF || r.kind == REACT_GROUP)
    {
        // The whole group has met you; drop the target from the crowd.
        MarkGroupReacted(map, group);
        for (i = 0; i < sCrowdCount; i++)
        {
            if (&gObjectEvents[sCrowd[i]] == target)
                sCrowd[i--] = sCrowd[--sCrowdCount];
        }
    }
    else
    {
        sCrowdCount = 0;
        if (r.kind != REACT_PAIR)
            PickOwnReaction(&r, followerSpecies, &map->members[targetMember], target);
    }
    if (r.kind != REACT_GROUP)
        sCrowdCount = 0;
    MarkReacted(bestVig);
    MarkReacted(map->members[targetMember].vignette);
    gHoennPangeaLastReaction = (map->members[targetMember].vignette << 8) | r.kind;
    // An answering member shows its emote even mid-step; it turns and hops once free.
    StartReaction(carrier, onFoot, target, Answers(&map->members[targetMember]), &r);
}

#endif // IS_HNS
