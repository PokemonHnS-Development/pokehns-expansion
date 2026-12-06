// Hoenn & Seek (part 13): script specials for Hoenn dialogue and gifts.
#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "constants/characters.h"
#include "hoenn.h"
#include "item.h"
#include "list_menu.h"
#include "malloc.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "rtc.h"
#include "script.h"
#include "script_menu.h"
#include "sound.h"
#include "string_util.h"
#include "text.h"
#include "constants/abilities.h"
#include "constants/metatile_behaviors.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/game_stat.h"
#include "constants/weather.h"
#include "constants/opponents.h"
#include "constants/hoenn_custom.h"

#if IS_HNS

// Fake-fight flags sit above every real Hoenn trainer flag.
STATIC_ASSERT(HOENN_TRAINER_FLAGS_START + TRAINERS_COUNT_HNS - HOENN_TRAINERS_START <= HOENN_FAKE_FLAGS_START, HoennFakeFlagsOverlapTrainers);

// callnative HoennSeek_EndScriptIfSeeing (part 14): a trainer's sight check runs
// the object's script until it reaches an effect, and walks up if it finds one.
// Fake fights that already happened put this first on their talk path, so the
// sight check ends there and the trainer stays put; talking still gets a line.
// Tagged requests_effects=1 in the script, so the sight check runs it.
void HoennSeek_EndScriptIfSeeing(struct ScriptContext *ctx)
{
    Script_RequestEffects(SCREFF_V1);
    // Only the sight check breaks on trainerbattle; the talk check (which skips
    // scripts with no effect) must keep going so talking still works.
    if (Script_IsAnalyzingEffects() && ctx->breakOnTrainerBattle)
        StopScript(ctx);
}

// specialvar VAR_RESULT, HoennGetStampCount: how many Hoenn gym stamps the player has.
u16 HoennGetStampCount(void)
{
    return HoennCountStamps();
}

// 2.2.1: specialvar VAR_RESULT, HoennHatchedEggCount: eggs you've hatched (the
// Route 34 DAY-CARE lady's HAPPINY egg waits for your first).
u16 HoennHatchedEggCount(void)
{
    u32 n = GetGameStat(GAME_STAT_HATCHED_EGGS);
    return n > 0xFFFF ? 0xFFFF : n;
}

// specialvar VAR_RESULT, HoennBufferFollower: TRUE if a Pokémon is following
// the player, with its nickname in STR_VAR_1 and its species name in STR_VAR_2.
u16 HoennBufferFollower(void)
{
    struct Pokemon *mon;

    if (GetFollowerObject() == NULL || (mon = GetFirstLiveMon()) == NULL)
        return FALSE;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    StringCopy(gStringVar2, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
    return TRUE;
}

// Steven's stone collection (Mossdeep): every non-key stone except Mega Stones
// (Hoenn & Seek has no Megas), in two menus. VAR_0x8004 picks the menu.
enum { STONES_EVOLUTION, STONES_OTHER };

static const u16 sEvolutionStones[] = {
    ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_THUNDER_STONE, ITEM_LEAF_STONE,
    ITEM_ICE_STONE, ITEM_MOON_STONE, ITEM_SUN_STONE, ITEM_SHINY_STONE,
    ITEM_DUSK_STONE, ITEM_DAWN_STONE, ITEM_OVAL_STONE,
};

static const u16 sOtherStones[] = {
    ITEM_EVERSTONE, ITEM_HARD_STONE, ITEM_FLOAT_STONE, ITEM_ODD_KEYSTONE,
};

// Returns the index-th stone of a menu, or ITEM_NONE past its end.
static u32 GetStone(u32 menu, u32 index)
{
    if (menu == STONES_EVOLUTION)
        return index < ARRAY_COUNT(sEvolutionStones) ? sEvolutionStones[index] : ITEM_NONE;
    return index < ARRAY_COUNT(sOtherStones) ? sOtherStones[index] : ITEM_NONE;
}

// special HoennPushStoneList: fills the dynmultistack list for menu VAR_0x8004.
// Entry ids are list indexes; HoennStoneFromIndex turns one back into an item.
void HoennPushStoneList(void)
{
    u32 i, item;
    struct ListMenuItem entry;

    for (i = 0; (item = GetStone(gSpecialVar_0x8004, i)) != ITEM_NONE; i++)
    {
        u8 *name = Alloc(ITEM_NAME_LENGTH + 1);
        CopyItemName(item, name);
        entry.name = name;
        entry.id = i;
        MultichoiceDynamic_PushElement(entry);
    }
}

// specialvar VAR_RESULT, HoennStoneFromIndex: the item for list index VAR_0x8005
// of menu VAR_0x8004 (ITEM_NONE if out of range).
u16 HoennStoneFromIndex(void)
{
    return GetStone(gSpecialVar_0x8004, gSpecialVar_0x8005);
}

// ---------------------------------------------------------------------------
// The Mossdeep mind reader (part 14a): perfects IVs and changes abilities.
// VAR_0x8004 is the party slot (from ChoosePartyMon) in all of these.

static const u8 sIVStatNames[NUM_STATS][8] = {
    _("HP"), _("ATTACK"), _("DEFENSE"), _("SPEED"), _("SP. ATK"), _("SP. DEF"),
};

// special HoennPushIVList: one entry per stat, "ATTACK  12", id = stat index
// (HP, Atk, Def, Speed, Sp. Atk, Sp. Def: the MON_DATA_*_IV order).
void HoennPushIVList(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    struct ListMenuItem entry;
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 *name = Alloc(20);
        u8 *end = StringCopy(name, sIVStatNames[i]);
        *end++ = CHAR_SPACE;
        *end++ = CHAR_SPACE;
        ConvertIntToDecimalStringN(end, GetMonData(mon, MON_DATA_HP_IV + i), STR_CONV_MODE_LEFT_ALIGN, 2);
        entry.name = name;
        entry.id = i;
        MultichoiceDynamic_PushElement(entry);
    }
}

// specialvar VAR_RESULT, HoennCheckIV: TRUE if stat VAR_0x8005's IV is
// already 31. Puts the stat name in STR_VAR_2.
u16 HoennCheckIV(void)
{
    u32 stat = gSpecialVar_0x8005;

    if (stat >= NUM_STATS)
        return TRUE;
    StringCopy(gStringVar2, sIVStatNames[stat]);
    return GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_HP_IV + stat) >= MAX_PER_STAT_IVS;
}

// specialvar VAR_RESULT, HoennMaxIV: raises stat VAR_0x8005's IV to 31.
// FALSE if it was already 31. Puts the stat name in STR_VAR_2.
u16 HoennMaxIV(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u32 stat = gSpecialVar_0x8005, iv = MAX_PER_STAT_IVS;

    if (stat >= NUM_STATS)
        return FALSE;
    StringCopy(gStringVar2, sIVStatNames[stat]);
    if (GetMonData(mon, MON_DATA_HP_IV + stat) >= MAX_PER_STAT_IVS)
        return FALSE;
    SetMonData(mon, MON_DATA_HP_IV + stat, &iv);
    CalculateMonStats(mon);
    return TRUE;
}

// special HoennPushAbilityList: the species' other abilities (not the current
// one, no blanks or duplicates), id = ability slot (2 = hidden).
void HoennPushAbilityList(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    enum Ability current = GetMonAbility(mon);
    struct ListMenuItem entry;
    u32 slot, other;

    for (slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
    {
        enum Ability ability = GetSpeciesAbility(species, slot);
        bool32 seen = FALSE;
        u8 *name;

        if (ability == ABILITY_NONE || ability == current)
            continue;
        for (other = 0; other < slot; other++)
            seen |= (GetSpeciesAbility(species, other) == ability);
        if (seen)
            continue;
        // The menu frees every name when it closes, so push a copy.
        name = Alloc(ABILITY_NAME_LENGTH + 1);
        StringCopy(name, gAbilitiesInfo[ability].name);
        entry.name = name;
        entry.id = slot;
        MultichoiceDynamic_PushElement(entry);
    }
}

// specialvar VAR_RESULT, HoennCountOtherAbilities: how many entries
// HoennPushAbilityList would push (0 = nothing to change to).
u16 HoennCountOtherAbilities(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    enum Ability current = GetMonAbility(mon);
    u32 slot, other, count = 0;

    for (slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
    {
        enum Ability ability = GetSpeciesAbility(species, slot);
        bool32 seen = FALSE;

        if (ability == ABILITY_NONE || ability == current)
            continue;
        for (other = 0; other < slot; other++)
            seen |= (GetSpeciesAbility(species, other) == ability);
        if (!seen)
            count++;
    }
    return count;
}

// special HoennBufferAbilitySlot: name of ability slot VAR_0x8005 in STR_VAR_2.
void HoennBufferAbilitySlot(void)
{
    u32 species = GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_SPECIES);
    StringCopy(gStringVar2, gAbilitiesInfo[GetSpeciesAbility(species, gSpecialVar_0x8005)].name);
}

// special HoennSetAbilitySlot: gives the Pokémon ability slot VAR_0x8005.
void HoennSetAbilitySlot(void)
{
    u32 slot = gSpecialVar_0x8005;
    SetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_ABILITY_NUM, &slot);
}

// ---- Party checks (2.0 part 2) ------------------------------------------
// "Any slot" is HnS's own script command: `checkspecies SPECIES_X` sets
// VAR_RESULT to TRUE if a party Pokémon (not an egg) is that species. These two
// cover what it doesn't: the lead, and which slot it is. Species are exact IDs,
// so a regional form or Unown letter is its own species.

// The lead: the first Pokémon that isn't an egg and can still fight. It's the
// one that goes out first and walks behind the player.
static struct Pokemon *GetLeadMon(void)
{
    u32 i;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(mon, MON_DATA_HP) > 0)
            return mon;
    }
    return NULL;
}

// setvar VAR_0x8004, SPECIES_CHINCHOU
// specialvar VAR_RESULT, HoennLeadIsSpecies   @ TRUE / FALSE
u16 HoennLeadIsSpecies(void)
{
    struct Pokemon *lead = GetLeadMon();
    return lead != NULL && GetMonData(lead, MON_DATA_SPECIES) == gSpecialVar_0x8004;
}

// setvar VAR_0x8004, SPECIES_RALTS
// specialvar VAR_RESULT, HoennFindPartySpecies   @ slot 0-5, or PARTY_SIZE (6) if none
// The first matching slot, eggs skipped. Use it when the event changes that
// Pokémon (VAR_RESULT can go straight into VAR_0x8004 for other specials).
u16 HoennFindPartySpecies(void)
{
    u32 i;
    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == gSpecialVar_0x8004
         && gSpecialVar_0x8004 != SPECIES_NONE)
            return i;
    return PARTY_SIZE;
}

// 1.1 fix (found in the 2.1-27 review, Nov 28): Petalburg Gym's room doors have
// MB_PETALBURG_GYM_DOOR, which this engine's MetatileBehavior_IsWarpDoor doesn't
// count, so walking up into an open room door did nothing and Norman's room
// couldn't be reached (since 1.0). The door counts as a warp door, but only in
// that gym: HnS's own tilesets use the same behavior elsewhere (Pokemon Center,
// Goldenrod's tunnel, Viridian Gym), and those stay as they are.
bool32 HoennIsPetalburgGymDoor(u8 metatileBehavior)
{
    return metatileBehavior == MB_PETALBURG_GYM_DOOR
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_PETALBURG_CITY_GYM)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_PETALBURG_CITY_GYM);
}

#endif // IS_HNS

// specialvar VAR_RESULT, HoennGiveShinyEgg (part 16b): gives a shiny egg of species
// VAR_0x8004 (Steven's Beldum at Silph Co.). Returns MON_GIVEN_TO_PARTY,
// MON_GIVEN_TO_PC or MON_CANT_GIVE, like givemon. Hatching keeps the shininess.
u16 HoennGiveShinyEgg(void)
{
    struct Pokemon mon;
    bool8 isEgg = TRUE, isShiny = TRUE;

    CreateEgg(&mon, gSpecialVar_0x8004, FALSE);
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);
    SetMonData(&mon, MON_DATA_IS_SHINY, &isShiny);
    return GiveCapturedMonToPlayer(&mon);
}

// special HoennMaxFriendshipOfGift (2.0 part 16): call right after givemon, with
// its result still in VAR_RESULT. The Pokémon it just gave gets max friendship
// (Charmander, who waited in the rain for someone). givemon fills the first
// empty party slot (so it's the last one) or stores it in the PC, which
// records where in gSpecialVar_MonBoxId/MonBoxPos.
void HoennMaxFriendshipOfGift(void)
{
    u8 friendship = MAX_FRIENDSHIP;

    if (gSpecialVar_Result == MON_GIVEN_TO_PARTY && gPlayerPartyCount > 0)
        SetMonData(&gPlayerParty[gPlayerPartyCount - 1], MON_DATA_FRIENDSHIP, &friendship);
    else if (gSpecialVar_Result == MON_GIVEN_TO_PC)
        SetBoxMonData(GetBoxedMonPtr(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos), MON_DATA_FRIENDSHIP, &friendship);
}

// 2.1.1: Emerald's own Pokémon sprites (not follower graphics) that sit on maps with no
// script; they talk like the rest.
static const u16 sEmeraldMonGfx[][2] = {
    {OBJ_EVENT_GFX_ZIGZAGOON_1, SPECIES_ZIGZAGOON}, {OBJ_EVENT_GFX_ZIGZAGOON_2, SPECIES_ZIGZAGOON},
    {OBJ_EVENT_GFX_SKITTY, SPECIES_SKITTY}, {OBJ_EVENT_GFX_WINGULL, SPECIES_WINGULL},
    {OBJ_EVENT_GFX_AZURILL, SPECIES_AZURILL}, {OBJ_EVENT_GFX_AZUMARILL, SPECIES_AZUMARILL},
    {OBJ_EVENT_GFX_KECLEON, SPECIES_KECLEON}, {OBJ_EVENT_GFX_PIKACHU, SPECIES_PIKACHU},
    {OBJ_EVENT_GFX_POOCHYENA, SPECIES_POOCHYENA}, {OBJ_EVENT_GFX_KIRLIA, SPECIES_KIRLIA},
    {OBJ_EVENT_GFX_DUSCLOPS, SPECIES_DUSCLOPS},
};

// The species an object shows, or SPECIES_NONE if it isn't a Pokémon.
static u16 ObjectSpecies(const struct ObjectEvent *obj)
{
    u32 i;

    if (obj->graphicsId & OBJ_EVENT_MON)
        return OW_SPECIES(obj);
    for (i = 0; i < ARRAY_COUNT(sEmeraldMonGfx); i++)
        if (obj->graphicsId == sEmeraldMonGfx[i][0])
            return sEmeraldMonGfx[i][1];
    return SPECIES_NONE;
}

static u8 LastTalkedObject(void)
{
    return GetObjectEventIdByLocalIdAndMap(gSpecialVar_LastTalked, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
}

// Part 20a: overworld Pokémon (HoennSeek_EventScript_OWMon) play their species' cry.
void HoennOWMonCry(void)
{
    u8 id = LastTalkedObject();
    if (id < OBJECT_EVENTS_COUNT && ObjectSpecies(&gObjectEvents[id]) != SPECIES_NONE)
        PlayCry_Normal(ObjectSpecies(&gObjectEvents[id]), 0);
}

// 2.1.1 (Bryan): every Pokémon in the overworld says something when you talk to it,
// the way Heart & Soul's own do ("CORSOLA: Corsola! La!", "CHINCHOU: Chou!"): its
// name, or the last syllable of it, said once, twice or drawn out.
//
// 2.2-35 (Bryan, Nov 30): voice lines. Each talk shows the next line instead of the
// same one. Species with written lines (data/hoenn/mon_voice_lines.txt →
// src/data/hoenn_mon_lines.h, tools/hoenn/gen_hoenn_mon_lines.py) say those: five
// that take turns, and a line for the weather they're standing in every other talk.
// The rest keep the built lines above, with more styles (a question, a happy one, a
// sleepy one at night, one for the weather). Nothing is saved: one turn counter in
// EWRAM moves every talk, so talking to the same Pokémon again gives its next line.
#define HOENN_MON_WEATHER_RAIN  (1 << 0)
#define HOENN_MON_WEATHER_STORM (1 << 1)
#define HOENN_MON_WEATHER_FOG   (1 << 2)
#define HOENN_MON_WEATHER_SNOW  (1 << 3)
#define HOENN_MON_WEATHER_SAND  (1 << 4)
#define HOENN_MON_WEATHER_SUN   (1 << 5)
#define HOENN_MON_WEATHER_ASH   (1 << 6)
#define HOENN_MON_LINES 5 // written lines per species, before its weather lines

struct HoennMonLines
{
    u16 species;
    u8 weathers;     // HOENN_MON_WEATHER_* it has a line for
    const u8 *text;  // the 5 lines, then one per weather bit in bit order, EOS between
};
#include "data/hoenn_mon_lines.h"

// "NAME: " + a written sound (pre-wrapped, at most 150 bytes) fits with room to spare.
static EWRAM_DATA u8 sMonTalkText[176] = {0};
// 2.2-40: what the Pokémon is doing, in a box of its own after the sound (HGSS's
// follower narration, "PIKACHU is happy."), or NULL for a sound-only talk.
static EWRAM_DATA u8 sMonTalkNarration[176] = {0};
static EWRAM_DATA const u8 *sMonTalkSecond = NULL;
static EWRAM_DATA u8 sMonTalkTurn = 0;

static bool32 IsUpperLetter(u8 c) { return c >= CHAR_A && c <= CHAR_Z; }
static bool32 IsLowerLetter(u8 c) { return c >= CHAR_a && c <= CHAR_z; }
static u8 ToUpper(u8 c) { return IsLowerLetter(c) ? c - (CHAR_a - CHAR_A) : c; }
static u8 ToLower(u8 c) { return IsUpperLetter(c) ? c + (CHAR_a - CHAR_A) : c; }
static u8 LetterIndex(u8 c) { return ToUpper(c) - CHAR_A; } // 0 = A, for IsUpper/IsLower letters

static bool32 IsVowelAt(const u8 *w, u32 i, u32 start)
{
    u8 l = LetterIndex(w[i]);
    if (l == 0 || l == 4 || l == 8 || l == 14 || l == 20) // A E I O U
        return TRUE;
    return l == 24 && i > start; // Y, except at the start of a word
}

// Consonant pairs and triples that can start a syllable (CH-OU, SPR-OUT).
static bool32 IsOnset(const u8 *w, u32 i, u32 n)
{
    static const char *const sOnsets[] = {
        "CH", "SH", "TH", "PH", "WH", "ST", "SP", "SN", "SL", "SM", "SW", "SK", "SC", "TW", "BR", "CR",
        "DR", "FR", "GR", "PR", "TR", "KR", "BL", "CL", "FL", "GL", "PL", "SPR", "STR", "SCR", "THR", "CHR",
    };
    u32 k, j;

    for (k = 0; k < ARRAY_COUNT(sOnsets); k++)
    {
        for (j = 0; j < n && sOnsets[k][j] != '\0'; j++)
            if (LetterIndex(w[i + j]) != sOnsets[k][j] - 'A')
                break;
        if (j == n && sOnsets[k][n] == '\0')
            return TRUE;
    }
    return FALSE;
}

static u8 *CopyPart(u8 *p, const u8 *w, u32 from, u32 to, bool32 capital, u32 stretch)
{
    u32 i, k;
    bool32 stretched = FALSE;

    for (i = from; i < to; i++)
    {
        u8 c = (i == from && capital) ? ToUpper(w[i]) : ToLower(w[i]);
        *p++ = c;
        if (stretch && !stretched && (IsUpperLetter(w[i]) || IsLowerLetter(w[i])) && IsVowelAt(w, i, from))
        {
            for (k = 0; k < stretch; k++)
                *p++ = ToLower(c);
            stretched = TRUE;
        }
    }
    return p;
}

// The weather out right now, as a HOENN_MON_WEATHER_* bit (0 for clear skies or indoors).
static u32 MonTalkWeather(void)
{
    switch (GetCurrentWeather())
    {
    case WEATHER_RAIN:
    case WEATHER_DOWNPOUR:
        return HOENN_MON_WEATHER_RAIN;
    case WEATHER_RAIN_THUNDERSTORM:
        return HOENN_MON_WEATHER_STORM;
    case WEATHER_FOG_HORIZONTAL:
    case WEATHER_FOG_DIAGONAL:
        return HOENN_MON_WEATHER_FOG;
    case WEATHER_SNOW:
        return HOENN_MON_WEATHER_SNOW;
    case WEATHER_SANDSTORM:
        return HOENN_MON_WEATHER_SAND;
    case WEATHER_DROUGHT:
        return HOENN_MON_WEATHER_SUN;
    case WEATHER_VOLCANIC_ASH:
        return HOENN_MON_WEATHER_ASH;
    }
    return 0;
}

// What a built line's narration says about the weather, after the species name, by
// HOENN_MON_WEATHER_* bit index ("PIDGEY shakes off the rain.").
static const u8 *const sMonWeatherPhrases[] = {
    COMPOUND_STRING("shakes off the rain."),
    COMPOUND_STRING("flinches at the thunder."),
    COMPOUND_STRING("calls out into the fog."),
    COMPOUND_STRING("shivers in the snow."),
    COMPOUND_STRING("squints in the sand."),
    COMPOUND_STRING("basks in the sun."),
    COMPOUND_STRING("sneezes out some ash."),
};

enum {
    MON_TALK_NAME,       // "Pidgey!"
    MON_TALK_TWICE,      // "Pidgey, pidgey!"
    MON_TALK_STRETCH,    // "Piiidgey!"
    MON_TALK_QUESTION,   // "Pidgey? Gey?" (2.2-35)
    MON_TALK_HAPPY,      // "Pidgey! ♪" (2.2-35)
    MON_TALK_SYL_TWICE,  // "Gey! Gey!" (names with a last syllable of their own)
    MON_TALK_TRAIL,      // "Pidgey… gey!"
    MON_TALK_SLEEPY,     // "Zzz… pidgey… zzz…" (2.2-35, at night)
    MON_TALK_WEATHER,    // "Pidgey!", then "PIDGEY shakes off the rain." (2.2-35, two boxes since 2.2-40)
};

static void BuildMonTalkText(u16 species, u32 style, u32 weatherBit)
{
    const u8 *name = GetSpeciesName(species);
    u8 w[POKEMON_NAME_LENGTH + 1];
    u32 len, runStart, runEnd, syl, v, c;
    u8 *p = sMonTalkText;

    // The name in title case: each word's first letter stays a capital.
    for (len = 0; name[len] != EOS && len < POKEMON_NAME_LENGTH; len++)
    {
        bool32 wordStart = (len == 0 || !(IsUpperLetter(name[len - 1]) || IsLowerLetter(name[len - 1])));
        w[len] = wordStart ? name[len] : ToLower(name[len]);
    }
    w[len] = EOS;

    // The last run of letters, and its last syllable.
    runEnd = len;
    while (runEnd > 0 && !(IsUpperLetter(w[runEnd - 1]) || IsLowerLetter(w[runEnd - 1])))
        runEnd--;
    runStart = runEnd;
    while (runStart > 0 && (IsUpperLetter(w[runStart - 1]) || IsLowerLetter(w[runStart - 1])))
        runStart--;
    syl = runStart;
    if (runEnd - runStart >= 4)
    {
        v = runEnd;
        while (v > runStart && !IsVowelAt(w, v - 1, runStart))
            v--;                          // just after the last vowel
        while (v > runStart && IsVowelAt(w, v - 1, runStart))
            v--;                          // the start of the last vowel group
        c = v;
        while (c > runStart && !IsVowelAt(w, c - 1, runStart))
            c--;                          // the consonants before it run from c to v
        if (v - c >= 3 && IsOnset(w, v - 3, 3))
            syl = v - 3;
        else if (v - c >= 2 && IsOnset(w, v - 2, 2))
            syl = v - 2;
        else if (v - c >= 1)
            syl = v - 1;
        else
            syl = v;
        if (syl <= runStart || runEnd - syl < 2)
            syl = runStart;
    }

    // 2.2-42 (Aidan): no "NAME: " label; the sound stands alone.
    // A name too short to have a last syllable of its own ("Onix") skips those two.
    if (syl == runStart && (style == MON_TALK_SYL_TWICE || style == MON_TALK_TRAIL))
        style = MON_TALK_TWICE;
    switch (style)
    {
    case MON_TALK_NAME: // "Pidgey!"
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    case MON_TALK_TWICE: // "Pidgey, pidgey!"
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_COMMA;
        *p++ = CHAR_SPACE;
        p = CopyPart(p, w, 0, len, FALSE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    case MON_TALK_STRETCH: // "Piiidgey!" or "Geeey!"
        p = CopyPart(p, w, syl, runEnd, TRUE, 2);
        *p++ = CHAR_EXCL_MARK;
        break;
    case MON_TALK_QUESTION: // "Pidgey? Gey?" (or "Onix? Onix?")
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_QUESTION_MARK;
        *p++ = CHAR_SPACE;
        p = CopyPart(p, w, syl, runEnd, TRUE, 0);
        *p++ = CHAR_QUESTION_MARK;
        break;
    case MON_TALK_HAPPY: // "Pidgey! ♪"
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        *p++ = CHAR_SPACE;
        *p++ = CHAR_EXTRA_SYMBOL;
        *p++ = 0xE9; // EMOJI_NOTE (charmap.txt: F9 E9)
        break;
    case MON_TALK_SLEEPY: // "Zzz… pidgey… zzz…"
        p = StringCopy(p, COMPOUND_STRING("Zzz… "));
        p = CopyPart(p, w, 0, len, FALSE, 0);
        p = StringCopy(p, COMPOUND_STRING("… zzz…"));
        break;
    case MON_TALK_WEATHER: // "Pidgey!", then "PIDGEY shakes off the rain." on its own
    {
        u8 *n = StringCopy(sMonTalkNarration, name);
        u8 *space = n;

        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        *n++ = CHAR_SPACE;
        StringCopy(n, sMonWeatherPhrases[__builtin_ctz(weatherBit)]);
        if (GetStringWidth(FONT_NORMAL, sMonTalkNarration, 0) > 208)
            *space = CHAR_NEWLINE;
        sMonTalkSecond = sMonTalkNarration;
        break;
    }
    case MON_TALK_SYL_TWICE: // "Gey! Gey!"
        p = CopyPart(p, w, syl, runEnd, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        *p++ = CHAR_SPACE;
        p = CopyPart(p, w, syl, runEnd, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    default: // MON_TALK_TRAIL, "Pidgey… gey!"
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_ELLIPSIS;
        *p++ = CHAR_SPACE;
        p = CopyPart(p, w, syl, runEnd, FALSE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    }
    *p = EOS;
}

// 2.2-35: the species' written lines, or NULL. Under 400 entries, looked up once a talk.
static const struct HoennMonLines *FindMonLines(u16 species)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sHoennMonLines); i++)
        if (sHoennMonLines[i].species == species)
            return &sHoennMonLines[i];
    return NULL;
}

// 2.2-35: the written line for this talk (no "NAME: " label since 2.2-42). Odd turns
// show the weather's line when the species has one for the weather that's out (a storm
// falls back to its rain line); every other talk steps through its five lines. Each line is two strings
// (2.2-40): the sound goes in the first box, the narration (if not empty) to its own box.
static void WrittenMonTalkText(u16 species, const struct HoennMonLines *lines, u32 seed, u32 turn)
{
    u32 weather = MonTalkWeather(), n, i;
    const u8 *text = lines->text;

    if (weather == HOENN_MON_WEATHER_STORM && !(lines->weathers & weather))
        weather = HOENN_MON_WEATHER_RAIN;
    if (!(lines->weathers & weather))
        weather = 0;
    if (weather != 0 && (turn & 1))
        n = HOENN_MON_LINES + __builtin_popcount(lines->weathers & (weather - 1));
    else
        n = (seed + (weather != 0 ? turn / 2 : turn)) % HOENN_MON_LINES;
    for (i = 0; i < n * 2; i++)
    {
        while (*text != EOS)
            text++;
        text++;
    }
    StringCopy(sMonTalkText, text);
    text += StringLength(text) + 1; // the narration
    if (*text != EOS)
    {
        StringCopy(sMonTalkNarration, text);
        sMonTalkSecond = sMonTalkNarration;
    }
}

// 2.2-35: a built line for a species with nothing written. At night, or in rain,
// storm, fog, snow, sand, harsh sun or ash, every other talk is the sleepy or weather
// line; the other talks step through the name styles.
static void BuiltMonTalkText(u16 species, u32 seed, u32 turn)
{
    u32 weather = MonTalkWeather();
    bool32 night = (GetTimeOfDay() == TIME_NIGHT);

    if ((weather != 0 || night) && (turn & 1))
        BuildMonTalkText(species, weather != 0 ? MON_TALK_WEATHER : MON_TALK_SLEEPY, weather);
    else
        BuildMonTalkText(species, (seed + turn) % (MON_TALK_TRAIL + 1), 0);
}

// callnative HoennSeek_MonTalkText: the talked-to Pokémon's line goes in the script's
// data[0] (what msgbox's loadword 0 does), then `callstd MSGBOX_DEFAULT` prints it.
// The text has no placeholders, and it isn't gStringVar4, which the message box
// expands into. The seed (species, local ID and map) picks where an object starts in
// its rotation, so two Pokémon side by side don't say the same thing.
// The line for one talk to a Pokémon object (the talked-to one: the seed uses
// gSpecialVar_LastTalked), written if the species has lines, built otherwise.
static const u8 *MonTalkLine(u16 species, u32 turn)
{
    u32 seed = species * 7 + gSpecialVar_LastTalked * 13 + gSaveBlock1Ptr->location.mapNum * 3;
    const struct HoennMonLines *lines = FindMonLines(species);

    sMonTalkSecond = NULL;
    if (lines != NULL)
        WrittenMonTalkText(species, lines, seed, turn);
    else
        BuiltMonTalkText(species, seed, turn);
    return sMonTalkText;
}

void HoennSeek_MonTalkText(struct ScriptContext *ctx)
{
    u8 id = LastTalkedObject();
    u16 species = (id < OBJECT_EVENTS_COUNT) ? ObjectSpecies(&gObjectEvents[id]) : SPECIES_NONE;

    if (species == SPECIES_NONE)
        species = SPECIES_PIKACHU; // never reached: only Pokémon objects run this
    ctx->data[0] = (uintptr_t)MonTalkLine(species, ++sMonTalkTurn);
}

// 2.2-40: callnative HoennSeek_MonTalkNarration after the sound's box: VAR_RESULT TRUE
// and the narration in data[0] for a second `callstd MSGBOX_DEFAULT`, or FALSE for a
// sound-only talk (HoennSeek_EventScript_MonTalkNarration, hoenn_ow_mons.inc).
void HoennSeek_MonTalkNarration(struct ScriptContext *ctx)
{
    gSpecialVar_Result = (sMonTalkSecond != NULL);
    if (sMonTalkSecond != NULL)
        ctx->data[0] = (uintptr_t)sMonTalkSecond;
}

// 2.2-35b: PANGEA's streamed Pokémon (HoennSeek_PangeaTalk, src/hoenn_pangea_behaviour_b.c)
// say a voice line too. Since 2.2-40 every talk is two boxes: the species' sound
// ("NAME: …", returned in *text) and then what it's doing, which takes turns between
// its vignette's line (even turns) and the voice line's own narration (odd turns, so
// in weather the odd turn is the weather line). A sound-only voice line, or one whose
// narration would come up on an even turn, gives the vignette's line; `vignetteLine`
// NULL (the test maps) always gives the voice line's. The same counter moves as
// outside, so talking to a PANGEA Pokémon and then one outside steps on.
void HoennPangeaMonVoiceLine(u16 species, const u8 *vignetteLine, const u8 **text)
{
    u32 turn = ++sMonTalkTurn;

    *text = MonTalkLine(species, turn);
    if (vignetteLine != NULL && (sMonTalkSecond == NULL || !(turn & 1)))
        sMonTalkSecond = vignetteLine;
}

// 2.2-40: a talk whose only box isn't a voice line (a dozing PANGEA Pokémon, whose
// vignette line is all it shows) has no second box.
void HoennClearMonTalkNarration(void)
{
    sMonTalkSecond = NULL;
}

// 2.1.1: a Pokémon object with no script (Heart & Soul's own overworld Pokémon, 1,300
// of them) says its line too. Hooked at the end of GetInteractedObjectEventScript.
const u8 *HoennMonTalkScript(u8 objectEventId, const u8 *script)
{
    if (script == NULL && objectEventId < OBJECT_EVENTS_COUNT
     && ObjectSpecies(&gObjectEvents[objectEventId]) != SPECIES_NONE)
        return HoennSeek_EventScript_OWMon;
    return script;
}
