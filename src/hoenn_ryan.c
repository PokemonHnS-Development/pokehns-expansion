// Hoenn & Seek 2.1-30, redone in 2.1-36c (Bryan): RYAN at the BATTLE FRONTIER
// (2.1 plan section 14; an affectionate homage, written as an original character).
//
// Who he is
//   RYAN only speaks Mandarin, in pinyin with tone marks (the font has no
//   Chinese characters; the 14 toned vowels it lacked are drawn by
//   tools/hoenn/gen_hoenn_pinyin_glyphs.py). Every talk opens the same way,
//   "Wǒ kěyǐ shuō yí jù ma?" (我可以说一句吗？ "Can I say something?"), and he
//   says a lot more than one thing, then "Hǎo, wǒ shuō wán le." (好，我说完了。
//   "Okay, I'm done."). Nobody translates him. The hanzi and English of every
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
//   rants take turns (VAR_HOENN_RYAN_TURN): sushi vs. pizza, picky eaters,
//   delivering takeout, movie trivia, school and teachers, lock in, coffee and
//   sushi, the stationary bike (the last three added in 2.1-36e). The texts are in
//   data/scripts/hoenn_2_1_lane_b.inc's 2.1-30 section.
#include "global.h"
#include "event_data.h"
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

// His rants, in the order they come.
extern const u8 HoennSeek_Text_RyanSushiPizza[];
extern const u8 HoennSeek_Text_RyanPickyEaters[];
extern const u8 HoennSeek_Text_RyanDelivery[];
extern const u8 HoennSeek_Text_RyanMovies[];
extern const u8 HoennSeek_Text_RyanSchool[];
extern const u8 HoennSeek_Text_RyanLockIn[];
extern const u8 HoennSeek_Text_RyanCoffeeSushi[];
extern const u8 HoennSeek_Text_RyanBike[];

static const u8 *const sRants[] =
{
    HoennSeek_Text_RyanSushiPizza,
    HoennSeek_Text_RyanPickyEaters,
    HoennSeek_Text_RyanDelivery,
    HoennSeek_Text_RyanMovies,
    HoennSeek_Text_RyanSchool,
    HoennSeek_Text_RyanLockIn,      // 2.1-36e
    HoennSeek_Text_RyanCoffeeSushi, // 2.1-36e
    HoennSeek_Text_RyanBike,        // 2.1-36e
};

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

// callnative HoennSeek_RyanLine: the next rant (once you've met him).
void HoennSeek_RyanLine(struct ScriptContext *ctx)
{
    u16 turn = VarGet(VAR_HOENN_RYAN_TURN);

    VarSet(VAR_HOENN_RYAN_TURN, turn + 1);
    ctx->data[0] = (u32)sRants[turn % ARRAY_COUNT(sRants)];
}

// special HoennRyanMet: the end of the first meeting.
void HoennRyanMet(void)
{
    FlagSet(FLAG_HOENN_RYAN_MET);
}

#endif // IS_HNS
