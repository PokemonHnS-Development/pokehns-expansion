#ifndef GUARD_HOENN_H
#define GUARD_HOENN_H

// Hoenn & Seek: runtime "is this Hoenn?" helpers for the HnS build.
#include "constants/region_map_sections.h"
#include "constants/hoenn_mapsecs.h"

#if IS_HNS
// True for the map sections of the Hoenn maps added by Hoenn & Seek.
// Unlike GetRegionForSectionId() == REGION_HOENN, this is false for HnS's own
// out-of-range sections (its Battle Frontier, Trainer Hill, event islands...).
static inline bool32 IsHoennMapSec(u32 mapSecId)
{
    static const mapsec_u16_t sShared[] = { HOENN_SHARED_MAPSECS };
    u32 i;
    if (mapSecId >= HOENN_MAPSEC_FIRST && mapSecId <= HOENN_MAPSEC_LAST)
        return TRUE;
    for (i = 0; i < ARRAY_COUNT(sShared); i++)
        if (sShared[i] == mapSecId)
            return TRUE;
    return FALSE;
}

// 2.2 (Pangea): true for the twelve biome sections (2.2-01). They sit after
// every Hoenn section, so IsHoennMapSec is FALSE for them.
static inline bool32 IsPangeaMapSec(u32 mapSecId)
{
    return mapSecId >= HOENN_PANGEA_MAPSEC_FIRST && mapSecId <= HOENN_PANGEA_MAPSEC_LAST;
}
#else
static inline bool32 IsHoennMapSec(u32 mapSecId) { (void)mapSecId; return FALSE; }
static inline bool32 IsPangeaMapSec(u32 mapSecId) { (void)mapSecId; return FALSE; }
#endif

// Trainer card stamps and gym level scaling (src/hoenn_scaling.c, part 9).
#define HOENN_GYM_COUNT 8
struct Trainer;
#if IS_HNS
u32 HoennCountStamps(void);
u32 HoennGymAceLevel(void);
u32 HoennScaledAce(u32 ladder); // 2.1-02: HOENN_LADDER_* (constants/hoenn_events_2_1.h)
#define HOENN_SCALED_WILD_GAP 8 // scripted wild battles: gym-ace level - 8 (60-70, 77 after Wallace)
u8 HoennScaleTrainerMonLevel(const struct Trainer *trainer, u8 level);
struct Pokemon;
void HoennApplyTrainerEvSetting(struct Pokemon *mon, u8 ev); // 2.1.1
void HoennSetupScaledWildBattle(void);
u16 HoennGetStampCount(void);
bool32 HoennIsPetalburgGymDoor(u8 metatileBehavior); // 1.1 fix: Petalburg Gym's room doors (src/hoenn_specials.c)
u16 HoennBufferFollower(void);
void HoennPushStoneList(void);
u16 HoennStoneFromIndex(void);
void HoennPushIVList(void);
u16 HoennCheckIV(void);
u16 HoennMaxIV(void);
void HoennPushAbilityList(void);
u16 HoennCountOtherAbilities(void);
void HoennBufferAbilitySlot(void);
void HoennSetAbilitySlot(void);
// Party checks (2.0 part 2)
u16 HoennLeadIsSpecies(void);
u16 HoennFindPartySpecies(void);
// PokéGear (src/hoenn_phone.c, part 16d)
bool32 HoennTryEventCall(void);
u16 HoennSpeciesDueCall(void);
u16 HoennHiddenDueCall(void);
u16 HoennLaneADueCall(void); // src/hoenn_lane_a.c (lane setup, Nov 27)
u32 HoennObjectPaletteSpecies(u32 species); // src/hoenn_lane_a.c (part 27b)
struct ObjectEvent;
bool32 HoennPangeaPassesThrough(const struct ObjectEvent *obj); // src/hoenn_pangea_stream.c (2.2 fixes, Dec 4)
bool32 HoennLaneAOnStep(void); // src/hoenn_lane_a.c (part 32: the Ampharos ride)
bool32 HoennLaneAFollowerOverride(u32 *species, bool32 *shiny, bool32 *female); // src/hoenn_lane_a.c (part 32)
u16 HoennLaneBDueCall(void); // src/hoenn_lane_b.c
u16 Hoenn21LaneADueCall(void); // src/hoenn_2_1_lane_a.c (2.1-02)
u16 HoennNeighborStage(void);                // 2.1-15: specialvar, your progress stage for ETHAN/LYRA's lines
u16 HoennNeighborTownArm(void);             // 2.1-16: specialvar, shows/hides ETHAN/LYRA in town VAR_0x8004
u16 HoennNeighborLeaveDir(void);            // 2.1-16: specialvar, the way they move along
u16 HoennCatchTutorialBackPic(void);         // 2.1-15: the catch-tutorial back pic (WALLY's unless it's your friend's demo)
const u8 *HoennCatchTutorialString(u32 stringId, const u8 *str);
const u8 *HoennCatchTutorialWhatWill(const u8 *str);
void HoennUpdateLeaderWeekends(void); // 2.1-18: leaders' weekends (src/hoenn_2_1_lane_b.c)
u16 Hoenn21LaneBDueCall(void); // src/hoenn_2_1_lane_b.c (2.1-02)
// 2.2 (Pangea, hoenn-docs/2.2-plan.md)
void HoennPangeaOnMapLoad(void);        // 2.2-01: every map load, before OnTransition (src/hoenn_pangea.c)
void HoennPangeaStreamOnMapLoad(void); // 2.2-07, src/hoenn_pangea_stream.c
void HoennPangeaStreamUpdate(void);
bool32 HoennInPangea(void);             // 2.2-01: the current map is a Pangea biome map
u16 HoennPangeaVisitedCount(void);      // 2.2-01: specialvar, biomes visited (THE HEART counts too)
s32 HoennPangeaForcedHour(void);        // 2.2-38: the hour CELEBI's flip shows in PANGEA, or -1
void HoennPangeaTimeOnMapLoad(void);    // 2.2-38: leaving PANGEA clears the flip
bool32 HoennPangeaIsTimeCelebi(u16 graphicsId); // 2.2-38: THE HEART's CELEBI
u16 Hoenn22LaneADueCall(void);          // src/hoenn_pangea_lane_a.c (2.2-01)
u16 Hoenn22LaneBDueCall(void);          // src/hoenn_pangea_lane_b.c (2.2-01)
u16 HoennPangeaHeartGate(void);          // src/hoenn_pangea_lane_a.c (2.2-22): specialvar, the heart's gate is open; STR_VAR_1 = biomes visited
// 2.2-11, src/hoenn_pangea_lane_a.c: the unlock (bit n = HOENN_PANGEA_COND_n) and the journal's PANGEA tab
#define HOENN_PANGEA_ROW_COND  0xE0 // journal row ids of the PANGEA tab: the five conditions,
#define HOENN_PANGEA_ROW_BIOME 0xE8 // then the twelve biomes (entry ids stay below 0xE0)
#define HOENN_PANGEA_ROW_NIGHT 0xF4 // 2.2-37, TODAY rows: Pangea by night,
#define HOENN_PANGEA_ROW_SHINY 0xF5 // and where today's shiny is
u32 HoennPangeaJournalTodayRows(u8 *rows);   // 2.2-37: TODAY's Pangea rows
s32 HoennPangeaShinyBiomeToday(void);        // 2.2-37, src/hoenn_pangea_stream.c: a visited biome with a shiny out today, or -1
u32 HoennPangeaUnlockMask(void);
u16 HoennPangeaUnlockState(void);          // specialvar: conditions met (5 = open)
void HoennPangeaDebugUnlock(void);         // special (debug menu)
bool32 HoennPangeaJournalShown(void);
const u8 *HoennPangeaJournalTabName(void);
u32 HoennPangeaJournalRows(u8 *rows);
bool32 HoennPangeaJournalRowDone(u32 row);
const u8 *HoennPangeaJournalRowName(u32 row, u8 *dest);
const u8 *HoennPangeaJournalRowText(u32 row);
void HoennPangeaJournalInfo(u8 *ready, u8 *seen);
void HoennPangeaRollCredits(void);         // 2.2-30, special: save (wake at VAR_0x8004's HOENN_PANGEA_WAKE_*), then the credits
bool32 HoennPangeaCelebiFollowerOverride(u32 *species, bool32 *shiny, bool32 *female); // 2.2-40: your CELEBI follows you in PANGEA
const u8 *HoennPangeaCelebiFollowerScript(void); // 2.2-40: its talk script there, else NULL
u16 HoennPangeaCelebiFollows(void);           // 2.2-40, specialvar: a CELEBI in the party and followers on
u8 HoennCreditsPageCount(void);            // 2.2-30, src/credits_hns.c: Hoenn & Seek's pages before HnS's (0 unless rolled from THE HEART)
const u8 *HoennCreditsLine(u8 page, u8 line, bool8 *isTitle);
// 2.1-21 to 23: fan-favorite chains (src/hoenn_fan_chains.c)
void HoennUpdateFanChains(void);
bool32 HoennChainCallDue(u32 chain, u16 callFlag);
u16 HoennChainStepReady(void); // specialvar
void HoennChainStepDone(void);  // special
struct ScriptContext;
void HoennSeek_ChainPoolLine(struct ScriptContext *ctx); // callnative
// 2.1-30: RYAN and THE LIBRARIAN (src/hoenn_ryan.c)
void HoennUpdateRyan(void);
void HoennUpdateFestivals(void); // 2.3 P6: festival days (src/hoenn_festivals.c)
// 2.3 P16: unique Pokémon come back the day after a knockout (src/hoenn_respawn.c)
void HoennRespawnBattleEnded(void);
void HoennRespawnRoamerBattleEnded(u32 roamerIndex);
void HoennRespawnNewDay(void);
// 2.3 P11: OFFICER JENNY's city cases (src/hoenn_jenny.c)
void HoennUpdateJenny(void);
bool32 HoennJennyCallDue(void);
void HoennSeek_JennyText(struct ScriptContext *ctx); // callnative
void HoennRyanMet(void); // special
void HoennSeek_RyanLine(struct ScriptContext *ctx);      // callnative
// 2.1-05: the SEEKER'S JOURNAL (src/hoenn_journal.c, lane A)
void HoennJournalHeardCall(u16 call); // an event call rang (HoennTryEventCall)
// 2.1-06b: the POKéGEAR page's reading of the journal (src/hoenn_journal_page.c).
enum { HOENN_JOURNAL_NOT_HEARD, HOENN_JOURNAL_HEARD, HOENN_JOURNAL_FOUND };
u32 HoennJournalPageEntries(u32 page, u8 *entries); // entry ids on a page (TODAY too); returns how many
u32 HoennJournalEntryCount(void);
u32 HoennJournalEntryState(u32 entry);
const u8 *HoennJournalEntryName(u32 entry);  // ??? / its question / its title
const u8 *HoennJournalEntryText(u32 entry);  // its rumor or found line
const u8 *HoennJournalEntryWhen(u32 entry);  // its TODAY line, or NULL
void HoennJournalPageCounts(u32 page, u32 *found, u32 *total);
const u8 *HoennJournalPageName(u32 page);
// 2.1-06: the field notes, the professors' rewards.
u32 HoennJournalCountFound(u32 *total);
const u8 *HoennJournalFieldNote(void);
bool32 HoennJournalPageComplete(u32 page);
u16 HoennJournalPageDone(void); // specialvar, page in VAR_0x8004
// 2.1-07: the daily swarm (src/hoenn_swarm.c) and soil planting (src/hoenn_2_1_lane_a.c)
void HoennSwarmRoll(void);
bool32 HoennSwarmHere(void);
void HoennSwarmPick(u16 *species, u8 *level);
void HoennSwarmMet(void);
void HoennSwarmBufferNames(void); // special: STR_VAR_1 species, STR_VAR_2 map
void HoennPlantBerryInSoil(void); // special: VAR_ITEM_ID into the soil patch you talked to
// 2.1-08: SILVER's ladder and milestone teams (src/hoenn_silver.c)
u32 HoennSilverTier(void);
u16 HoennSilverTierForScript(void); // specialvar
// 2.1-09: SILVER's starter walks behind him (src/hoenn_silver_starter.c)
#define LOCALID_HOENN_SILVER_STARTER 250 // spawned, no template (IDs from 0xF0 need no map)
#define LOCALID_HOENN_CRUISE_SHIP_SPAWN 246 // 2.3 P17: the S.S. TIDAL sailing through a voyage shot (spawned, no template)
void HoennSilverStarterUpdate(void);
// 2.3 P17 (src/hoenn_cruise.c): the S.S. TIDAL's weekend cruise.
void HoennCruiseUpdate(void);
void HoennUpdateCruise(void);
u16 HoennSilverStarterSpecies(void);
u16 HoennSilverStarterForScript(void); // specialvar
extern const u8 HoennSeek_EventScript_SilverStarter[];
// 2.1.1: every Pokémon object talks (src/hoenn_specials.c)
extern const u8 HoennSeek_EventScript_OWMon[];
const u8 *HoennMonTalkScript(u8 objectEventId, const u8 *script);
void HoennPangeaMonVoiceLine(u16 species, const u8 *vignetteLine, const u8 **text); // 2.2-35b, 2.2-40
void HoennClearMonTalkNarration(void); // 2.2-40
// 2.1-12: the friend trainers (src/hoenn_friends.c)
struct Trainer;
bool32 HoennIsFriendTrainer(const struct Trainer *trainer);
bool32 HoennIsFriendBattle(void);
#if IS_HNS
#define HOENN_IS_FRIEND_BATTLE() HoennIsFriendBattle()
#else
#define HOENN_IS_FRIEND_BATTLE() FALSE
#endif
// Nov 29: MAVIS's egg and event moves in the move relearner (src/hoenn_move_tutor.c)
struct BoxPokemon;
u32 HoennEventTutorMoves(struct BoxPokemon *mon, u16 *moves);
bool32 HoennHasEventTutorMoves(struct BoxPokemon *mon);
#if IS_HNS
#define HOENN_TUTOR_EGG_ON() FlagGet(FLAG_HOENN_TUTOR_EGG)
#else
#define HOENN_TUTOR_EGG_ON() FALSE
#endif
u32 HoennFriendHardLevel(void);   // MAX_LEVEL in a HARD friend battle, else 0
u16 HoennFriendTalkState(void);   // specialvar
u16 HoennFriendHardUnlocked(void); // specialvar
void HoennFriendSetHard(void);    // special
u16 HoennFriendBattleEnded(void); // specialvar
u16 HoennFriendHasNameLine(void); // specialvar
u16 HoennFriendTypeReaction(void); // specialvar
bool32 HoennDanCallDue(void);      // 2.1-31 (src/hoenn_dan.c): Brendan's call about DAN's show
bool32 HoennWallpaperUnlocked(u32 wallpaper);  // 2.1-33 (src/hoenn_wallpapers.c): box wallpapers
u32 HoennWallpaperSetList(u32 set, u8 *out);   //   a set's wallpapers shown now (room for 7)
bool32 HoennWallpaperSetShown(u32 set);
const u8 *const *HoennFriendSlides(u32 trainerId); // the friend's trainer slides, or NULL
bool32 HoennFriendSwitchFunc(u32 battler);         // setdynamicswitchaifunc
void BS_HoennFriendSwitchTaunt(void);              // battle script callnative
bool32 HoennIsSilverScaled(const struct Trainer *trainer);
// Teleport to your secret base (src/hoenn_2_1_lane_b.c, 2.1-34)
void HoennRecordBaseEntrance(u32 secretBaseId);
bool32 HoennCanTeleportToBase(void);
bool32 HoennTeleportOffersBase(void);
bool32 HoennTeleportBaseDestination(void);
void HoennPrepareOwnSecretBaseWarp(void); // src/secret_base.c
// The Kangaskhan baby as your follower (src/hoenn_lane_b.c, 2.0 part 30a)
bool32 HoennIsKangaBabyGfx(u32 species);
u32 HoennFollowerPaletteSpecies(u32 species);
bool32 HoennFollowerOverride(u32 *species, bool32 *shiny, bool32 *female);
bool32 HoennSafariScriptedBattleEnd(void); // 2.0 part 30b: CB2_EndSafariBattle hook
const u8 *HoennFollowerScript(void);
extern const u8 HoennSeek_EventScript_StampedeHit[];
extern const u8 HoennSeek_EventScript_KangaBabyFollower[];
extern const u8 HoennSeek_EventScript_PangeaFollowerCelebi[]; // 2.2-40, hoenn_pangea_lane_a.inc
bool8 HoennMirageTowerRung(void); // 2.0 part 24b
u16 HoennCipherDueCall(void);      // 2.0 part 27a (src/hoenn_cipher.c)
u32 HoennNightWeekday(void);       // 27r: a night's weekday, dusk to dawn (src/hoenn_cipher.c)
// 2.0 part 35b (src/hoenn_johto_legends.c)
void HoennJohtoBeastBattleEnded(u32 roamerIndex);
u16 HoennEusineState(void);
u16 HoennHoOhClue(void);
u16 HoennForestSoilState(void);
void HoennForestSoilPlant(void);
void HoennForestSoilTake(void);
u16 HoennForestOfferings(void);
bool32 HoennLightsOnStep(void); // follow-the-lights (src/hoenn_lights.c, 2.0 part 25a)
void HoennTuneWildMon(void);
void HoennTuneWildMonSlot(void);
void HoennSetupScaledWildDouble(void);
u16 HoennOrchardBerry(void);
bool8 HoennPlayerIsRushing(void);
bool32 HoennIsCallableSpecialSlot(u32 rematchIdx);
bool32 HoennSpecialCallerAnswers(s32 rematchIdx);
const u8 *HoennPhoneCallText(u16 trainerId, bool32 *newRematchRequest);
// Absol, the Route 120 roamer (src/hoenn_roamer.c, part 22a). The hooks in
// src/roamer.c need these in every build, so the #else branch stubs them.
#define HOENN_ROAMER_TABLE_ABSOL 0xA5 // its Roamer.locationTableId: no location table
struct Pokemon;
bool32 HoennIsAbsolRoamer(u32 roamerIndex);
bool32 HoennAbsolIsAt(u32 roamerIndex, u8 mapGroup, u8 mapNum);
void HoennGetAbsolLocation(u8 *mapGroup, u8 *mapNum);
bool32 HoennRoamerSlotReserved(u32 roamerIndex);
void HoennTuneRoamerMon(u32 roamerIndex, struct Pokemon *mon);
void HoennRoamerBattleEnded(u32 roamerIndex);
u16 HoennAbsolState(void);
u16 HoennWakeAbsol(void);
u16 HoennAbsolIsOut(void);
#define HOENN_TRAINER_MON_LEVEL(trainer, level) HoennScaleTrainerMonLevel(trainer, level)
bool32 HoennIsJennyTrainer(const struct Trainer *trainer); // 2.3 P11b: JENNY's KANTO cases (src/hoenn_jenny.c)
#else
static inline bool32 HoennIsAbsolRoamer(u32 roamerIndex) { (void)roamerIndex; return FALSE; }
static inline bool32 HoennAbsolIsAt(u32 roamerIndex, u8 mapGroup, u8 mapNum) { return FALSE; }
static inline void HoennGetAbsolLocation(u8 *mapGroup, u8 *mapNum) { }
static inline bool32 HoennRoamerSlotReserved(u32 roamerIndex) { return FALSE; }
static inline void HoennTuneRoamerMon(u32 roamerIndex, struct Pokemon *mon) { }
static inline void HoennRoamerBattleEnded(u32 roamerIndex) { }
#define HOENN_TRAINER_MON_LEVEL(trainer, level) (level)
#endif

#endif // GUARD_HOENN_H
