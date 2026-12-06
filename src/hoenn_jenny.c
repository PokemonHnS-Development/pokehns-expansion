// Hoenn & Seek 2.3 P11: OFFICER JENNY's city cases (design: hoenn-docs/2.3-jenny.md).
//
// Three OFFICER JENNYs, sisters, one per region. Each is posted in one city at a
// time with one small case; once you've solved it she moves on to the next city
// and calls you from there. Johto's cases follow TEAM ROCKET's story (the WELL,
// the RADIO TOWER...), so a case can wait on the story: its "gate".
//
// THE DATA
//   data/hoenn/jenny_cases.json → tools/hoenn/gen_hoenn_jenny.py →
//   src/data/hoenn_jenny.h (the tables below) and data/scripts/hoenn_jenny_cases.inc
//   (every text, and one script per case "lead"). The generator also places her
//   objects (one per case city, LOCALID_HOENN_JENNY_<KEY>) and the lead
//   objects (LOCALID_HOENN_JENNY_LEAD_<KEY>) in the maps. Her own talk script is
//   hand-written: data/scripts/hoenn_jenny.inc.
//
// ONE TRACKER PER REGION
//   VAR_HOENN_JENNY_<REGION> = cases solved * HOENN_JENNY_STEPS + step, where the
//   step is NEW (not briefed), BRIEFED (the lead is out) or LEAD (the lead is
//   done; report back). The case she's on is the region's case number "solved";
//   once all are solved she stays at the last case's city for good. The journal
//   reads the tracker directly (each case's row: heard = briefed, found = solved),
//   so a case needs no flag of its own.
//
// WHERE SHE IS
//   HoennUpdateJenny() runs on every map load (after the festivals,
//   src/hoenn_2_1_lane_b.c). All of a region's JENNY objects share one hide flag,
//   and all its lead objects another: the flag is cleared only on the map where the
//   current one should be. So she disappears from her old city and appears in the
//   new one with no flag per city.
//
// LEADS
//   talk (a person or Pokémon to find), trainer (a suspect to beat), wild (a
//   Pokémon culprit to catch or knock out) or event (an event the game already
//   has; the case's "done" conditions say when it happened, which may be before
//   she asked). The generated lead scripts end in HoennSeek_EventScript_JennyLeadDone,
//   which calls HoennJennyLeadDone.
//
// THE TAKEOVER
//   While TEAM ROCKET holds GOLDENROD (VAR_GOLDENROD_CITY_STATE 6-9) and
//   JOHTO's cases aren't finished, she's in GOLDENROD's street with her ARCANINE,
//   facing a grunt and his KOFFING (FLAG_HOENN_JENNY_HIDE_STANDOFF, hand-placed
//   objects LOCALID_HOENN_STANDOFF_*), not in her case city. Her case leads stay.
//
// THE CALL
//   HOENN_CALL_JENNY rings after each case but the region's last: she calls from the
//   new city (the case's "call" text). VAR_HOENN_JENNY_CALLS keeps 4 bits per region,
//   the number of cases she has called about. Brock (Dec 6): it rang right after the
//   report and felt immediate, so it now waits until you're near her new city: in
//   it or on a map connected to it (the case's call maps, see "call_near").
//
// TEXTS THAT KNOW THE STORY
//   Any of a case's texts can have variants, each with hint-engine conditions; the
//   first that holds wins, else the plain text. Brock (Dec 6): when she says she's
//   off to a city whose TEAM ROCKET you've already beaten (the SLOWPOKE WELL, the
//   RADIO TOWER, CERULEAN's thief), she and her call from there say so.
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "hoenn_hints.h"
#include "rtc.h"
#include "script.h"
#include "data.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/hoenn_events.h"
#include "constants/hoenn_events_2_1.h"

#if IS_HNS

enum
{
    JENNY_LEAD_TALK,
    JENNY_LEAD_TRAINER,
    JENNY_LEAD_WILD,
    JENNY_LEAD_EVENT,
};

#define HOENN_JENNY_TEXT_COUNT (HOENN_JENNY_TEXT_CALL + 1)

// A text that replaces one of the case's HOENN_JENNY_TEXT_* while its conditions hold.
struct HoennJennyVariant
{
    u8 slot; // HOENN_JENNY_TEXT_*
    u8 condCount;
    const struct HoennHintCond *conds;
    const u8 *text;
};

struct HoennJennyCase
{
    u16 cityMap;  // MAP_* (group << 8 | num) where she stands for this case
    u16 leadMap;  // MAP_* of the lead object (event leads: MAP_UNDEFINED)
    u8 leadKind;  // JENNY_LEAD_*
    u8 rewardCount;
    u16 rewardItem;
    const struct HoennHintCond *appears; // she's only in the city once these hold
    u8 appearsCount;
    const struct HoennHintCond *gate; // the case opens when these hold
    u8 gateCount;
    const struct HoennHintCond *done; // event leads: done when these hold
    u8 doneCount;
    const struct HoennHintCond *leadAppears; // the lead object is only out while these hold (P11b: PETREL at night)
    u8 leadAppearsCount;
    const struct HoennJennyVariant *variants; // checked in order before texts[]
    u8 variantCount;
    const u16 *callMaps; // MAP_*: her call from this city only rings on these (NULL: anywhere)
    u8 callMapCount;
    const u8 *texts[HOENN_JENNY_TEXT_COUNT]; // HOENN_JENNY_TEXT_* (TEXT_DONE comes from the region)
};

struct HoennJennyRegion
{
    u16 var;      // the tracker
    u16 hideFlag; // shared by every JENNY object of the region
    u16 leadFlag; // shared by every lead object of the region
    u8 firstCase; // index in sJennyCases
    u8 caseCount;
    const u8 *doneText;
};

#include "data/hoenn_jenny.h"

STATIC_ASSERT(ARRAY_COUNT(sJennyRegions) == HOENN_JENNY_REGIONS, JennyRegionCount);

static u32 GetRegionId(void)
{
    return gSpecialVar_0x8004 < HOENN_JENNY_REGIONS ? gSpecialVar_0x8004 : HOENN_JENNY_JOHTO;
}

static u32 Solved(const struct HoennJennyRegion *r)
{
    u32 solved = VarGet(r->var) / HOENN_JENNY_STEPS;
    return solved < r->caseCount ? solved : r->caseCount;
}

static u32 Step(const struct HoennJennyRegion *r)
{
    return Solved(r) < r->caseCount ? VarGet(r->var) % HOENN_JENNY_STEPS : HOENN_JENNY_STEP_NEW;
}

// The case she's on (or, once every case is solved, the last one: she stays there).
static const struct HoennJennyCase *CurrentCase(const struct HoennJennyRegion *r)
{
    u32 n = Solved(r);

    if (n >= r->caseCount)
        n = r->caseCount - 1;
    return &sJennyCases[r->firstCase + n];
}

static bool32 LeadDone(const struct HoennJennyRegion *r, const struct HoennJennyCase *c)
{
    if (c->leadKind == JENNY_LEAD_EVENT)
        return HoennHintConditionsHold(c->done, c->doneCount);
    return Step(r) == HOENN_JENNY_STEP_LEAD;
}

static u16 CurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

// On every map load (HoennUpdateLeaderWeekends): only the current JENNY and her
// current lead are out.
// TEAM ROCKET holds GOLDENROD: MAHOGANY sets state 6 (and shows the grunts), the
// RADIO TOWER's rescue sets 10. (FLAG_HIDE_GOLDENROD_ROCKETS alone won't do: it's
// clear until your first visit to GOLDENROD too.)
static bool32 RocketTakeover(void)
{
    u16 state = VarGet(VAR_GOLDENROD_CITY_STATE);
    return state >= 6 && state < 10;
}

void HoennUpdateJenny(void)
{
    u32 i;
    u16 map = CurrentMap();
    bool32 takeover = RocketTakeover();

    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
    {
        const struct HoennJennyRegion *r = &sJennyRegions[i];
        const struct HoennJennyCase *c;

        FlagSet(r->hideFlag);
        FlagSet(r->leadFlag);
        if (r->caseCount == 0) // a region with no cases yet (P11b, P11c)
            continue;
        c = CurrentCase(r);
        // During the takeover JOHTO's JENNY is in GOLDENROD's street, holding off a
        // grunt with her ARCANINE (the standoff objects), not in her case city.
        if (c->cityMap == map && HoennHintConditionsHold(c->appears, c->appearsCount)
         && !(i == HOENN_JENNY_JOHTO && takeover && Solved(r) < r->caseCount))
            FlagClear(r->hideFlag);
        if (Solved(r) < r->caseCount && Step(r) == HOENN_JENNY_STEP_BRIEFED
         && c->leadKind != JENNY_LEAD_EVENT && c->leadMap == map
         && HoennHintConditionsHold(c->leadAppears, c->leadAppearsCount))
            FlagClear(r->leadFlag);
    }
    // P11b: VIRIDIAN's gauntlet objects only come out during its scene (hoenn_jenny.inc).
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_1);
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_2);
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_3);
    FlagSet(FLAG_HOENN_JENNY_HIDE_GAUNTLET_4);
    // Aidan, Dec 4: she isn't idle while ROCKET holds the city.
    if (takeover && Solved(&sJennyRegions[HOENN_JENNY_JOHTO]) < sJennyRegions[HOENN_JENNY_JOHTO].caseCount)
        FlagClear(FLAG_HOENN_JENNY_HIDE_STANDOFF);
    else
        FlagSet(FLAG_HOENN_JENNY_HIDE_STANDOFF);
}

// P11b: KANTO's executives and grunts (Emerald's unused slots, gen_hoenn_ids.py's
// LATE_TRAINERS). src/hoenn_scaling.c gives them the progress ladder, never below
// their own levels (60-71), so a case done late still fights at your level.
static const u16 sJennyTrainers[] = {
    TRAINER_LUCAS_2, TRAINER_MIKE_1, TRAINER_GRUNT_UNUSED, TRAINER_CINDY_2, TRAINER_GINA_AND_MIA_2,
    TRAINER_AMY_AND_LIV_3, TRAINER_BRENDAN_PLACEHOLDER, TRAINER_LEAF,
};

bool32 HoennIsJennyTrainer(const struct Trainer *trainer)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sJennyTrainers); i++)
        if (GetTrainerStructFromId(sJennyTrainers[i]) == trainer)
            return TRUE;
    return FALSE;
}

// specialvar VAR_RESULT, HoennJennyState (VAR_0x8004 = HOENN_JENNY_<REGION>):
// what talking to her does now (HOENN_JENNY_WAIT ... HOENN_JENNY_DONE).
u16 HoennJennyState(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];
    const struct HoennJennyCase *c;

    if (r->caseCount == 0 || Solved(r) >= r->caseCount)
        return HOENN_JENNY_DONE;
    c = CurrentCase(r);
    switch (Step(r))
    {
    case HOENN_JENNY_STEP_NEW:
        if (!HoennHintConditionsHold(c->gate, c->gateCount))
            return HOENN_JENNY_WAIT;
        if (c->leadKind == JENNY_LEAD_EVENT && LeadDone(r, c))
            return HOENN_JENNY_BRIEF_DONE;
        return HOENN_JENNY_BRIEF;
    case HOENN_JENNY_STEP_BRIEFED:
        return LeadDone(r, c) ? HOENN_JENNY_REPORT : HOENN_JENNY_REMIND;
    default:
        return HOENN_JENNY_REPORT;
    }
}

// callnative HoennSeek_JennyText, .byte HOENN_JENNY_TEXT_* (VAR_0x8004 = region):
// that text of her current case in data[0], for `callstd MSGBOX_DEFAULT` or
// `pokenavcall 0`.
void HoennSeek_JennyText(struct ScriptContext *ctx)
{
    u32 kind = ScriptReadByte(ctx);
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];
    const struct HoennJennyCase *c;
    const u8 *text = NULL;
    u32 i;

    if (r->caseCount == 0)
    {
        ctx->data[0] = (u32)r->doneText;
        return;
    }
    c = CurrentCase(r);
    if (kind == HOENN_JENNY_TEXT_DONE)
    {
        text = r->doneText;
    }
    else if (kind < HOENN_JENNY_TEXT_COUNT)
    {
        // The first variant of this text whose conditions hold, else the plain one.
        for (i = 0; i < c->variantCount && text == NULL; i++)
        {
            if (c->variants[i].slot == kind
             && HoennHintConditionsHold(c->variants[i].conds, c->variants[i].condCount))
                text = c->variants[i].text;
        }
        if (text == NULL)
            text = c->texts[kind];
    }
    ctx->data[0] = (u32)(text != NULL ? text : r->doneText); // the generator fills every text a case can reach
}

// special HoennJennyBriefed (VAR_0x8004 = region): the lead is out.
void HoennJennyBriefed(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];

    if (Solved(r) < r->caseCount && Step(r) == HOENN_JENNY_STEP_NEW)
        VarSet(r->var, Solved(r) * HOENN_JENNY_STEPS + HOENN_JENNY_STEP_BRIEFED);
    HoennUpdateJenny(); // a lead on this very map comes out once you move (P11b: PETREL)
}

// special HoennJennyLeadDone (VAR_0x8004 = region): the lead's script finished
// (found it, won, caught it). Its object stays hidden from now on.
void HoennJennyLeadDone(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];

    if (Solved(r) < r->caseCount && Step(r) == HOENN_JENNY_STEP_BRIEFED)
        VarSet(r->var, Solved(r) * HOENN_JENNY_STEPS + HOENN_JENNY_STEP_LEAD);
    FlagSet(r->leadFlag);
}

// specialvar VAR_RESULT, HoennJennyReward (VAR_0x8004 = region): the current
// case's reward in VAR_0x8005 (item) and VAR_0x8006 (count); FALSE if it has none.
bool16 HoennJennyReward(void)
{
    const struct HoennJennyCase *c = CurrentCase(&sJennyRegions[GetRegionId()]);

    gSpecialVar_0x8005 = c->rewardItem;
    gSpecialVar_0x8006 = c->rewardCount;
    return c->rewardItem != ITEM_NONE && c->rewardCount != 0;
}

// specialvar VAR_RESULT, HoennJennySolve (VAR_0x8004 = region): the current case
// is solved and she moves on. TRUE if it was the region's last case.
bool16 HoennJennySolve(void)
{
    const struct HoennJennyRegion *r = &sJennyRegions[GetRegionId()];
    u32 solved = Solved(r);

    if (solved < r->caseCount)
        VarSet(r->var, (solved + 1) * HOENN_JENNY_STEPS);
    return Solved(r) >= r->caseCount;
}

// specialvar VAR_RESULT, HoennJennyFinale (VAR_0x8004 = region): which thank-you
// a finished region gives: 0 = the first (the GROWLITHE DOLL), 1 = the second (a
// FIRE STONE), 2 = the third, 3 = all given. Each region gives one, in the order you finish them.
u16 HoennJennyFinale(void)
{
    if (!FlagGet(FLAG_HOENN_JENNY_GOT_DOLL))
        return 0;
    if (!FlagGet(FLAG_HOENN_JENNY_GOT_SECOND))
        return 1;
    if (!FlagGet(FLAG_HOENN_JENNY_GOT_THIRD))
        return 2;
    return 3;
}

// specialvar VAR_RESULT, HoennJennyFinaleOwed (VAR_0x8004 = region): TRUE while a
// finished region's thank-you couldn't be given yet (no room in the PC for the doll, or a full BAG).
// Counted: finished regions vs thank-yous given.
bool16 HoennJennyFinaleOwed(void)
{
    u32 i, finished = 0, given = 0;

    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
    {
        if (sJennyRegions[i].caseCount != 0 && Solved(&sJennyRegions[i]) >= sJennyRegions[i].caseCount)
            finished++;
    }
    given = FlagGet(FLAG_HOENN_JENNY_GOT_DOLL) + FlagGet(FLAG_HOENN_JENNY_GOT_SECOND) + FlagGet(FLAG_HOENN_JENNY_GOT_THIRD);
    return given < finished;
}

// ---------------------------------------------------------------------------
// The move-on call (HOENN_CALL_JENNY).

static u32 CallsRung(u32 region)
{
    return (VarGet(VAR_HOENN_JENNY_CALLS) >> (region * 4)) & 0xF;
}

static void SetCallsRung(u32 region, u32 count)
{
    u16 calls = VarGet(VAR_HOENN_JENNY_CALLS) & ~(0xF << (region * 4));

    VarSet(VAR_HOENN_JENNY_CALLS, calls | ((count & 0xF) << (region * 4)));
}

// Brock (Dec 6): her call from a city waits until you're near it (the case's call
// maps: the city and the maps joined to it), so it doesn't ring the moment she leaves.
static bool32 NearCallCity(const struct HoennJennyCase *c)
{
    u32 i;
    u16 map = CurrentMap();

    if (c->callMaps == NULL)
        return TRUE;
    for (i = 0; i < c->callMapCount; i++)
    {
        if (c->callMaps[i] == map)
            return TRUE;
    }
    return FALSE;
}

// The region whose call is due, or HOENN_JENNY_REGIONS. A call is due once she has
// moved on (cases solved > calls rung), isn't done with the region (the last
// case's goodbye is said in person, so it's marked rung without a call) and you're
// near her new city. If you reach her and she briefs you before the call rings
// (calls wait for each other), the call would be old news: it's marked rung
// without ringing.
static u32 DueCallRegion(void)
{
    u32 i;

    for (i = 0; i < HOENN_JENNY_REGIONS; i++)
    {
        const struct HoennJennyRegion *r = &sJennyRegions[i];
        u32 solved = Solved(r);

        if (r->caseCount == 0 || CallsRung(i) >= solved)
            continue;
        if (solved >= r->caseCount || Step(r) != HOENN_JENNY_STEP_NEW)
        {
            SetCallsRung(i, solved);
            continue;
        }
        if (!NearCallCity(CurrentCase(r)))
            continue;
        return i;
    }
    return HOENN_JENNY_REGIONS;
}

// From Hoenn21LaneBDueCall (src/hoenn_2_1_lane_b.c).
bool32 HoennJennyCallDue(void)
{
    return DueCallRegion() < HOENN_JENNY_REGIONS;
}

// special HoennJennyCallBegin, from the call's script: VAR_0x8004 = the region
// calling, and its call is marked rung.
void HoennJennyCallBegin(void)
{
    u32 region = DueCallRegion();

    if (region >= HOENN_JENNY_REGIONS)
        region = HOENN_JENNY_JOHTO; // can't happen: the call only starts when one is due
    else
        SetCallsRung(region, Solved(&sJennyRegions[region]));
    gSpecialVar_0x8004 = region;
}

#endif // IS_HNS
