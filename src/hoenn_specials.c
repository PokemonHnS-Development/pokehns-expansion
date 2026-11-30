// Hoenn & Seek (part 13): script specials for Hoenn dialogue and gifts.
#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "constants/characters.h"
#include "hoenn.h"
#include "item.h"
#include "list_menu.h"
#include "malloc.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "script_menu.h"
#include "sound.h"
#include "string_util.h"
#include "text.h"
#include "constants/abilities.h"
#include "constants/metatile_behaviors.h"
#include "constants/event_objects.h"
#include "constants/items.h"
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
// name, or the last syllable of it, said once, twice or drawn out. Which one is fixed
// for each object (species, local ID and map), so the same Pokémon always says the same.
static EWRAM_DATA u8 sMonTalkText[64] = {0};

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

static void BuildMonTalkText(u16 species, u32 seed)
{
    const u8 *name = GetSpeciesName(species);
    u8 w[POKEMON_NAME_LENGTH + 1];
    u32 len, runStart, runEnd, syl, v, c;
    u8 *p = sMonTalkText, *gap;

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

    p = StringCopy(p, name);
    *p++ = CHAR_COLON;
    gap = p;
    *p++ = CHAR_SPACE;
    switch (syl == runStart ? seed % 3 : seed % 5)
    {
    case 0: // "Pidgey!"
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    case 1: // "Pidgey, pidgey!"
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_COMMA;
        *p++ = CHAR_SPACE;
        p = CopyPart(p, w, 0, len, FALSE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    case 2: // "Piiidgey!" or "Geeey!"
        p = CopyPart(p, w, syl, runEnd, TRUE, 2);
        *p++ = CHAR_EXCL_MARK;
        break;
    case 3: // "Gey! Gey!"
        p = CopyPart(p, w, syl, runEnd, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        *p++ = CHAR_SPACE;
        p = CopyPart(p, w, syl, runEnd, TRUE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    default: // "Pidgey… gey!"
        p = CopyPart(p, w, 0, len, TRUE, 0);
        *p++ = CHAR_ELLIPSIS;
        *p++ = CHAR_SPACE;
        p = CopyPart(p, w, syl, runEnd, FALSE, 0);
        *p++ = CHAR_EXCL_MARK;
        break;
    }
    *p = EOS;
    // Long names said twice don't fit one line of the box: the line goes under the name.
    if (GetStringWidth(FONT_NORMAL, sMonTalkText, 0) > 208)
        *gap = CHAR_NEWLINE;
}

// callnative HoennSeek_MonTalkText: the talked-to Pokémon's line goes in the script's
// data[0] (what msgbox's loadword 0 does), then `callstd MSGBOX_DEFAULT` prints it.
// The text has no placeholders, and it isn't gStringVar4, which the message box
// expands into.
void HoennSeek_MonTalkText(struct ScriptContext *ctx)
{
    u8 id = LastTalkedObject();
    u16 species = (id < OBJECT_EVENTS_COUNT) ? ObjectSpecies(&gObjectEvents[id]) : SPECIES_NONE;

    if (species == SPECIES_NONE)
        species = SPECIES_PIKACHU; // never reached: only Pokémon objects run this
    BuildMonTalkText(species, species * 7 + gSpecialVar_LastTalked * 13 + gSaveBlock1Ptr->location.mapNum * 3);
    ctx->data[0] = (uintptr_t)sMonTalkText;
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
