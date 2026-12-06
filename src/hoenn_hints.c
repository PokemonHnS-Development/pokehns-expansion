// Hoenn & Seek 2.0 (part 7): NPC hint lines, rumors, field notes and forecasts.
//
// Data: data/hoenn/npc_hints.json → tools/hoenn/gen_hoenn_hints.py →
// src/data/hoenn_hints.h (tables, included below) and data/scripts/hoenn_hints.inc
// (one wrapper script per hint NPC, the field-notes researcher, every text).
//
// Hint NPCs alternate: talking to any of them flips one global toggle
// (VAR_HOENN_HINT_TOGGLE), so one talk runs the NPC's own script and the next
// shows their extra line. There are no per-NPC flags. An NPC's extra line comes
// from those of their lines whose conditions hold, in turn: the toggle var's
// upper bits count the extra lines shown (part 38), and that count picks which
// holding line is next. Until part 38 it was always the first holding line, so
// an NPC's lines after an unconditional one (a tip, most rumors) never showed.
// The count is shared by every hint NPC, so any holding line can come first;
// lines whose conditions expire (stories) still drop out of the turn. Rumor lines say
// "before" until the rumor is found (its own conditions, e.g. the Pokémon was
// caught), then "after". Forecast lines show the first forecast that applies.
//
// The wrapper scripts look like this (generated):
//     callnative HoennSeek_NpcHint
//     .2byte <npc index>
//     goto_if_eq VAR_RESULT, FALSE, <the NPC's own script>
//     callstd MSGBOX_NPC
// HoennSeek_NpcHint leaves the text pointer in the script's data[0], which is
// exactly what msgbox's `loadword 0, text` would do, so callstd shows it.
#include "global.h"
#include "caps.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "hoenn.h"
#include "hoenn_hints.h"
#include "hoenn_time.h"
#include "pokedex.h"
#include "pokemon.h"
#include "rtc.h"
#include "script.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/hoenn_events.h"
#include "constants/species.h"
#include "constants/weather.h"

#if IS_HNS

enum HoennHintKind
{
    HINT_TIP,
    HINT_STORY,
    HINT_RUMOR,
    HINT_FORECAST,
};

struct HoennHintRumor
{
    const struct HoennHintCond *found;
    u8 foundCount;
    const u8 *before;
    const u8 *after;
};

struct HoennHintLine
{
    const struct HoennHintCond *conds;
    u8 condCount;
    const u8 *text;   // NULL for rumor and forecast lines
    u8 kind;
    u8 rumor;         // HINT_RUMOR: index into sHintRumors
};

struct HoennHintNpc
{
    const u8 *lines;  // indices into sHintLines, in priority order
    u8 lineCount;
    bool8 always;     // skip the toggle: the line comes first whenever one holds
    bool8 react;      // 2.3 P8: the reaction pool is one more holding line
};

// 2.3 P8: lines any "react" NPC may say about you, your follower, the weather,
// the time or your progress. {STR_VAR_1} is the follower's nickname.
struct HoennHintReaction
{
    const struct HoennHintCond *conds;
    u8 condCount;
    const u8 *text;
};

struct HoennForecast
{
    u16 map;
    const struct HoennHintCond *conds;
    u8 condCount;
    const u8 *text;   // {STR_VAR_1} = "today" / "tomorrow"
    bool8 hoenn;      // shown in Hoenn (TRUE) or in Johto/Kanto (FALSE)
};

#include "data/hoenn_hints.h"
#include "data/hoenn_journal_hints.h" // 2.1-05: each line's and rumor's journal heard flag

STATIC_ASSERT(ARRAY_COUNT(sHintLineHeard) == ARRAY_COUNT(sHintLines), JournalHintLinesMatch);

// 2.1-05: hearing a line marks its SEEKER'S JOURNAL entry as heard
// (data/hoenn/journal.json).
static void NoteHeard(u16 flag)
{
    if (flag != 0)
        FlagSet(flag);
}

static const u8 sText_Today[] = _("today");
static const u8 sText_Tomorrow[] = _("tomorrow");

static u32 CountHnsBadges(void)
{
    u32 flag, count = 0;

    for (flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE16_GET; flag++)
        if (FlagGet(flag))
            count++;
    return count;
}

static bool32 IsCaught(u16 species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

// 2.1-21: the species following you, or SPECIES_NONE.
static u32 FollowerSpecies(void)
{
    struct Pokemon *mon;

    if (GetFollowerObject() == NULL || (mon = GetFirstLiveMon()) == NULL)
        return SPECIES_NONE;
    return GetMonData(mon, MON_DATA_SPECIES);
}

// 2.3 P8: the follower's party Pokémon, or NULL.
static struct Pokemon *FollowerMon(void)
{
    if (GetFollowerObject() == NULL)
        return NULL;
    return GetFirstLiveMon();
}

static bool32 FollowerHasType(u16 type)
{
    struct Pokemon *mon = FollowerMon();
    u32 species;

    if (mon == NULL)
        return FALSE;
    species = GetMonData(mon, MON_DATA_SPECIES);
    return GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type;
}

static bool32 WeatherIs(u16 group)
{
    switch (GetCurrentWeather())
    {
    case WEATHER_RAIN:
    case WEATHER_RAIN_THUNDERSTORM:
    case WEATHER_DOWNPOUR:
        return group == HINT_WEATHER_RAIN;
    case WEATHER_SNOW:
        return group == HINT_WEATHER_SNOW;
    case WEATHER_FOG_HORIZONTAL:
    case WEATHER_FOG_DIAGONAL:
        return group == HINT_WEATHER_FOG;
    case WEATHER_SANDSTORM:
        return group == HINT_WEATHER_SAND;
    case WEATHER_VOLCANIC_ASH:
        return group == HINT_WEATHER_ASH;
    case WEATHER_DROUGHT:
        return group == HINT_WEATHER_SUN;
    }
    return FALSE;
}

static u32 JournalFound(void)
{
    u32 total;

    return HoennJournalCountFound(&total);
}

static bool32 InParty(u16 species)
{
    u32 i;

    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) && GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) == species)
            return TRUE;
    }
    return FALSE;
}

static bool32 CondHolds(const struct HoennHintCond *cond)
{
    switch (cond->type)
    {
    case HINT_IF_FLAG:         return FlagGet(cond->id);
    case HINT_IF_NOT_FLAG:     return !FlagGet(cond->id);
    case HINT_IF_VAR_MIN:      return VarGet(cond->id) >= cond->value;
    case HINT_IF_VAR_BELOW:    return VarGet(cond->id) < cond->value;
    case HINT_IF_STAMPS_MIN:   return HoennCountStamps() >= cond->value;
    case HINT_IF_STAMPS_BELOW: return HoennCountStamps() < cond->value;
    case HINT_IF_BADGES_MIN:   return CountHnsBadges() >= cond->value;
    case HINT_IF_BADGES_BELOW: return CountHnsBadges() < cond->value;
    case HINT_IF_CAUGHT:       return IsCaught(cond->id);
    case HINT_IF_NOT_CAUGHT:   return !IsCaught(cond->id);
    case HINT_IF_LEVEL_CAP:    return gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap != 0;
    case HINT_IF_FOLLOWER:     return FollowerSpecies() == cond->id;
    case HINT_IF_PARTY:        return InParty(cond->id);
    case HINT_IF_DEFEATED:     return HasTrainerBeenFought(cond->id);
    case HINT_IF_FOLLOWER_TYPE:  return FollowerHasType(cond->id);
    case HINT_IF_FOLLOWER_ANY:   return FollowerMon() != NULL;
    case HINT_IF_FOLLOWER_SHINY: return FollowerMon() != NULL && GetMonData(FollowerMon(), MON_DATA_IS_SHINY);
    case HINT_IF_TIME:           return GetTimeOfDay() == cond->id;
    case HINT_IF_WEATHER:        return WeatherIs(cond->id);
    case HINT_IF_JOURNAL_MIN:    return JournalFound() >= cond->value;
    case HINT_IF_IN_HOENN:       return IsHoennMapSec(gMapHeader.regionMapSectionId) == (cond->value != 0);
    }
    return FALSE;
}

// Also used by the radio segments (src/hoenn_radio.c, 2.1-02).
bool32 HoennHintConditionsHold(const struct HoennHintCond *conds, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
        if (!CondHolds(&conds[i]))
            return FALSE;
    return TRUE;
}

static bool32 IsRumorFound(u32 rumor)
{
    return HoennHintConditionsHold(sHintRumors[rumor].found, sHintRumors[rumor].foundCount);
}

// The first forecast that applies in the player's region: a map whose special
// weather day is today, else one where it's tomorrow. Puts "today"/"tomorrow"
// in STR_VAR_1. NULL if none applies.
static const u8 *FindForecast(void)
{
    u32 days, i;
    bool32 inHoenn = IsHoennMapSec(gMapHeader.regionMapSectionId);

    for (days = 0; days < 2; days++)
    {
        for (i = 0; i < ARRAY_COUNT(sForecasts); i++)
        {
            const struct HoennForecast *f = &sForecasts[i];

            if (f->hoenn != inHoenn || !HoennHintConditionsHold(f->conds, f->condCount))
                continue;
            if (HoennIsSpecialWeatherInDays(f->map >> 8, f->map & 0xFF, days))
            {
                StringCopy(gStringVar1, days == 0 ? sText_Today : sText_Tomorrow);
                return f->text;
            }
        }
    }
    return NULL;
}

// The text of one line, or NULL if its conditions don't hold.
static const u8 *LineText(const struct HoennHintLine *line)
{
    if (!HoennHintConditionsHold(line->conds, line->condCount))
        return NULL;
    switch (line->kind)
    {
    case HINT_RUMOR:
        return IsRumorFound(line->rumor) ? sHintRumors[line->rumor].after : sHintRumors[line->rumor].before;
    case HINT_FORECAST:
        return FindForecast();
    default:
        return line->text;
    }
}

// 2.3 P8: how many reactions hold right now.
static u32 CountReactions(void)
{
    u32 i, n = 0;

    for (i = 0; i < ARRAY_COUNT(sHintReactions); i++)
        if (sHintReactions[i].text != NULL && HoennHintConditionsHold(sHintReactions[i].conds, sHintReactions[i].condCount))
            n++;
    return n;
}

// The n-th holding reaction, with the follower's nickname in STR_VAR_1.
static const u8 *PickReaction(u32 n)
{
    u32 i;
    struct Pokemon *mon = FollowerMon();

    if (mon != NULL)
    {
        GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
        StringGet_Nickname(gStringVar1);
    }
    for (i = 0; i < ARRAY_COUNT(sHintReactions); i++)
    {
        if (sHintReactions[i].text != NULL && HoennHintConditionsHold(sHintReactions[i].conds, sHintReactions[i].condCount) && n-- == 0)
            return sHintReactions[i].text;
    }
    return NULL;
}

// callnative HoennSeek_NpcHint, .2byte npc: VAR_RESULT = TRUE and the text in
// data[0] when this talk shows the NPC's extra line; FALSE to run their own script.
void HoennSeek_NpcHint(struct ScriptContext *ctx)
{
    u32 npcId = ScriptReadHalfword(ctx);
    const struct HoennHintNpc *npc = &sHintNpcs[npcId];
    const u8 *text = NULL;
    u32 i, holding = 0, pick, reactions = 0;
    u16 toggle;

    gSpecialVar_Result = FALSE;
    // Bit 0 of the var is the shared toggle (0 → their own line this time, 1 →
    // the extra line); the bits above count extra lines shown, so each one shown
    // moves on to the next holding line.
    toggle = VarGet(VAR_HOENN_HINT_TOGGLE);
    if (!npc->always)
    {
        VarSet(VAR_HOENN_HINT_TOGGLE, toggle ^ 1);
        if (!(toggle & 1))
            return;
    }
    for (i = 0; i < npc->lineCount; i++)
        if (LineText(&sHintLines[npc->lines[i]]) != NULL)
            holding++;
    if (npc->react && (reactions = CountReactions()) != 0)
        holding++; // 2.3 P8: the reaction pool takes a turn like any line
    if (holding == 0)
        return;
    pick = (toggle >> 1) % holding;
    if (reactions != 0 && pick == holding - 1)
        text = PickReaction(((toggle >> 1) / holding) % reactions);
    for (i = 0; i < npc->lineCount && text == NULL; i++)
    {
        const u8 *lineText = LineText(&sHintLines[npc->lines[i]]);

        if (lineText != NULL && pick-- == 0)
        {
            text = lineText;
            NoteHeard(sHintLineHeard[npc->lines[i]]); // 2.1-05: the journal's heard flag
        }
    }
    // Count this one (bit 0 stays as the toggle left it; wraps harmlessly).
    VarSet(VAR_HOENN_HINT_TOGGLE, (VarGet(VAR_HOENN_HINT_TOGGLE) & 1) | (((toggle >> 1) + 1) << 1));
    ctx->data[0] = (uintptr_t)text;
    gSpecialVar_Result = TRUE;
}

// The field notes (Birch's aide) read the SEEKER'S JOURNAL's table since
// 2.1-06 (src/hoenn_journal.c): every event in it, not only the rumors here.
// callnative HoennSeek_FieldNotesCount: STR_VAR_1 = events found, STR_VAR_2 =
// events in the notes, VAR_RESULT = how many are left.
void HoennSeek_FieldNotesCount(struct ScriptContext *ctx)
{
    u32 total, found = HoennJournalCountFound(&total);

    ConvertIntToDecimalStringN(gStringVar1, found, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, total, STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = total - found;
}

// callnative HoennSeek_FieldNotesHint: data[0] = the rumor of the next event
// he reads out (it goes in your journal as heard).
void HoennSeek_FieldNotesHint(struct ScriptContext *ctx)
{
    const u8 *text = HoennJournalFieldNote();

    ctx->data[0] = (uintptr_t)(text != NULL ? text : sHintRumors[0].after); // not NULL: the script checks the count first
}

// callnative HoennSeek_Forecast: VAR_RESULT = TRUE and the forecast in data[0]
// (STR_VAR_1 = today/tomorrow) when one applies in the player's region.
void HoennSeek_Forecast(struct ScriptContext *ctx)
{
    const u8 *text = FindForecast();

    gSpecialVar_Result = (text != NULL);
    if (text != NULL)
        ctx->data[0] = (uintptr_t)text;
}

#endif // IS_HNS
