// Hoenn & Seek 2.3 P17: the S.S. TIDAL's weekend cruise between LILYCOVE and OLIVINE.
//
// WHEN AND WHERE
//   On Saturdays and Sundays (the calendar weekday) the S.S. TIDAL sails between
//   LILYCOVE's harbor and OLIVINE. LILYCOVE's ferry attendant sells the trip
//   (data/scripts/hoenn_cruise.inc); at OLIVINE the ship ties up at the port's pier,
//   with a steward on the pier, and both are gone on weekdays
//   (FLAG_HOENN_CRUISE_HIDE_DOCKED, decided on every map load).
//
// TWO WAYS TO TRAVEL
//   * WATCH THE VOYAGE: a few shots of the ship sailing the real route, the way you'd
//     surf it: out of LILYCOVE, west through the TIDAL STRAIT, up ROUTE 41, in to
//     OLIVINE's pier (and the other way home). Each shot is a warp to a map with you
//     hidden at an anchor tile (the camera), the ship spawned off to one side
//     (template-less, LOCALID_HOENN_CRUISE_SHIP_SPAWN) and sailed across. Warps end
//     scripts, so the next shot is started by HoennCruiseUpdate() (every overworld
//     frame) once the new map is ready; VAR_HOENN_CRUISE_SCENE says which shot.
//   * RELAX ON BOARD: you board the S.S. TIDAL (Emerald's corridor, cabins and lower
//     deck) and nap in your cabin; the exit sailor lets you off once you've slept
//     (VAR_HOENN_CRUISE_TRIP).
//
// ON BOARD
//   Passengers with things to say about the rest of the game, and one of the friend
//   trainers you've met (BRIDGETTE, AIDAN, BROCK; a different one each weekend, by the
//   week number): away from their route that weekend, aboard instead
//   (FLAG_HOENN_CRUISE_AWAY_* / _HIDE_*).
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "overworld.h"
#include "rtc.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/maps.h"
#include "constants/songs.h"

#if IS_HNS

struct CruiseShot
{
    u16 map;
    s16 anchorX, anchorY;   // where you (hidden) stand: the camera
    s16 shipX, shipY;       // where the ship starts
    u8 dir;                 // DIR_WEST or DIR_EAST
    u8 tiles;               // how far it sails
    u8 kind;                // HOENN_CRUISE_SHOT_*
};

// The ship's sprite is 96 pixels wide (6 tiles) and drawn over the 3 tiles to its
// object's left and 2 to its right, so a pass starts and ends well off screen.
static const struct CruiseShot sToOlivine[] = {
    {MAP_LILYCOVE_CITY,           12, 37, 23, 40, DIR_WEST, 21, HOENN_CRUISE_SHOT_PASS},
    {MAP_TIDAL_STRAIT_EAST_HOENN, 12, 19, 24, 19, DIR_WEST, 25, HOENN_CRUISE_SHOT_PASS},
    {MAP_TIDAL_STRAIT_WEST_HOENN, 14, 18, 26, 20, DIR_WEST, 25, HOENN_CRUISE_SHOT_PASS},
    {MAP_ROUTE41_HNS,             16,  6, 27,  8, DIR_WEST, 22, HOENN_CRUISE_SHOT_PASS},
    {MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS, 23, 6, 35, 9, DIR_WEST, 13, HOENN_CRUISE_SHOT_ARRIVE},
};

static const struct CruiseShot sToLilycove[] = {
    {MAP_ROUTE41_HNS,             16,  6,  5,  8, DIR_EAST, 22, HOENN_CRUISE_SHOT_PASS},
    {MAP_TIDAL_STRAIT_WEST_HOENN, 14, 18,  2, 20, DIR_EAST, 25, HOENN_CRUISE_SHOT_PASS},
    {MAP_TIDAL_STRAIT_EAST_HOENN, 12, 19,  0, 19, DIR_EAST, 25, HOENN_CRUISE_SHOT_PASS},
    {MAP_LILYCOVE_CITY,           12, 37,  2, 40, DIR_EAST, 21, HOENN_CRUISE_SHOT_PASS},
    {MAP_LILYCOVE_CITY_HARBOR,     8, 11,  0,  0, DIR_WEST,  0, HOENN_CRUISE_SHOT_HARBOR},
};

static const struct CruiseShot *const sTrips[] = {
    [HOENN_CRUISE_TO_OLIVINE] = sToOlivine,
    [HOENN_CRUISE_TO_LILYCOVE] = sToLilycove,
};
static const u8 sTripShots[] = {
    [HOENN_CRUISE_TO_OLIVINE] = ARRAY_COUNT(sToOlivine),
    [HOENN_CRUISE_TO_LILYCOVE] = ARRAY_COUNT(sToLilycove),
};

// Where you get off after napping on board (the pier by the steward, the harbor).
#define OLIVINE_PIER_X 23
#define OLIVINE_PIER_Y 6
#define LILYCOVE_HARBOR_X 8
#define LILYCOVE_HARBOR_Y 11

extern const u8 HoennSeek_EventScript_CruiseShot[];

static EWRAM_DATA bool8 sShotStarted = FALSE;

static const struct CruiseShot *CurrentShot(void)
{
    u32 scene = VarGet(VAR_HOENN_CRUISE_SCENE);
    u32 trip = scene >> 4, shot = (scene & 0xF) - 1;

    if (scene == 0 || trip >= ARRAY_COUNT(sTrips) || sTrips[trip] == NULL || shot >= sTripShots[trip])
        return NULL;
    return &sTrips[trip][shot];
}

static void WarpToCoords(u16 map, s16 x, s16 y)
{
    struct WarpData saved = gSaveBlock1Ptr->dynamicWarp;

    gSaveBlock1Ptr->dynamicWarp.mapGroup = map >> 8;
    gSaveBlock1Ptr->dynamicWarp.mapNum = map & 0xFF;
    gSaveBlock1Ptr->dynamicWarp.warpId = WARP_ID_NONE;
    gSaveBlock1Ptr->dynamicWarp.x = x;
    gSaveBlock1Ptr->dynamicWarp.y = y;
    SetWarpDestinationToDynamicWarp(0);
    gSaveBlock1Ptr->dynamicWarp = saved;
}

static void WarpToShot(const struct CruiseShot *shot)
{
    sShotStarted = FALSE;
    Overworld_SetSavedMusic(MUS_SAILING);
    WarpToCoords(shot->map, shot->anchorX, shot->anchorY);
    DoDiveWarp();
    ResetInitialPlayerAvatarState();
}

static bool32 IsSailingDay(void)
{
    u32 day = GetDayOfWeek();
    return day == HOENN_SATURDAY || day == HOENN_SUNDAY;
}

static bool32 OnTheShip(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    return map == MAP_SS_TIDAL_CORRIDOR || map == MAP_SS_TIDAL_ROOMS || map == MAP_SS_TIDAL_LOWER_DECK;
}

// ---------------------------------------------------------------------------
// Map loads (from HoennUpdateLeaderWeekends): the docked ship, the friends.

static const u16 sFriendMet[] = {FLAG_HOENN_MET_BRIDGETTE, FLAG_HOENN_MET_AIDAN, FLAG_HOENN_MET_BROCK};
static const u16 sFriendAway[] = {FLAG_HOENN_CRUISE_AWAY_BRIDGETTE, FLAG_HOENN_CRUISE_AWAY_AIDAN, FLAG_HOENN_CRUISE_AWAY_BROCK};
static const u16 sFriendAboard[] = {FLAG_HOENN_CRUISE_HIDE_BRIDGETTE, FLAG_HOENN_CRUISE_HIDE_AIDAN, FLAG_HOENN_CRUISE_HIDE_BROCK};

// The friend aboard this weekend: one of those you've met, by the week number.
static s32 FriendAboard(void)
{
    u32 i, met = 0, pick;

    for (i = 0; i < ARRAY_COUNT(sFriendMet); i++)
        met += FlagGet(sFriendMet[i]) ? 1 : 0;
    if (met == 0)
        return -1;
    pick = VarGet(VAR_HOENN_WEEK_SEEN) % met;
    for (i = 0; i < ARRAY_COUNT(sFriendMet); i++)
    {
        if (!FlagGet(sFriendMet[i]))
            continue;
        if (pick-- == 0)
            return i;
    }
    return -1;
}

void HoennUpdateCruise(void)
{
    bool32 sailing = IsSailingDay();
    s32 friend = sailing ? FriendAboard() : -1;
    u32 i;

    if (sailing)
        FlagClear(FLAG_HOENN_CRUISE_HIDE_DOCKED);
    else
        FlagSet(FLAG_HOENN_CRUISE_HIDE_DOCKED);
    for (i = 0; i < ARRAY_COUNT(sFriendAway); i++)
    {
        if ((s32)i == friend)
        {
            FlagSet(sFriendAway[i]);
            FlagClear(sFriendAboard[i]);
        }
        else
        {
            FlagClear(sFriendAway[i]);
            FlagSet(sFriendAboard[i]);
        }
    }
    // Off the ship without docking (a whiteout after a friend battle): not aboard any more.
    if (VarGet(VAR_HOENN_CRUISE_TRIP) != 0 && !OnTheShip())
        VarSet(VAR_HOENN_CRUISE_TRIP, 0);
}

// ---------------------------------------------------------------------------
// Every overworld frame: keep you out of the voyage's shots, and start the next one.

static void HideForScene(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *follower;

    player->invisible = TRUE;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) && player->fieldEffectSpriteId < MAX_SPRITES)
        gSprites[player->fieldEffectSpriteId].invisible = TRUE;
    if (!FlagGet(FLAG_TEMP_HIDE_FOLLOWER))
    {
        FlagSet(FLAG_TEMP_HIDE_FOLLOWER);
        UpdateFollowingPokemon();
    }
    follower = GetFollowerObject();
    if (follower != NULL)
        follower->invisible = TRUE;
}

void HoennCruiseUpdate(void)
{
    const struct CruiseShot *shot;
    u16 map;

    if (VarGet(VAR_HOENN_CRUISE_SCENE) == 0)
        return;
    shot = CurrentShot();
    map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    if (shot == NULL || shot->map != map)
    {
        // Not where the scene expects (a reset mid-voyage): give the game back. Not while a
        // script waits on the warp to the next shot (field controls are locked then).
        if (!ScriptContext_IsEnabled() && !ArePlayerFieldControlsLocked())
        {
            VarSet(VAR_HOENN_CRUISE_SCENE, 0);
            Overworld_ClearSavedMusic();
            gObjectEvents[gPlayerAvatar.objectEventId].invisible = FALSE;
        }
        return;
    }
    HideForScene();
    if (sShotStarted || ScriptContext_IsEnabled() || ArePlayerFieldControlsLocked())
        return;
    sShotStarted = TRUE;
    ScriptContext_SetupScript(HoennSeek_EventScript_CruiseShot);
}

// ---------------------------------------------------------------------------
// Specials.

// specialvar VAR_RESULT, HoennCruiseIsSailingDay
u16 HoennCruiseIsSailingDay(void)
{
    return IsSailingDay();
}

// special HoennCruiseBegin (then waitstate): VAR_0x8004 = HOENN_CRUISE_TO_*. The first
// shot of the voyage; the departure itself was played where you boarded.
void HoennCruiseBegin(void)
{
    u32 trip = gSpecialVar_0x8004;

    if (trip >= ARRAY_COUNT(sTrips) || sTrips[trip] == NULL)
        return;
    VarSet(VAR_HOENN_CRUISE_SCENE, (trip << 4) | 1);
    WarpToShot(&sTrips[trip][0]);
}

// special HoennCruiseBoard (then waitstate): VAR_0x8004 = HOENN_CRUISE_TO_*. Aboard to
// relax, by the corridor's exit.
void HoennCruiseBoard(void)
{
    VarSet(VAR_HOENN_CRUISE_TRIP, gSpecialVar_0x8004);
    Overworld_ClearSavedMusic();
    WarpToCoords(MAP_SS_TIDAL_CORRIDOR, 2, 11);
    DoDiveWarp();
    ResetInitialPlayerAvatarState();
}

// special HoennCruiseDisembark (then waitstate): off the ship once it has docked.
void HoennCruiseDisembark(void)
{
    u32 trip = VarGet(VAR_HOENN_CRUISE_TRIP) & ~HOENN_CRUISE_ARRIVED;

    VarSet(VAR_HOENN_CRUISE_TRIP, 0);
    FlagSet(FLAG_HOENN_CRUISE_TAKEN);
    if (trip == HOENN_CRUISE_TO_OLIVINE)
        WarpToCoords(MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS, OLIVINE_PIER_X, OLIVINE_PIER_Y);
    else
        WarpToCoords(MAP_LILYCOVE_CITY_HARBOR, LILYCOVE_HARBOR_X, LILYCOVE_HARBOR_Y);
    DoWarp();
    ResetInitialPlayerAvatarState();
}

// specialvar VAR_RESULT, HoennCruiseTripState: 0 not aboard, 1 at sea, 2 docked (after the nap).
// STR_VAR_1 is the port it's bound for.
u16 HoennCruiseTripState(void)
{
    u32 trip = VarGet(VAR_HOENN_CRUISE_TRIP);

    StringCopy(gStringVar1, (trip & ~HOENN_CRUISE_ARRIVED) == HOENN_CRUISE_TO_OLIVINE
                            ? COMPOUND_STRING("OLIVINE CITY") : COMPOUND_STRING("LILYCOVE CITY"));
    if (trip == 0)
        return 0;
    return (trip & HOENN_CRUISE_ARRIVED) ? 2 : 1;
}

// special HoennCruiseNap: the ship docks while you sleep.
void HoennCruiseNap(void)
{
    u32 trip = VarGet(VAR_HOENN_CRUISE_TRIP);

    if (trip != 0)
        VarSet(VAR_HOENN_CRUISE_TRIP, trip | HOENN_CRUISE_ARRIVED);
}

// special HoennCruiseShotSetup: spawn the ship where this shot starts. VAR_0x8007 = kind.
void HoennCruiseShotSetup(void)
{
    const struct CruiseShot *shot = CurrentShot();
    u32 i;

    gSpecialVar_0x8007 = shot ? shot->kind : HOENN_CRUISE_SHOT_HARBOR;
    if (shot == NULL || shot->kind == HOENN_CRUISE_SHOT_HARBOR)
        return;
    // The docked ship at OLIVINE's pier is where the arriving one stops: out of sight until then.
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_SS_TIDAL)
            gObjectEvents[i].invisible = TRUE;
    }
    i = SpawnSpecialObjectEventParameterized(OBJ_EVENT_GFX_SS_TIDAL, MOVEMENT_TYPE_NONE,
                                            LOCALID_HOENN_CRUISE_SHIP_SPAWN, shot->shipX + MAP_OFFSET, shot->shipY + MAP_OFFSET, 1);
    if (i < OBJECT_EVENTS_COUNT)
        SetObjectEventDirection(&gObjectEvents[i], shot->dir);
}

#define tSteps data[0]
#define tObj   data[1]

static void Task_Sail(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct ObjectEvent *ship = &gObjectEvents[task->tObj];
    const struct CruiseShot *shot = CurrentShot();
    u32 left;

    if (shot == NULL || !ship->active)
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    if (ship->heldMovementActive && !ObjectEventClearHeldMovementIfFinished(ship))
        return;
    if (task->tSteps >= shot->tiles)
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    left = shot->tiles - task->tSteps;
    if (shot->kind == HOENN_CRUISE_SHOT_ARRIVE && left <= 2)
        ObjectEventSetHeldMovement(ship, GetWalkSlowMovementAction(shot->dir));
    else if (shot->kind == HOENN_CRUISE_SHOT_ARRIVE)
        ObjectEventSetHeldMovement(ship, GetWalkNormalMovementAction(shot->dir));
    else
        ObjectEventSetHeldMovement(ship, GetWalkFastMovementAction(shot->dir));
    task->tSteps++;
}

// special HoennCruiseSail (then waitstate): sail the spawned ship across the shot.
void HoennCruiseSail(void)
{
    u8 obj;

    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_HOENN_CRUISE_SHIP_SPAWN, 0, 0, &obj))
    {
        ScriptContext_Enable();
        return;
    }
    gTasks[CreateTask(Task_Sail, 80)].tObj = obj;
}

#undef tSteps
#undef tObj

// special HoennCruiseNextShot (then waitstate): on to the next shot of the voyage.
void HoennCruiseNextShot(void)
{
    u32 scene = VarGet(VAR_HOENN_CRUISE_SCENE);
    const struct CruiseShot *shot;

    VarSet(VAR_HOENN_CRUISE_SCENE, scene + 1);
    shot = CurrentShot();
    if (shot == NULL)
    {
        VarSet(VAR_HOENN_CRUISE_SCENE, 0);
        ScriptContext_Enable();
        return;
    }
    WarpToShot(shot);
}

// special HoennCruiseArrive: the voyage is over. You're back where the camera was,
// the docked ship is where the sailing one stopped. STR_VAR_1 = the port.
void HoennCruiseArrive(void)
{
    const struct CruiseShot *shot = CurrentShot();
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u32 i;

    StringCopy(gStringVar1, (shot && shot->map == MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS)
                            ? COMPOUND_STRING("OLIVINE CITY") : COMPOUND_STRING("LILYCOVE CITY"));
    RemoveObjectEventByLocalIdAndMap(LOCALID_HOENN_CRUISE_SHIP_SPAWN, 0, 0);
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_SS_TIDAL)
            gObjectEvents[i].invisible = FALSE;
    }
    VarSet(VAR_HOENN_CRUISE_SCENE, 0);
    FlagSet(FLAG_HOENN_CRUISE_TAKEN);
    player->invisible = FALSE;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) && player->fieldEffectSpriteId < MAX_SPRITES)
        gSprites[player->fieldEffectSpriteId].invisible = FALSE;
    FlagClear(FLAG_TEMP_HIDE_FOLLOWER);
    UpdateFollowingPokemon();
    Overworld_ClearSavedMusic();
    PlayNewMapMusic(GetCurrLocationDefaultMusic());
}

#endif // IS_HNS
