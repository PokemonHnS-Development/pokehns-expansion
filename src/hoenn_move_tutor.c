// Hoenn & Seek: MAVIS, the move maven (Aidan, Nov 29, after the EV pass).
//
// She stands in the FALLARBOR move relearner's house and teaches, for a price,
// moves a Pokémon could otherwise never relearn:
//   EGG MOVES    any egg move of the Pokémon's first stage, for 1 BIG PEARL.
//   EVENT MOVES  a move that only a special event ever gave that line
//                (sEventMoves below), for 3 STAR PIECES.
//
// Both run in the expansion's own move relearner screen (src/move_relearner.c),
// so nothing new is drawn and nothing is saved: the script sets
// FLAG_HOENN_TUTOR_EGG or FLAG_HOENN_TUTOR_EVENT for the length of the screen
// and clears it on every way out.
//   * Egg moves: the relearner's egg list is gated on P_FLAG_EGG_MOVES, which
//     HnS leaves at 0; one hook (HOENN_TUTOR_EGG_ON) lets the flag above open it.
//   * Event moves: the relearner's tutor-move state asks HoennEventTutorMoves /
//     HoennHasEventTutorMoves first while FLAG_HOENN_TUTOR_EVENT is set.
// The relearner leaves VAR_0x8004 TRUE when a move was learned and FALSE when
// the player gave up, which is when the script charges.
//
// Scripts in data/scripts/hoenn_move_tutor.inc.
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "party_menu.h"
#include "pokemon.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/moves.h"
#include "constants/species.h"

#if IS_HNS

struct HoennEventMove
{
    u16 species;    // any stage of the line; a Pokémon matches itself and each of its pre-evolutions
    u16 move;
};

// Moves that only an event ever put on these lines. A move the species can
// learn another way (level, egg, TM or tutor) is left out at run time, so
// this list can stay generous without doubling the egg tier.
static const struct HoennEventMove sEventMoves[] =
{
    // Pokémon Box eggs (Gen 3)
    { SPECIES_ZIGZAGOON, MOVE_EXTREME_SPEED },
    { SPECIES_PICHU,     MOVE_TEETER_DANCE },
    { SPECIES_SWABLU,    MOVE_FALSE_SWIPE },
    { SPECIES_SKITTY,    MOVE_PAY_DAY },
    { SPECIES_RALTS,     MOVE_CHARM },
    { SPECIES_BAGON,     MOVE_IRON_DEFENSE },
    // Surfing and flying Pikachu
    { SPECIES_PICHU,     MOVE_SURF },
    { SPECIES_PICHU,     MOVE_FLY },
    // The beasts' movie events (2010)
    { SPECIES_RAIKOU,    MOVE_EXTREME_SPEED },
    { SPECIES_RAIKOU,    MOVE_ZAP_CANNON },
    { SPECIES_RAIKOU,    MOVE_WEATHER_BALL },
    { SPECIES_RAIKOU,    MOVE_AURA_SPHERE },
    { SPECIES_ENTEI,     MOVE_EXTREME_SPEED },
    { SPECIES_ENTEI,     MOVE_HOWL },
    { SPECIES_ENTEI,     MOVE_CRUSH_CLAW },
    { SPECIES_ENTEI,     MOVE_FLARE_BLITZ },
    { SPECIES_SUICUNE,   MOVE_EXTREME_SPEED },
    { SPECIES_SUICUNE,   MOVE_AQUA_RING },
    { SPECIES_SUICUNE,   MOVE_SHEER_COLD },
    { SPECIES_SUICUNE,   MOVE_AIR_SLASH },
    // The shiny Rayquaza event (2015)
    { SPECIES_RAYQUAZA,  MOVE_V_CREATE },
    // Mythicals
    { SPECIES_JIRACHI,   MOVE_DRACO_METEOR },
    { SPECIES_CELEBI,    MOVE_NASTY_PLOT },
    { SPECIES_VICTINI,   MOVE_V_CREATE },
    // Aidan's picks (Nov 29): old event and Gen 3 tutor gifts. A table entry
    // also covers the species' evolutions (Lickitung -> Lickilicky, Magmar ->
    // Magmortar, Electabuzz -> Electivire). Left out because they are already
    // learnable here: Snorlax's SELF-DESTRUCT (Munchlax egg move), Clefable's
    // SOFT-BOILED (tutor) and Zigzagoon's BELLY DRUM (level-up).
    { SPECIES_MEW,        MOVE_TELEPORT },
    { SPECIES_MEW,        MOVE_HYPNOSIS },
    { SPECIES_MEW,        MOVE_SYNTHESIS },
    { SPECIES_MEWTWO,     MOVE_SELF_DESTRUCT },
    { SPECIES_BLISSEY,    MOVE_WISH },
    { SPECIES_SALAMENCE,  MOVE_WISH },
    { SPECIES_HYPNO,      MOVE_WISH },
    { SPECIES_HYPNO,      MOVE_BATON_PASS },
    { SPECIES_KANGASKHAN, MOVE_WISH },
    { SPECIES_LICKITUNG,  MOVE_WISH },
    { SPECIES_WAILORD,    MOVE_SELF_DESTRUCT },
    { SPECIES_ARTICUNO,   MOVE_BATON_PASS },
    { SPECIES_ZAPDOS,     MOVE_BATON_PASS },
    { SPECIES_MOLTRES,    MOVE_BATON_PASS },
    { SPECIES_LUNATONE,   MOVE_BATON_PASS },
    { SPECIES_MAGMAR,     MOVE_FOLLOW_ME },
    { SPECIES_ELECTABUZZ, MOVE_FOLLOW_ME },
    { SPECIES_VILEPLUME,  MOVE_LEECH_SEED },
};

static bool32 LineMatches(u32 species, u32 tableSpecies)
{
    while (species != SPECIES_NONE)
    {
        if (species == tableSpecies)
            return TRUE;
        species = GetSpeciesPreEvolution(species);
    }
    return FALSE;
}

static u32 FirstStage(u32 species)
{
    while (GetSpeciesPreEvolution(species) != SPECIES_NONE)
        species = GetSpeciesPreEvolution(species);
    return species;
}

// TRUE if the species could learn the move without an event.
static bool32 LearnableOtherwise(u32 species, u32 move)
{
    const struct LevelUpMove *levelUp = GetSpeciesLevelUpLearnset(species);
    const u16 *egg = GetSpeciesEggMoves(FirstStage(species));
    u32 i;

    if (CanLearnTeachableMove(species, move))
        return TRUE;
    for (i = 0; levelUp[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (levelUp[i].move == move)
            return TRUE;
    }
    for (i = 0; egg[i] != MOVE_UNAVAILABLE; i++)
    {
        if (egg[i] == move)
            return TRUE;
    }
    return FALSE;
}

// The move relearner's list while MAVIS teaches event moves. `moves` may be NULL
// (just counting).
u32 HoennEventTutorMoves(struct BoxPokemon *mon, u16 *moves)
{
    u32 species = GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG);
    u32 i, j, n = 0;

    if (species == SPECIES_EGG || species == SPECIES_NONE)
        return 0;
    for (i = 0; i < ARRAY_COUNT(sEventMoves); i++)
    {
        u32 move = sEventMoves[i].move;
        bool32 listed = FALSE;

        if (!LineMatches(species, sEventMoves[i].species))
            continue;
        if (BoxMonKnowsMove(mon, move) || LearnableOtherwise(species, move))
            continue;
        for (j = 0; moves != NULL && j < n; j++)
        {
            if (moves[j] == move)
                listed = TRUE;
        }
        if (listed)
            continue;
        if (moves != NULL)
            moves[n] = move;
        n++;
    }
    return n;
}

bool32 HoennHasEventTutorMoves(struct BoxPokemon *mon)
{
    return HoennEventTutorMoves(mon, NULL) != 0;
}

// special HoennTutorClear: the relearner is back to HnS's own rules.
void HoennTutorClear(void)
{
    FlagClear(FLAG_HOENN_TUTOR_EGG);
    FlagClear(FLAG_HOENN_TUTOR_EVENT);
}

#endif // IS_HNS
