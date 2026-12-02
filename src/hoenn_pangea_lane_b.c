// Hoenn & Seek 2.2 (Pangea), lane B (hoenn-docs/lanes/2.2-lanes.md; status in 2.2-lane-b.md).
//
// Each 2.2 lane keeps its C code in its own files (this one, or the system
// files the lane owns: lanes doc, rule 2) so the two lanes never edit the same
// lines. Scripts and texts: data/scripts/hoenn_pangea_lane_b.inc. Flags and
// vars: lane B's section of constants/hoenn_events_2_2.h.
//
// - Hoenn22LaneBDueCall(): lane B's PokéGear event calls. The chain is
//   GetDueEventCall (src/hoenn_phone.c) → ... → Hoenn21LaneBDueCall (2.1's
//   last) → Hoenn22LaneADueCall → Hoenn22LaneBDueCall. Add one `if` per call, in
//   the order they should ring; IDs come from lane B's 2.2 range in
//   constants/hoenn_phone.h. A call by Brendan or May checks FLAG_HOENN_BM_PHONE
//   itself (2.1-15's note).
// - 2.2-38, CELEBI's day and night: THE HEART's CELEBI (the vignette CELEBI in
//   data/hoenn/pangea/vignettes/heart.json, out day and night) flips PANGEA
//   between day and night when you ask it. VAR_HOENN_PANGEA_TIME holds the
//   flip; HoennPangeaForcedHour, called from UpdateTimeOfDay (src/overworld.c,
//   one hook), turns it into an hour while you're in PANGEA, so the night tint,
//   FLAG_DAY_POKEMON / FLAG_NIGHT_POKEMON (which groups the stream shows),
//   gettimeofday and the TODAY page all follow it. The real clock never moves,
//   so no daily or weekly reset runs and the rest of the world keeps its time.
//   HoennPangeaTimeOnMapLoad (from HoennPangeaOnMapLoad) clears the flip on
//   the first map outside PANGEA.
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "overworld.h"
#include "rtc.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"
#include "constants/hoenn_phone.h"
#include "constants/rtc.h"

#if IS_HNS

u16 Hoenn22LaneBDueCall(void)
{
    return HOENN_CALL_NONE; // the end of the chain
}

// ---------------------------------------------------------------- 2.2-38

#define FORCED_DAY_HOUR   13 // the middle of HnS's day (10 AM to 6 PM)
#define FORCED_NIGHT_HOUR 22 // the middle of its night (7 PM to 6 AM)

// The hour PANGEA shows instead of the clock's, or -1 for the clock's own.
s32 HoennPangeaForcedHour(void)
{
    u16 time = VarGet(VAR_HOENN_PANGEA_TIME);

    if (time == HOENN_PANGEA_TIME_REAL || !HoennInPangea())
        return -1;
    return time == HOENN_PANGEA_TIME_NIGHT ? FORCED_NIGHT_HOUR : FORCED_DAY_HOUR;
}

// Every map load, before objects spawn: leaving PANGEA puts its time back.
// Inside, the hour is worked out again now, so the day/night Pokémon flags are
// right for the objects about to spawn.
void HoennPangeaTimeOnMapLoad(void)
{
    if (!HoennInPangea())
    {
        if (VarGet(VAR_HOENN_PANGEA_TIME) == HOENN_PANGEA_TIME_REAL)
            return;
        VarSet(VAR_HOENN_PANGEA_TIME, HOENN_PANGEA_TIME_REAL);
        // Review fix: recompute the time now, or the first map outside keeps
        // PANGEA's flipped FLAG_DAY/NIGHT_POKEMON and tint for its objects
        // (gTimeOfDay was only updated later, after they had spawned).
    }
    UpdateTimeOfDay();
}

// specialvar: TRUE if it's night in PANGEA right now (flipped or not).
u16 HoennPangeaIsNight(void)
{
    return GetTimeOfDay() == TIME_NIGHT;
}

// special: CELEBI flips PANGEA to the other half of the day. Morning and
// evening count as day, as they do for HnS's day and night Pokémon. Flipping
// back to what the clock says just clears the flip.
void HoennPangeaFlipTime(void)
{
    bool32 nightNow = (GetTimeOfDay() == TIME_NIGHT);
    bool32 clockNight;

    VarSet(VAR_HOENN_PANGEA_TIME, HOENN_PANGEA_TIME_REAL);
    clockNight = (GetTimeOfDay() == TIME_NIGHT);
    if (clockNight == nightNow)
        VarSet(VAR_HOENN_PANGEA_TIME, nightNow ? HOENN_PANGEA_TIME_DAY : HOENN_PANGEA_TIME_NIGHT);
    UpdateTimeOfDay();
}

// Is this streamed member THE HEART's CELEBI? (HoennSeek_PangeaTalk asks.)
bool32 HoennPangeaIsTimeCelebi(u16 graphicsId)
{
    return graphicsId == OBJ_EVENT_GFX_MON_BASE + SPECIES_CELEBI
        && gMapHeader.regionMapSectionId == MAPSEC_PANGEA_HEART;
}

#endif // IS_HNS
