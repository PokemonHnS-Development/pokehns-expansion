// Hoenn & Seek 2.3 P6: festival days.
//
// Four towns hold a festival on fixed days of the calendar week (the weekday
// the game shows, GetDayOfWeek, so changing the day at a wall clock moves them
// too, like the leaders' weekends):
//
//   GOLDENROD market   SAT and SUN, 6 AM to 6 PM   a travelling merchant's stall
//   ECRUTEAK dance     FRI, 6 PM to dawn           KIMONO GIRLS outside the theater
//   MT. PYRE lanterns  MON night (7 PM to dawn)    a lantern keeper on the summit
//   SLATEPORT fish     TUE, THU, SAT, 6 to 10 AM   a fish market on the seafront
//
// The night ones count a night as one weekday (HoennNightWeekday), so 1 AM on
// Tuesday is still MONDAY's lantern night.
//
// Every festival's people share one hide flag (FLAG_HOENN_FESTIVAL_HIDE_*).
// HoennUpdateFestivals() sets them on every map load (from the end of
// HoennUpdateLeaderWeekends, like RYAN's lobby), so a festival starts or packs
// up with the next warp, never in front of you. The screens were full where two
// of them go, so ECRUTEAK's dancers take the tiles of the lass and her EEVEE
// outside the theater (they step aside for the night), and SLATEPORT's fish
// market is Emerald's GABBY and TY objects, hidden for good after the story. The scripts are in
// data/scripts/hoenn_festivals.inc. The radio's PLACES AND PEOPLE reads today's
// festivals out (HoennRadioFestivals, a segment in radio_segments.json).
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "hoenn_radio.h"
#include "item.h"
#include "pokemon.h"
#include "event_object_movement.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/hoenn_journal.h"
#include "constants/items.h"

#if IS_HNS

#define DAY(d) (1 << (d))
#define TIMES(t) (1 << (t))

struct HoennFestival
{
    u8 days;          // a bit per HOENN_SUNDAY..HOENN_SATURDAY
    u8 times;         // a bit per TIME_MORNING..TIME_NIGHT
    bool8 byNight;    // the weekday is the night's (HoennNightWeekday)
    u16 hideFlag;
    u16 heardFlag;    // the journal entry the radio sets
    const u8 *radioLine;
};

static const struct HoennFestival sFestivals[HOENN_FESTIVAL_COUNT] =
{
    [HOENN_FESTIVAL_MARKET] =
    {
        .days = DAY(HOENN_SATURDAY) | DAY(HOENN_SUNDAY),
        .times = TIMES(TIME_MORNING) | TIMES(TIME_DAY),
        .hideFlag = FLAG_HOENN_FESTIVAL_HIDE_MARKET,
        .heardFlag = FLAG_HOENN_HEARD_FESTIVAL_MARKET,
        .radioLine = COMPOUND_STRING("GOLDENROD's market, by day!"),
    },
    [HOENN_FESTIVAL_DANCE] =
    {
        .days = DAY(HOENN_FRIDAY),
        .times = TIMES(TIME_EVENING) | TIMES(TIME_NIGHT),
        .byNight = TRUE,
        .hideFlag = FLAG_HOENN_FESTIVAL_HIDE_DANCE,
        .heardFlag = FLAG_HOENN_HEARD_FESTIVAL_DANCE,
        .radioLine = COMPOUND_STRING("ECRUTEAK dances from 6 PM!"),
    },
    [HOENN_FESTIVAL_LANTERNS] =
    {
        .days = DAY(HOENN_MONDAY),
        .times = TIMES(TIME_NIGHT),
        .byNight = TRUE,
        .hideFlag = FLAG_HOENN_FESTIVAL_HIDE_LANTERNS,
        .heardFlag = FLAG_HOENN_HEARD_FESTIVAL_LANTERNS,
        .radioLine = COMPOUND_STRING("MT. PYRE's lanterns tonight!"),
    },
    [HOENN_FESTIVAL_FISH] =
    {
        .days = DAY(HOENN_TUESDAY) | DAY(HOENN_THURSDAY) | DAY(HOENN_SATURDAY),
        .times = TIMES(TIME_MORNING),
        .hideFlag = FLAG_HOENN_FESTIVAL_HIDE_FISH,
        .heardFlag = FLAG_HOENN_HEARD_FESTIVAL_FISH,
        .radioLine = COMPOUND_STRING("SLATEPORT fish, 6 to 10 AM!"),
    },
};

static u32 Weekday(bool32 byNight)
{
    u32 day = byNight ? HoennNightWeekday() : GetDayOfWeek();
    return day < HOENN_WEEKDAY_COUNT ? day : HOENN_SUNDAY;
}

static bool32 IsOnNow(u32 festival)
{
    const struct HoennFestival *f = &sFestivals[festival];

    return (f->days & DAY(Weekday(f->byNight))) && (f->times & TIMES(GetTimeOfDay()));
}

// The festival's day is today (it may not have started yet). A night festival
// counts its own night too, so the radio still says so at 1 AM.
static bool32 IsToday(u32 festival)
{
    const struct HoennFestival *f = &sFestivals[festival];

    return (f->days & DAY(Weekday(FALSE))) || (f->byNight && IsOnNow(festival));
}

// After HoennUpdateRyan, on every map load.
void HoennUpdateFestivals(void)
{
    u32 i;

    for (i = 0; i < HOENN_FESTIVAL_COUNT; i++)
    {
        if (IsOnNow(i))
            FlagClear(sFestivals[i].hideFlag);
        else
            FlagSet(sFestivals[i].hideFlag);
    }
    // ECRUTEAK's lass and her EEVEE stand where the dancers do: the screen
    // there is full (tools/hoenn/check_screens.py), so they make room.
    if (FlagGet(FLAG_HOENN_FESTIVAL_HIDE_DANCE))
        FlagClear(FLAG_HOENN_FESTIVAL_AWAY_DANCE);
    else
        FlagSet(FLAG_HOENN_FESTIVAL_AWAY_DANCE);
}

// specialvar VAR_RESULT, HoennFestivalOn (VAR_0x8004 = HOENN_FESTIVAL_*):
// still on right now? A script asks before it sells or gives anything, so a
// festival that ended while you stood there closes politely.
bool8 HoennFestivalOn(void)
{
    return gSpecialVar_0x8004 < HOENN_FESTIVAL_COUNT && IsOnNow(gSpecialVar_0x8004);
}

// specialvar VAR_RESULT, HoennFestivalLanternGift: this week's gift from the
// lantern keeper, taking turns by the week.
u16 HoennFestivalLanternGift(void)
{
    static const u16 sGifts[] = {ITEM_CLEANSE_TAG, ITEM_SPELL_TAG, ITEM_DUSK_STONE, ITEM_REAPER_CLOTH};

    return sGifts[VarGet(VAR_HOENN_WEEK_SEEN) % ARRAY_COUNT(sGifts)];
}

// specialvar VAR_RESULT, HoennFestivalDanceFriendship: the dance warms your
// lead Pokémon (the first one with HP left) by 20 friendship, once a week.
// Puts its nickname in STR_VAR_1. FALSE if there's nobody to warm.
#define DANCE_FRIENDSHIP 20
bool8 HoennFestivalDanceFriendship(void)
{
    struct Pokemon *mon = GetFirstLiveMon();
    u32 friendship;

    if (mon == NULL)
        return FALSE;
    friendship = GetMonData(mon, MON_DATA_FRIENDSHIP) + DANCE_FRIENDSHIP;
    if (friendship > MAX_FRIENDSHIP)
        friendship = MAX_FRIENDSHIP;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    return TRUE;
}

// Radio segment FESTIVALS (PLACES AND PEOPLE): a heading and today's
// festivals, at most two (no day has more). Hearing one counts as hearing of it
// for the SEEKER'S JOURNAL.
static const u8 sRadioHeading[] = _("Today's festival news!");

u32 HoennRadioFestivals(const u8 **lines, u8 *bufs)
{
    u32 i, n = 0;

    for (i = 0; i < HOENN_FESTIVAL_COUNT && n < 2; i++)
    {
        if (!IsToday(i))
            continue;
        lines[1 + n++] = sFestivals[i].radioLine;
        FlagSet(sFestivals[i].heardFlag);
    }
    if (n == 0)
        return 0;
    lines[0] = sRadioHeading;
    return n + 1;
}

#endif // IS_HNS
