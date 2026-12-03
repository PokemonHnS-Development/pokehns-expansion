// Hoenn & Seek 2.3 P15: unique Pokémon come back (Brock, Dec 3).
//
// No Pokédex softlock. HnS's one-time encounters (Sudowoodo, Snorlax, the
// legendaries, the Alola statics...) hide for good after a knockout, and only
// the next Hall of Fame brings most of them back. From 2.3 P15:
//   caught       gone for good (as before)
//   knocked out  back the next day (after midnight)
//   it fled      back the next day (a Roar, Teleport or Whirlwind of its own)
//   you ran      still there (as before)
//
// How: every encounter has a "respawn" flag (FLAG_HOENN_RESPAWN_*, 2.3 P15's
// section of constants/hoenn_events.h). Its script calls
//     setvar VAR_0x8004, FLAG_HOENN_RESPAWN_<NAME>
//     special HoennRespawnBattleEnded
// right after the battle, which sets the flag after a knockout and clears it
// after a catch. The daily reset (HoennClearDailyFlags, src/hoenn_flags.c)
// then calls HoennRespawnNewDay, which brings back every encounter whose flag
// is set, the way sRespawns below says: by clearing the flag its map reads
// (an object's hide flag, or HnS's "defeated" flag), or by setting a state
// var (Ho-Oh and Lugia: HnS's post-story state 4, which is what its Hall of
// Fame does; parts 34b and 35b still gate that state).
//
// Roamers (Raikou, Entei, the Kanto Latias or Latios) have one flag per
// roamer slot instead: HoennRespawnRoamerBattleEnded notes a knockout (the
// battle then marks the roamer inactive), and the next day the same Pokémon
// (same IVs, nature, shininess) roams again at full health. Absol has its own
// rule (the Route 120 cliff scene, src/hoenn_roamer.c) and is left out.
//
// The hack's own 2.0-2.2 events already come back on their own schedule (a
// daily, nightly or weekly flag) and aren't in this table; hoenn-docs and the
// 2.3 P15 PR list every encounter with its rule.

#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "pokemon.h"
#include "roamer.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "hoenn.h"

#if IS_HNS
#include "constants/hoenn_events.h"

struct HoennRespawn
{
    u16 respawnFlag; // set by the battle script after a knockout
    u16 clearFlag;   // cleared the next day (0: none)
    u16 var;         // set to `value` the next day (0: none)
    u16 value;
};

static const struct HoennRespawn sRespawns[] =
{
    // Johto and Kanto
    { FLAG_HOENN_RESPAWN_SUDOWOODO, FLAG_HIDE_SUDOWOODO },
    { FLAG_HOENN_RESPAWN_SNORLAX,   FLAG_HIDE_VERMILION_SNORLAX },
    { FLAG_HOENN_RESPAWN_PICHU,     FLAG_HIDE_VIRIDIAN_FOREST_SPIKY_EARED_PICHU },
    // The GS BALL Celebi's scene can't run twice (KURT takes the ball), so a
    // Celebi that wasn't caught comes back as HnS's "second" Celebi, a plain
    // Lv 40 encounter at the shrine that HnS only shows after a Hall of Fame.
    { FLAG_HOENN_RESPAWN_CELEBI,    FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI },
    { FLAG_HOENN_RESPAWN_SUICUNE,   FLAG_HIDE_ROUTE25_SUICUNE },
    // The roofs read only VAR_COMPLETED_*: 3 = gone, 4 = the post-story bird.
    { FLAG_HOENN_RESPAWN_HO_OH,     FLAG_HIDE_HO_OH, VAR_COMPLETED_HO_OH, 4 },
    { FLAG_HOENN_RESPAWN_LUGIA,     FLAG_HIDE_LUGIA, VAR_COMPLETED_LUGIA, 4 },
    // The islands' map scripts read HnS's "defeated" flags.
    { FLAG_HOENN_RESPAWN_MEW,       FLAG_DEFEATED_MEW },
    { FLAG_HOENN_RESPAWN_DEOXYS,    FLAG_DEFEATED_DEOXYS },
    // Sinjoh Ruins
    { FLAG_HOENN_RESPAWN_REGIROCK,  FLAG_HIDE_SINJOHRUINS_REGIROCK },
    { FLAG_HOENN_RESPAWN_REGICE,    FLAG_HIDE_SINJOHRUINS_REGICE },
    { FLAG_HOENN_RESPAWN_REGISTEEL, FLAG_HIDE_SINJOHRUINS_REGISTEEL },
    { FLAG_HOENN_RESPAWN_REGIELEKI, FLAG_HIDE_SINJOHRUINS_REGIELEKI },
    { FLAG_HOENN_RESPAWN_REGIDRAGO, FLAG_HIDE_SINJOHRUINS_REGIDRAGO },
    { FLAG_HOENN_RESPAWN_REGIGIGAS, FLAG_HIDE_SINJOHRUINS_REGIGIGAS },
    { FLAG_HOENN_RESPAWN_ARCEUS,    FLAG_HIDE_SINJOHRUINS_ARCEUSROOM_ARCEUS },
    // Alola
    { FLAG_HOENN_RESPAWN_TAPU_KOKO, FLAG_HIDE_TAPU_KOKO },
    { FLAG_HOENN_RESPAWN_TAPU_LELE, FLAG_HIDE_TAPU_LELE },
    { FLAG_HOENN_RESPAWN_TAPU_BULU, FLAG_HIDE_TAPU_BULU },
    { FLAG_HOENN_RESPAWN_TAPU_FINI, FLAG_HIDE_TAPU_FINI },
    { FLAG_HOENN_RESPAWN_MAROWAK_ALOLA,   FLAG_HIDE_MAROWAK_ALOLA },
    { FLAG_HOENN_RESPAWN_DUGTRIO_ALOLA,   FLAG_HIDE_DUGTRIO_ALOLA },
    { FLAG_HOENN_RESPAWN_RAICHU_ALOLA,    FLAG_HIDE_RAICHU_ALOLA },
    { FLAG_HOENN_RESPAWN_EXEGGUTOR_ALOLA, FLAG_HIDE_EXEGGUTOR_ALOLA },
    { FLAG_HOENN_RESPAWN_GOLEM_ALOLA,     FLAG_HIDE_GOLEM_ALOLA },
    { FLAG_HOENN_RESPAWN_SANDSLASH_ALOLA, FLAG_HIDE_SANDSLASH_ALOLA },
    { FLAG_HOENN_RESPAWN_NINETALES_ALOLA, FLAG_HIDE_NINETALES_ALOLA },
    { FLAG_HOENN_RESPAWN_MUK_ALOLA,       FLAG_HIDE_MUK_ALOLA },
};

// Every respawn flag is in the table or is a roamer slot's, and they fit.
STATIC_ASSERT(ARRAY_COUNT(sRespawns) == FLAG_HOENN_RESPAWN_ROAMER_0 - HOENN_RESPAWN_FLAGS, HoennRespawnTableCoversFlags);
STATIC_ASSERT(FLAG_HOENN_RESPAWN_ROAMER_0 + ROAMER_COUNT <= HOENN_RESPAWN_FLAGS + HOENN_RESPAWN_FLAGS_COUNT, HoennRespawnRoamerFlagsFit);
STATIC_ASSERT(HOENN_RESPAWN_FLAGS + HOENN_RESPAWN_FLAGS_COUNT <= HOENN_FLAGS_BLOCKS_END, HoennRespawnFlagsInSpare);

// special HoennRespawnBattleEnded (VAR_0x8004 = the encounter's respawn flag),
// right after the battle. Leaves VAR_RESULT alone, so the script can read the
// outcome after it.
void HoennRespawnBattleEnded(void)
{
    u16 flag = gSpecialVar_0x8004;

    switch (gBattleOutcome)
    {
    case B_OUTCOME_WON:            // knocked out
    case B_OUTCOME_MON_FLED:       // it fled on its own
    case B_OUTCOME_MON_TELEPORTED:
        FlagSet(flag);
        break;
    case B_OUTCOME_CAUGHT:
        FlagClear(flag);
        break;
    }
}

// The roamer hook (HoennRoamerBattleEnded, src/hoenn_roamer.c), before
// battle_main.c decides whether the roamer stays active. It uses battle_main's
// own test, so anything that ends the roamer except a catch brings it back.
void HoennRespawnRoamerBattleEnded(u32 roamerIndex)
{
    bool32 removed;

#ifndef BUGFIX
    removed = (gBattleOutcome & B_OUTCOME_WON) != 0; // also a Roar's B_OUTCOME_PLAYER_TELEPORTED (battle_main.c)
#else
    removed = (gBattleOutcome == B_OUTCOME_WON);
#endif
    if (roamerIndex >= ROAMER_COUNT || HoennIsAbsolRoamer(roamerIndex))
        return;
    if (removed && gBattleOutcome != B_OUTCOME_CAUGHT)
        FlagSet(FLAG_HOENN_RESPAWN_ROAMER_0 + roamerIndex);
    else
        FlagClear(FLAG_HOENN_RESPAWN_ROAMER_0 + roamerIndex);
}

// The same roamer, healed, back on the map. A slot that's active again by now
// (a Hall of Fame filled it with a new roamer) is left alone.
static void ReviveRoamer(u32 roamerIndex)
{
    struct Roamer *roamer = &gSaveBlock1Ptr->roamer[roamerIndex];
    struct Pokemon mon;

    if (roamer->active || roamer->species == SPECIES_NONE)
        return;
    CreateMonWithIVsPersonality(&mon, roamer->species, roamer->level, roamer->ivs, roamer->personality);
    roamer->hp = GetMonData(&mon, MON_DATA_MAX_HP);
    roamer->statusA = 0;
    roamer->statusB = 0;
    roamer->active = TRUE;
    RoamerMoveToOtherLocationSet(roamerIndex);
}

// Called by HoennClearDailyFlags (src/hoenn_flags.c) once a day, at midnight.
void HoennRespawnNewDay(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRespawns); i++)
    {
        const struct HoennRespawn *respawn = &sRespawns[i];

        if (!FlagGet(respawn->respawnFlag))
            continue;
        FlagClear(respawn->respawnFlag);
        if (respawn->clearFlag != 0)
            FlagClear(respawn->clearFlag);
        if (respawn->var != 0)
            VarSet(respawn->var, respawn->value);
    }
    for (i = 0; i < ROAMER_COUNT; i++)
    {
        if (!FlagGet(FLAG_HOENN_RESPAWN_ROAMER_0 + i))
            continue;
        FlagClear(FLAG_HOENN_RESPAWN_ROAMER_0 + i);
        ReviveRoamer(i);
    }
}

#endif // IS_HNS
