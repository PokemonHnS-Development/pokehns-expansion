// Hoenn & Seek: the strength mediums (Aidan, Nov 29, after the full playtest).
//
// Twin CHANNELERs read the training a Pokémon carries (its effort values) and
// move it around, without ever saying a number:
//   MOVE   HALF or ALL of one stat's training into another. Only for a Pokémon
//          whose training is complete (MAX_TOTAL_EVS, 510): "I can't feel
//          enough strength in it yet" otherwise. If the stat it goes to fills
//          up (MAX_PER_STAT_EVS, 252), the rest stays where it was and she
//          says it couldn't gain much more there.
//   CLEAR  forget one stat's training entirely, after a warning and two
//          confirmations (Aidan). Any Pokémon with training in that stat.
// SERA sits in MR. PSYCHIC's house in SAFFRON; her twin SOLA studies with the
// MOSSDEEP mind reader. Scripts in data/scripts/hoenn_ev_editor.inc.
//
// VAR_0x8004 is the party slot, VAR_0x8005 the stat training comes from (or is
// cleared), VAR_0x8006 the stat it goes to, VAR_0x8007 HOENN_EV_HALF/ALL.
// Stats are MON_DATA_*_EV offsets: 0 HP, 1 Atk, 2 Def, 3 Speed, 4 Sp. Atk,
// 5 Sp. Def. The menu shows them in the summary screen's order.
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "list_menu.h"
#include "malloc.h"
#include "pokemon.h"
#include "script_menu.h"
#include "string_util.h"
#include "constants/hoenn_events_2_1.h"

#if IS_HNS

static const u8 sEvStatNames[NUM_STATS][8] = {
    _("HP"), _("ATTACK"), _("DEFENSE"), _("SPEED"), _("SP. ATK"), _("SP. DEF"),
};

// Menu order: HP, ATTACK, DEFENSE, SP. ATK, SP. DEF, SPEED.
static const u8 sMenuOrder[NUM_STATS] = {0, 1, 2, 4, 5, 3};

static struct Pokemon *EditorMon(void)
{
    return &gPlayerParty[gSpecialVar_0x8004];
}

static u32 GetEv(struct Pokemon *mon, u32 stat)
{
    return GetMonData(mon, MON_DATA_HP_EV + stat);
}

static void SetEv(struct Pokemon *mon, u32 stat, u32 value)
{
    u8 ev = value;
    SetMonData(mon, MON_DATA_HP_EV + stat, &ev);
}

// specialvar VAR_RESULT, HoennEvTrainingState: HOENN_EV_NONE (no training at
// all), HOENN_EV_SOME, or HOENN_EV_FULL (510).
u16 HoennEvTrainingState(void)
{
    struct Pokemon *mon = EditorMon();
    u32 i, total = 0;

    for (i = 0; i < NUM_STATS; i++)
        total += GetEv(mon, i);
    if (total == 0)
        return HOENN_EV_NONE;
    return total >= MAX_TOTAL_EVS ? HOENN_EV_FULL : HOENN_EV_SOME;
}

// special HoennEvPushStatList: the six stat names for dynmultistack, no
// numbers; each entry's id is the stat. Names are Alloc'ed copies, because
// the menu frees every entry's name when it closes.
void HoennEvPushStatList(void)
{
    struct ListMenuItem entry;
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 *name = Alloc(sizeof(sEvStatNames[0]));
        StringCopy(name, sEvStatNames[sMenuOrder[i]]);
        entry.name = name;
        entry.id = sMenuOrder[i];
        MultichoiceDynamic_PushElement(entry);
    }
}

// specialvar VAR_RESULT, HoennEvStatState: about stat VAR_0x8005, puts its
// name in STR_VAR_2 (and VAR_0x8006's in STR_VAR_3 when it's a stat too).
// Returns HOENN_EV_NONE (no training there), HOENN_EV_SOME or HOENN_EV_FULL
// (252, as much as one stat can hold).
u16 HoennEvStatState(void)
{
    struct Pokemon *mon = EditorMon();
    u32 ev;

    if (gSpecialVar_0x8005 >= NUM_STATS)
        return HOENN_EV_NONE;
    StringCopy(gStringVar2, sEvStatNames[gSpecialVar_0x8005]);
    if (gSpecialVar_0x8006 < NUM_STATS)
        StringCopy(gStringVar3, sEvStatNames[gSpecialVar_0x8006]);
    ev = GetEv(mon, gSpecialVar_0x8005);
    if (ev == 0)
        return HOENN_EV_NONE;
    return ev >= MAX_PER_STAT_EVS ? HOENN_EV_FULL : HOENN_EV_SOME;
}

// specialvar VAR_RESULT, HoennEvMove: moves HALF (rounded up) or ALL of
// VAR_0x8005's training into VAR_0x8006, as much as fits under 252.
// HOENN_EV_MOVED_ALL, HOENN_EV_MOVED_SOME (the target filled up first) or
// HOENN_EV_MOVED_NONE (it was already full; nothing changed).
u16 HoennEvMove(void)
{
    struct Pokemon *mon = EditorMon();
    u32 from = gSpecialVar_0x8005, to = gSpecialVar_0x8006;
    u32 have, want, room, moved;

    if (from >= NUM_STATS || to >= NUM_STATS || from == to)
        return HOENN_EV_MOVED_NONE;
    have = GetEv(mon, from);
    want = (gSpecialVar_0x8007 == HOENN_EV_ALL) ? have : (have + 1) / 2;
    room = GetEv(mon, to) >= MAX_PER_STAT_EVS ? 0 : MAX_PER_STAT_EVS - GetEv(mon, to);
    moved = min(want, room);
    if (moved == 0)
        return HOENN_EV_MOVED_NONE;

    SetEv(mon, from, have - moved);
    SetEv(mon, to, GetEv(mon, to) + moved);
    CalculateMonStats(mon);
    return moved < want ? HOENN_EV_MOVED_SOME : HOENN_EV_MOVED_ALL;
}

// special HoennEvClear: forgets all of VAR_0x8005's training.
void HoennEvClear(void)
{
    struct Pokemon *mon = EditorMon();

    if (gSpecialVar_0x8005 >= NUM_STATS)
        return;
    SetEv(mon, gSpecialVar_0x8005, 0);
    CalculateMonStats(mon);
}

#endif // IS_HNS
