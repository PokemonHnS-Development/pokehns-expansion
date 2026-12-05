// Hoenn & Seek 2.1-30, redone in 2.1-36c (Bryan): RYAN at the BATTLE FRONTIER
// (2.1 plan section 14; an affectionate homage, written as an original character).
//
// Who he is
//   RYAN only speaks Mandarin, in pinyin with tone marks (the font has no
//   Chinese characters; the 14 toned vowels it lacked are drawn by
//   tools/hoenn/gen_hoenn_pinyin_glyphs.py). Every talk opens the same way,
//   "Wǒ kěyǐ shuō yí jù ma?" (我可以说一句吗？ "Can I say something?"), and he
//   says a lot more than one thing, then "Zhè jiù shì Dào." (这就是道。
//   "Such is the Dao."; Bryan, Nov 30). Nobody translates him. The hanzi and English of every
//   line are in hoenn-docs/2.1-ryan.md.
//
// Where he is
//   A different facility's lobby each weekday: SUN TOWER, MON FACTORY, TUE
//   PIKE, WED ARENA, THU PALACE, FRI DOME, SAT PYRAMID (the calendar weekday, so
//   a wall clock moves him, as with the leaders' weekends). Each of the seven
//   lobbies has its own RYAN object with its own flag, FLAG_HOENN_RYAN_HIDE_<FACILITY>;
//   HoennUpdateRyan() sets all seven on every map load (from
//   HoennUpdateLeaderWeekends, before objects spawn), so he moves with the
//   next warp, never in front of you.
//
// What he says (callnative HoennSeek_RyanLine; text left in data[0] for
// `callstd MSGBOX_DEFAULT`, like the hint NPCs)
//   The first meeting is its own text (HoennRyanMet ends it). After that his
//   rants take turns (VAR_HOENN_RYAN_TURN): lock in, coffee and sushi, the
//   stationary bike, vacation jokes, unmarried men, showers (2.2), we all die
//   someday (2.2), the movie take (2.2: box 17 is someone in the crowd, so
//   HoennSeek_RyanLine sets VAR_0x8004 and the script plays the rest).
//   Bryan writes every rant himself (2.1-36e, Nov 29); the five earlier ones were retired.
//   The texts are in data/scripts/hoenn_2_1_lane_b.inc's 2.1-30 section.
#include "global.h"
#include "event_data.h"
#include "field_name_box.h"
#include "hoenn.h"
#include "rtc.h"
#include "script.h"
#include "constants/flags.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_1.h"

#if IS_HNS

enum RyanFacility
{
    RYAN_TOWER,
    RYAN_DOME,
    RYAN_PALACE,
    RYAN_ARENA,
    RYAN_FACTORY,
    RYAN_PIKE,
    RYAN_PYRAMID,
    RYAN_FACILITY_COUNT,
};

// Where he is, by calendar weekday.
static const u8 sLobbyOfTheDay[7] =
{
    [HOENN_SUNDAY]    = RYAN_TOWER,
    [HOENN_MONDAY]    = RYAN_FACTORY,
    [HOENN_MONDAY + 1] = RYAN_PIKE,     // Tuesday
    [HOENN_MONDAY + 2] = RYAN_ARENA,    // Wednesday
    [HOENN_MONDAY + 3] = RYAN_PALACE,   // Thursday
    [HOENN_MONDAY + 4] = RYAN_DOME,     // Friday
    [HOENN_SATURDAY]  = RYAN_PYRAMID,
};

// One flag per lobby (set = hidden).
static const u16 sHideFlags[RYAN_FACILITY_COUNT] =
{
    [RYAN_TOWER]   = FLAG_HOENN_RYAN_HIDE_TOWER,
    [RYAN_DOME]    = FLAG_HOENN_RYAN_HIDE_DOME,
    [RYAN_PALACE]  = FLAG_HOENN_RYAN_HIDE_PALACE,
    [RYAN_ARENA]   = FLAG_HOENN_RYAN_HIDE_ARENA,
    [RYAN_FACTORY] = FLAG_HOENN_RYAN_HIDE_FACTORY,
    [RYAN_PIKE]    = FLAG_HOENN_RYAN_HIDE_PIKE,
    [RYAN_PYRAMID] = FLAG_HOENN_RYAN_HIDE_PYRAMID,
};

// His rants, in the order they come. Each is a NULL-ended list of texts,
// played one after another: the field message buffer (gStringVar4) holds
// 1,000 bytes, so a long rant is split at a box break (two-byte toned
// letters make the pinyin longer than it looks).
extern const u8 HoennSeek_Text_RyanLockIn[];
extern const u8 HoennSeek_Text_RyanLockIn2[];
extern const u8 HoennSeek_Text_RyanCoffeeSushi[];
extern const u8 HoennSeek_Text_RyanBike[];
extern const u8 HoennSeek_Text_RyanVacationJokes[];
extern const u8 HoennSeek_Text_RyanVacationJokes2[];
extern const u8 HoennSeek_Text_RyanUnmarriedMen[];
extern const u8 HoennSeek_Text_RyanUnmarriedMen2[];
extern const u8 HoennSeek_Text_RyanShowers[];
extern const u8 HoennSeek_Text_RyanShowers2[];
extern const u8 HoennSeek_Text_RyanDeath[];
extern const u8 HoennSeek_Text_RyanDeath2[];
extern const u8 HoennSeek_Text_RyanMovie[];
extern const u8 HoennSeek_Text_RyanMovie2[];
extern const u8 HoennSeek_Text_RyanMovie3[];
extern const u8 HoennSeek_Text_RyanMovieCrowd[];
extern const u8 HoennSeek_Text_RyanMovieEnd[];

static const u8 *const sRantLockIn[] = {HoennSeek_Text_RyanLockIn, HoennSeek_Text_RyanLockIn2, NULL};
static const u8 *const sRantCoffeeSushi[] = {HoennSeek_Text_RyanCoffeeSushi, NULL};
static const u8 *const sRantBike[] = {HoennSeek_Text_RyanBike, NULL};
static const u8 *const sRantVacationJokes[] = {HoennSeek_Text_RyanVacationJokes, HoennSeek_Text_RyanVacationJokes2, NULL};
static const u8 *const sRantUnmarriedMen[] = {HoennSeek_Text_RyanUnmarriedMen, HoennSeek_Text_RyanUnmarriedMen2, NULL};
static const u8 *const sRantShowers[] = {HoennSeek_Text_RyanShowers, HoennSeek_Text_RyanShowers2, NULL};
static const u8 *const sRantDeath[] = {HoennSeek_Text_RyanDeath, HoennSeek_Text_RyanDeath2, NULL};
static const u8 *const sRantMovie[] = {HoennSeek_Text_RyanMovie, HoennSeek_Text_RyanMovie2, HoennSeek_Text_RyanMovie3, HoennSeek_Text_RyanMovieCrowd, HoennSeek_Text_RyanMovieEnd, NULL};

static const u8 *const *const sRants[] =
{
    sRantLockIn,
    sRantCoffeeSushi,
    sRantBike,
    sRantVacationJokes,
    sRantUnmarriedMen,
    sRantShowers,
    sRantDeath,
    sRantMovie,
};

// The movie rant's box 17 is someone in the crowd (Bryan, Dec 2).
static const u8 sNameAudience[] = _("AUDIENCE");

static u32 Today(void)
{
    u32 day = GetDayOfWeek();
    return day < 7 ? day : HOENN_SUNDAY;
}

// After HoennUpdateFanChains, on every map load: RYAN is in today's lobby,
// and only there.
void HoennUpdateRyan(void)
{
    u32 i, today = sLobbyOfTheDay[Today()];

    for (i = 0; i < RYAN_FACILITY_COUNT; i++)
    {
        if (i == today)
            FlagClear(sHideFlags[i]);
        else
            FlagSet(sHideFlags[i]);
    }
}

// callnative HoennSeek_RyanLine: picks the next rant (once you've met him);
// HoennSeek_RyanPart then plays it.
void HoennSeek_RyanLine(struct ScriptContext *ctx)
{
    u16 turn = VarGet(VAR_HOENN_RYAN_TURN);

    VarSet(VAR_HOENN_RYAN_TURN, turn + 1);
    gSpecialVar_0x8005 = turn % ARRAY_COUNT(sRants); // which rant
    gSpecialVar_0x8006 = 0;                           // which part of it
}

// callnative HoennSeek_RyanPart: the next text of the rant (in data[0], for
// callstd MSGBOX_DEFAULT), its speaker, and VAR_0x8004 TRUE if more follow.
void HoennSeek_RyanPart(struct ScriptContext *ctx)
{
    const u8 *const *rant = sRants[gSpecialVar_0x8005];
    const u8 *text = rant[gSpecialVar_0x8006++];

    ctx->data[0] = (u32)text;
    gSpeakerName = (text == HoennSeek_Text_RyanMovieCrowd) ? sNameAudience : NULL;
    gSpecialVar_0x8004 = (rant[gSpecialVar_0x8006] != NULL);
}

// special HoennRyanMet: the end of the first meeting.
void HoennRyanMet(void)
{
    FlagSet(FLAG_HOENN_RYAN_MET);
}

#endif // IS_HNS
