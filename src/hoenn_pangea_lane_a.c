// Hoenn & Seek 2.2 (Pangea), lane A (hoenn-docs/lanes/2.2-lanes.md; status in 2.2-lane-a.md).
//
// Each 2.2 lane keeps its C code in its own files (this one, or the system
// files the lane owns: lanes doc, rule 2) so the two lanes never edit the same
// lines. Scripts and texts: data/scripts/hoenn_pangea_lane_a.inc. Flags and
// vars: lane A's section of constants/hoenn_events_2_2.h.
//
// - Hoenn22LaneADueCall(): lane A's PokéGear event calls. The chain is
//   GetDueEventCall (src/hoenn_phone.c) → ... → Hoenn21LaneBDueCall (2.1's
//   last) → Hoenn22LaneADueCall → Hoenn22LaneBDueCall. Add one `if` per call, in
//   the order they should ring; IDs come from lane A's 2.2 range in
//   constants/hoenn_phone.h. A call by Brendan or May checks FLAG_HOENN_BM_PHONE
//   itself (2.1-15's note).
// - HoennPangeaHeartGate() (2.2-22): the heart's gate in SUNKEN RUINS opens once
//   the other eleven biomes are visited (plan 3.6). TRUE when open; the number of
//   biomes visited so far (THE HEART not counted) goes in STR_VAR_1.
// - The unlock (2.2-11, plan 2 and 5.6): HoennPangeaUnlockMask() has one bit
//   per HOENN_PANGEA_COND_* (constants/hoenn_events_2_2.h). The dex condition
//   reads sHoennDexScope, the 416 in-scope national dex numbers that
//   tools/hoenn/living_dex.py writes (src/data/hoenn_pangea_dex_scope.h), so
//   the unlock asks for exactly what the living dex check proves is catchable.
//   The debug menu's "H&S Pangea unlock" sets FLAG_HOENN_PANGEA_DEBUG_UNLOCK,
//   which makes every condition count as met.
// - The journal's PANGEA tab (src/hoenn_journal_page.c draws it): shown once
//   the final Red is beaten. Its rows are the five conditions, then (after the
//   first visit) the twelve biomes; HoennPangeaJournal* below give their names,
//   ticks and texts. Pangea has no journal.json entry of its own: "every
//   journal entry found" is one of the conditions, so an entry found inside
//   Pangea could never be found in time (decided in 2.2-11; plan 5.8 had one).
// - Getting out (plan 3.7): Fly, Teleport, Dig and Escape Rope check
//   IsPangeaMapSec (include/hoenn.h) at their own call sites; CELEBI at THE
//   EDGE is the way home.
// - The finale (2.2-30, plan 5.9): CLAUDE in THE HEART gives the message, then
//   `special HoennPangeaRollCredits` saves the game with the continue warp set
//   to where you'll wake (VAR_0x8004: the ILEX shrine, or beside CLAUDE for a
//   replay), as GameClear does for HnS's own ending, and starts HnS's credits
//   (src/credits_hns.c). sRollingFromHeart makes that engine print Hoenn &
//   Seek's pages first (data/hoenn/credits.json -> tools/hoenn/gen_hoenn_credits.py
//   -> src/data/hoenn_credits.h); the credits end in a soft reset, which clears
//   it with the rest of EWRAM, and Continue lands you at the warp. The shrine's
//   wake-up line runs from Ilex Forest's frame table on FLAG_HOENN_PANGEA_WAKING.
#include "global.h"
#include "battle_setup.h"
#include "credits.h"
#include "load_save.h"
#include "main.h"
#include "overworld.h"
#include "save.h"
#include "event_data.h"
#include "hoenn.h"
#include "pokedex.h"
#include "pokemon.h"
#include "event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/species.h"
#include "region_map.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/hoenn_journal.h"
#include "constants/hoenn_phone.h"
#include "constants/opponents.h"
#include "constants/maps.h"
#include "string_util.h"

#if IS_HNS

#include "data/hoenn_pangea_dex_scope.h"

static bool32 InDexScope(u32 n)
{
    return n / 8 < ARRAY_COUNT(sHoennDexScope) && (sHoennDexScope[n / 8] >> (n % 8)) & 1;
}

// How many in-scope species are caught (of HOENN_DEX_SCOPE_COUNT).
static u32 CountScopeCaught(void)
{
    u32 n, count = 0;
    for (n = 1; n < ARRAY_COUNT(sHoennDexScope) * 8; n++)
        if (InDexScope(n) && GetSetPokedexFlag(n, FLAG_GET_CAUGHT))
            count++;
    return count;
}

static u32 CountHardFriends(void)
{
    return FlagGet(FLAG_HOENN_HARD_BEAT_BRIDGETTE) + FlagGet(FLAG_HOENN_HARD_BEAT_AIDAN) + FlagGet(FLAG_HOENN_HARD_BEAT_BROCK);
}

static bool32 CondMet(u32 cond)
{
    if (FlagGet(FLAG_HOENN_PANGEA_DEBUG_UNLOCK))
        return TRUE;
    switch (cond)
    {
    case HOENN_PANGEA_COND_CHAMPION: // Johto's league (HnS's game clear), Kanto's, and Wallace
        return FlagGet(FLAG_SYS_GAME_CLEAR) && FlagGet(FLAG_IS_KANTO_CHAMPION) && FlagGet(FLAG_HOENN_STAMP_WALLACE);
    case HOENN_PANGEA_COND_DEX:
        return CountScopeCaught() == HOENN_DEX_SCOPE_COUNT;
    case HOENN_PANGEA_COND_JOURNAL:
        return HoennJournalPageComplete(HOENN_JOURNAL_PAGE_JOHTO)
            && HoennJournalPageComplete(HOENN_JOURNAL_PAGE_KANTO)
            && HoennJournalPageComplete(HOENN_JOURNAL_PAGE_HOENN);
    case HOENN_PANGEA_COND_RED:
        return HasTrainerBeenFought(TRAINER_RED_POSTOBC_HNS);
    case HOENN_PANGEA_COND_FRIENDS:
        return CountHardFriends() == 3;
    }
    return FALSE;
}

u32 HoennPangeaUnlockMask(void)
{
    u32 i, mask = 0;
    for (i = 0; i < HOENN_PANGEA_COND_COUNT; i++)
        if (CondMet(i))
            mask |= 1 << i;
    return mask;
}

// specialvar VAR_RESULT, HoennPangeaUnlockState: how many of the five
// conditions are met (HOENN_PANGEA_COND_COUNT = CELEBI takes you).
u16 HoennPangeaUnlockState(void)
{
    u32 mask = HoennPangeaUnlockMask(), count = 0;
    for (; mask != 0; mask >>= 1)
        count += mask & 1;
    return count;
}

// The cheap checks first, so the phone's step hook (every 16 steps) only
// walks the dex and the journal once the rest are done.
static bool32 PangeaUnlocked(void)
{
    if (FlagGet(FLAG_HOENN_PANGEA_DEBUG_UNLOCK))
        return TRUE;
    return CondMet(HOENN_PANGEA_COND_RED) && CondMet(HOENN_PANGEA_COND_FRIENDS) && CondMet(HOENN_PANGEA_COND_CHAMPION)
        && CondMet(HOENN_PANGEA_COND_JOURNAL) && CondMet(HOENN_PANGEA_COND_DEX);
}

// special HoennPangeaDebugUnlock (debug menu): every condition counts as met.
void HoennPangeaDebugUnlock(void)
{
    FlagSet(FLAG_HOENN_PANGEA_DEBUG_UNLOCK);
}

// ---- The journal's PANGEA tab ----------------------------------------------

static const u8 sText_PangeaTab[] = _("PANGEA");
static const u8 sText_CondName_Champion[] = _("Every league won");
static const u8 sText_CondName_Dex[] = _("A full POKéDEX");
static const u8 sText_CondName_Journal[] = _("A finished journal");
static const u8 sText_CondName_Red[] = _("RED, one last time");
static const u8 sText_CondName_Friends[] = _("Three friends, HARD");
static const u8 sText_Cond_Champion[] = _("Champion of JOHTO, KANTO and HOENN:\nevery league won, WALLACE too.");
static const u8 sText_Cond_Dex[] = _("Every POKéMON that can be caught,\ncaught: {STR_VAR_1} of {STR_VAR_2} so far.");
static const u8 sText_Cond_Journal[] = _("Every JOHTO, KANTO and HOENN entry\nin this journal found.");
static const u8 sText_Cond_Red[] = _("RED at the peak of MT. SILVER,\nafter the SINJOH RUINS.");
static const u8 sText_Cond_Friends[] = _("BRIDGETTE, AIDAN and BROCK beaten\non HARD: {STR_VAR_1} of 3 so far.");
static const u8 sText_Biome_Seen[] = _("You've walked here.");
static const u8 sText_Biome_Unseen[] = _("Not seen yet.");
static const u8 sText_NightName[] = _("PANGEA by night");
static const u8 sText_Night[] = _("From 7 PM to 6 AM, a night group\ncomes out on every spot. THE HEART's\nCELEBI can turn day to night, too.");
static const u8 sText_ShinyName[] = _("A shiny in PANGEA");
static const u8 sText_Shiny[] = _("Word is a shiny POKéMON is out in\n{STR_VAR_1} today. It won't be\nthere tomorrow!");
static const u8 sText_PangeaReady[] = _("Ready: {STR_VAR_1} of {STR_VAR_2}");
static const u8 sText_PangeaSeen[] = _("Biomes: {STR_VAR_1} of {STR_VAR_2}");

static const u8 *const sCondNames[HOENN_PANGEA_COND_COUNT] =
{
    [HOENN_PANGEA_COND_CHAMPION] = sText_CondName_Champion,
    [HOENN_PANGEA_COND_DEX]      = sText_CondName_Dex,
    [HOENN_PANGEA_COND_JOURNAL]  = sText_CondName_Journal,
    [HOENN_PANGEA_COND_RED]      = sText_CondName_Red,
    [HOENN_PANGEA_COND_FRIENDS]  = sText_CondName_Friends,
};

static const u8 *const sCondTexts[HOENN_PANGEA_COND_COUNT] =
{
    [HOENN_PANGEA_COND_CHAMPION] = sText_Cond_Champion,
    [HOENN_PANGEA_COND_DEX]      = sText_Cond_Dex,
    [HOENN_PANGEA_COND_JOURNAL]  = sText_Cond_Journal,
    [HOENN_PANGEA_COND_RED]      = sText_Cond_Red,
    [HOENN_PANGEA_COND_FRIENDS]  = sText_Cond_Friends,
};

bool32 HoennPangeaJournalShown(void)
{
    return CondMet(HOENN_PANGEA_COND_RED);
}

const u8 *HoennPangeaJournalTabName(void)
{
    return sText_PangeaTab;
}

static bool32 AnyBiomeVisited(void)
{
    return FlagGet(FLAG_HOENN_PANGEA_VISITED_EDGE);
}

// Row ids: HOENN_PANGEA_ROW_COND + condition, HOENN_PANGEA_ROW_BIOME + biome.
u32 HoennPangeaJournalRows(u8 *rows)
{
    u32 i, n = 0;
    for (i = 0; i < HOENN_PANGEA_COND_COUNT; i++)
        rows[n++] = HOENN_PANGEA_ROW_COND + i;
    if (AnyBiomeVisited())
        for (i = 0; i < HOENN_PANGEA_BIOME_COUNT; i++)
            rows[n++] = HOENN_PANGEA_ROW_BIOME + i;
    return n;
}

// 2.2-37: the rows TODAY adds once you've been to PANGEA: the night groups,
// and the biome with a shiny out today (if you've been there).
u32 HoennPangeaJournalTodayRows(u8 *rows)
{
    u32 n = 0;
    if (!AnyBiomeVisited())
        return 0;
    rows[n++] = HOENN_PANGEA_ROW_NIGHT;
    if (HoennPangeaShinyBiomeToday() >= 0)
        rows[n++] = HOENN_PANGEA_ROW_SHINY;
    return n;
}

bool32 HoennPangeaJournalRowDone(u32 row)
{
    if (row >= HOENN_PANGEA_ROW_NIGHT)
        return FALSE; // TODAY's rows (2.2-37) have no tick
    if (row >= HOENN_PANGEA_ROW_BIOME)
        return FlagGet(FLAG_HOENN_PANGEA_VISITED_FIRST + row - HOENN_PANGEA_ROW_BIOME);
    return CondMet(row - HOENN_PANGEA_ROW_COND);
}

// The biome rows use the map section's own name (the location popup's), so
// they always match what you saw there. `dest` holds it.
const u8 *HoennPangeaJournalRowName(u32 row, u8 *dest)
{
    if (row == HOENN_PANGEA_ROW_NIGHT)
        return sText_NightName;
    if (row == HOENN_PANGEA_ROW_SHINY)
        return sText_ShinyName;
    if (row >= HOENN_PANGEA_ROW_BIOME)
    {
        GetMapNameGeneric(dest, HOENN_PANGEA_MAPSEC_FIRST + row - HOENN_PANGEA_ROW_BIOME);
        return dest;
    }
    return sCondNames[row - HOENN_PANGEA_ROW_COND];
}

// The row's line, with STR_VAR_1/2 filled for the counting conditions.
const u8 *HoennPangeaJournalRowText(u32 row)
{
    if (row == HOENN_PANGEA_ROW_NIGHT)
        return sText_Night;
    if (row == HOENN_PANGEA_ROW_SHINY)
    {
        GetMapNameGeneric(gStringVar1, HOENN_PANGEA_MAPSEC_FIRST + HoennPangeaShinyBiomeToday());
        return sText_Shiny;
    }
    if (row >= HOENN_PANGEA_ROW_BIOME)
        return HoennPangeaJournalRowDone(row) ? sText_Biome_Seen : sText_Biome_Unseen;
    row -= HOENN_PANGEA_ROW_COND;
    if (row == HOENN_PANGEA_COND_DEX)
    {
        ConvertIntToDecimalStringN(gStringVar1, CountScopeCaught(), STR_CONV_MODE_LEFT_ALIGN, 3);
        ConvertIntToDecimalStringN(gStringVar2, HOENN_DEX_SCOPE_COUNT, STR_CONV_MODE_LEFT_ALIGN, 3);
    }
    else if (row == HOENN_PANGEA_COND_FRIENDS)
    {
        ConvertIntToDecimalStringN(gStringVar1, CountHardFriends(), STR_CONV_MODE_LEFT_ALIGN, 1);
    }
    return sCondTexts[row];
}

// The tab's left column: "Ready: X of 5", and "Biomes: X of 12" once you've
// been. Writes the lines into `ready` and `seen` (`seen` empty before).
void HoennPangeaJournalInfo(u8 *ready, u8 *seen)
{
    ConvertIntToDecimalStringN(gStringVar1, HoennPangeaUnlockState(), STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, HOENN_PANGEA_COND_COUNT, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(ready, sText_PangeaReady);
    seen[0] = EOS;
    if (AnyBiomeVisited())
    {
        ConvertIntToDecimalStringN(gStringVar1, HoennPangeaVisitedCount(), STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar2, HOENN_PANGEA_BIOME_COUNT, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringExpandPlaceholders(seen, sText_PangeaSeen);
    }
}

u16 HoennPangeaHeartGate(void)
{
    u32 i, count = 0;
    for (i = 0; i < HOENN_PANGEA_BIOME_COUNT; i++)
        if (i != HOENN_PANGEA_HEART && FlagGet(FLAG_HOENN_PANGEA_VISITED_FIRST + i))
            count++;
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    return count == HOENN_PANGEA_BIOME_COUNT - 1;
}

// ---- 2.2-30: the credits ---------------------------------------------------
#include "data/hoenn_credits.h"

static EWRAM_DATA bool8 sRollingFromHeart = FALSE;

// src/overworld.c defines it without a header declaration (GameClear uses the heal-location one).
void SetContinueGameWarp(s8 mapGroup, s8 mapNum, s8 warpId, s8 x, s8 y);

u8 HoennCreditsPageCount(void)
{
    return sRollingFromHeart ? HOENN_CREDITS_PAGE_COUNT : 0;
}

const u8 *HoennCreditsLine(u8 page, u8 line, bool8 *isTitle)
{
    *isTitle = (sHoennCreditsTitles[page] >> line) & 1;
    return sHoennCreditsPages[page][line];
}

void HoennPangeaRollCredits(void)
{
    if (gSpecialVar_0x8004 == HOENN_PANGEA_WAKE_HEART)
    {
        // beside CLAUDE, on the tile you talk to it from
        SetContinueGameWarp(MAP_GROUP(MAP_PANGEA_HEART_HOENN), MAP_NUM(MAP_PANGEA_HEART_HOENN), WARP_ID_NONE, 27, 23);
    }
    else
    {
        // in front of the ILEX shrine, where CELEBI's scenes start and end
        SetContinueGameWarp(MAP_GROUP(MAP_ILEX_FOREST_HNS), MAP_NUM(MAP_ILEX_FOREST_HNS), WARP_ID_NONE, 32, 37);
        FlagSet(FLAG_HOENN_PANGEA_WAKING);
    }
    SetContinueGameWarpStatus();
    FlagSet(FLAG_HOENN_PANGEA_CREDITS_SEEN);
    TrySavingData(SAVE_NORMAL);
    sRollingFromHeart = TRUE;
    SetMainCallback2(CB2_StartCreditsSequence);
}

u16 Hoenn22LaneADueCall(void)
{
    // ELM: KURT felt the ILEX shrine stir, so everything's done (plan 3.9).
    // Not once you've been (you found the shrine before he called), and never
    // inside Pangea.
    if (!FlagGet(FLAG_HOENN_CALL_PANGEA_ELM) && !FlagGet(FLAG_HOENN_PANGEA_ENTERED)
     && !HoennInPangea() && PangeaUnlocked())
        return HOENN_CALL_PANGEA_ELM;
    // (2.2-39: MAY's call after the heart is gone. ETHAN or LYRA find you at
    // the ILEX shrine in person instead; Aidan, Dec 4: it happens in Johto.)
    return Hoenn22LaneBDueCall(); // lane B's 2.2 calls come next
}

#endif // IS_HNS

// ---------------------------------------------------------------- 2.2-40 your own CELEBI
// You caught the one CELEBI of your time, so it's yours that takes you to PANGEA (Aidan,
// Dec 4): the ILEX shrine only opens with a CELEBI in the party, and in PANGEA that CELEBI
// is your follower, whatever leads the party. Talking to it asks to go home
// (HoennSeek_EventScript_PangeaFollowerCelebi), so THE EDGE's CELEBI is only a fallback
// for when followers are switched off (or no CELEBI is with you: an old save or a debug
// warp). THE HEART's CELEBI is that time's own, wild one.

// The party slot of the first CELEBI (eggs don't count), or PARTY_SIZE.
static u32 PartyCelebiSlot(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_CELEBI)
            return i;
    return PARTY_SIZE;
}

// The same switches UpdateFollowingPokemon checks before it shows any follower.
static bool32 FollowersOn(void)
{
    return OW_FOLLOWERS_ENABLED && !FlagGet(B_FLAG_FOLLOWERS_DISABLED)
        && gSaveBlock3Ptr->challengeSettings.followerEnable != 1;
}

// Called by HoennLaneAFollowerOverride (src/hoenn_lane_a.c), from GetFollowerInfo: in
// PANGEA your CELEBI follows you, shiny if yours is.
bool32 HoennPangeaCelebiFollowerOverride(u32 *species, bool32 *shiny, bool32 *female)
{
    u32 slot;

    if (!HoennInPangea() || (slot = PartyCelebiSlot()) == PARTY_SIZE)
        return FALSE;
    *species = SPECIES_CELEBI;
    *shiny = IsMonShiny(&gPlayerParty[slot]) ? OBJ_EVENT_MON_SHINY : 0;
    *female = FALSE;
    return TRUE;
}

// Called first by HoennFollowerScript (src/hoenn_lane_b.c): talking to it in PANGEA.
const u8 *HoennPangeaCelebiFollowerScript(void)
{
    if (!HoennInPangea() || PartyCelebiSlot() == PARTY_SIZE)
        return NULL;
    return HoennSeek_EventScript_PangeaFollowerCelebi;
}

// specialvar VAR_RESULT, HoennPangeaCelebiFollows: TRUE when your CELEBI walks with you
// in PANGEA (one in the party and followers on). THE EDGE's OnTransition hides its own
// CELEBI then.
u16 HoennPangeaCelebiFollows(void)
{
    return PartyCelebiSlot() != PARTY_SIZE && FollowersOn();
}
