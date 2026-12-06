#ifndef GUARD_CONSTANTS_HOENN_EVENTS_2_2_H
#define GUARD_CONSTANTS_HOENN_EVENTS_2_2_H

// Hoenn & Seek 2.2 (Pangea): who owns which 2.2 flags and vars (2.2-01).
//
// 2.2 has no save block of its own and no save version bump. 2.1's block
// (constants/hoenn_layout.h: flags 0x2400-0x26FF, vars 0x7100-0x713F) was
// mostly unused when 2.1 shipped, so 2.2 takes the top half of each 2.1 lane
// and 2.1's spare blocks (hoenn-docs/lanes/2.2-lanes.md, section 4):
//
//   event flags  0x2400 shared 2.1 | 0x2440 2.1 lane A (128) | 0x24C0 2.2 lane A (64)
//                0x2500 2.1 lane B (128) | 0x2580 2.2 lane B (64)
//                0x25C0 journal (128) | 0x2640 2.2 shared (64)
//   daily        0x2680 +0x00 2.1 A, +0x10 2.1 B, +0x20 2.2 A (12), +0x2C 2.2 B (12), +0x38 2.2 shared (8)
//   weekly       0x26C0 same split as daily
//   vars         0x7100 2.1 shared, 0x7108 2.1 A (16), 0x7118 2.2 A (8),
//                0x7120 2.1 B (16), 0x7130 2.2 B (8), 0x7138 2.2 shared (8)
//
// The rules are 2.1's (constants/hoenn_events_2_1.h):
// - Names start with FLAG_HOENN_ / VAR_HOENN_ (gen_hoenn_ids.py skips them).
// - Define a part's flags in its lane's section below, as LANE_START + n,
//   kept together under a "// 2.2-NN: ..." comment. Never move a block:
//   numbers are saved.
// - A night event's daily flag also goes in sNightlyFlags (src/hoenn_flags.c).
// - Pangea has no hidden items, trainers or wild tables (plan section 3.3).
// - If a lane runs out, it takes from the shared block and says so in its
//   status file (hoenn-docs/lanes/2.2-lane-a.md / -b.md).
// - src/hoenn_flags.c checks at build time that the 2.2 blocks sit where this
//   says and that no 2.1 block reaches into them.

#include "constants/hoenn_events_2_1.h"

// ---- Event flags ---------------------------------------------------------
#define HOENN_22_LANE_A_FLAGS        (HOENN_21_FLAGS_START + 0x0C0) // 0x24C0, 64
#define HOENN_22_LANE_A_FLAGS_COUNT  0x40
#define HOENN_22_LANE_B_FLAGS        (HOENN_21_FLAGS_START + 0x180) // 0x2580, 64
#define HOENN_22_LANE_B_FLAGS_COUNT  0x40
#define HOENN_22_FLAGS_SHARED        HOENN_21_FLAGS_SPARE           // 0x2640, 64
#define HOENN_22_FLAGS_SHARED_COUNT  0x40

// ---- Daily and weekly flags (2.1's spare halves) ------------------------
// Taken by 2.1.3 on `hoenn` (merged in the 2.2 review): lane A daily +0 is
// FLAG_HOENN_DAILY_MOM_GIFT and lane A weekly +0 FLAG_HOENN_WEEKLY_MOM_BERRIES
// (hoenn_events_2_1.h, HOENN_21_DAILY/WEEKLY_SPARE + 0). They shipped in 2.1.3
// saves, so they keep their numbers: lane A's first free daily and weekly is +1.
#define HOENN_22_LANE_A_DAILY        (HOENN_21_DAILY_FLAGS_START + 0x20) // 12
#define HOENN_22_LANE_A_DAILY_COUNT  12
#define HOENN_22_LANE_B_DAILY        (HOENN_21_DAILY_FLAGS_START + 0x2C) // 12
#define HOENN_22_LANE_B_DAILY_COUNT  12
#define HOENN_22_SHARED_DAILY        (HOENN_21_DAILY_FLAGS_START + 0x38) //  8
#define HOENN_22_SHARED_DAILY_COUNT  8
#define HOENN_22_LANE_A_WEEKLY       (HOENN_21_WEEKLY_FLAGS_START + 0x20)
#define HOENN_22_LANE_A_WEEKLY_COUNT 12
#define HOENN_22_LANE_B_WEEKLY       (HOENN_21_WEEKLY_FLAGS_START + 0x2C)
#define HOENN_22_LANE_B_WEEKLY_COUNT 12
#define HOENN_22_SHARED_WEEKLY       (HOENN_21_WEEKLY_FLAGS_START + 0x38)
#define HOENN_22_SHARED_WEEKLY_COUNT 8

// ---- Vars ----------------------------------------------------------------
#define HOENN_22_LANE_A_VARS         (HOENN_21_VARS_START + 0x18) // 0x7118, 8
#define HOENN_22_LANE_A_VARS_COUNT   8
#define HOENN_22_LANE_B_VARS         (HOENN_21_VARS_START + 0x30) // 0x7130, 8
#define HOENN_22_LANE_B_VARS_COUNT   8
#define HOENN_22_VARS_SHARED         HOENN_21_VARS_SPARE          // 0x7138, 8
#define HOENN_22_VARS_SHARED_COUNT   8

// ==== Shared (2.2-01 on) ====================================================

// ---- 2.2-01: the twelve biomes (src/hoenn_pangea.c) ----------------------
// HOENN_PANGEA_* is a biome's index: its map section is
// HOENN_PANGEA_MAPSEC_FIRST + index (constants/hoenn_mapsecs.h, generated in
// this order) and its visited flag FLAG_HOENN_PANGEA_VISITED_FIRST + index.
// Append only: a biome's index picks a saved flag.
#define HOENN_PANGEA_EDGE        0
#define HOENN_PANGEA_FOREST      1
#define HOENN_PANGEA_RIVERLANDS  2
#define HOENN_PANGEA_SHORE       3
#define HOENN_PANGEA_DEEP        4
#define HOENN_PANGEA_CAVERNS     5
#define HOENN_PANGEA_HIGHLANDS   6
#define HOENN_PANGEA_DUNES       7
#define HOENN_PANGEA_EMBER       8
#define HOENN_PANGEA_FROST       9
#define HOENN_PANGEA_RUINS       10
#define HOENN_PANGEA_HEART       11
#define HOENN_PANGEA_BIOME_COUNT 12
// Visited flags: set the first time you stand in that biome (any map whose
// section is the biome's). THE HEART opens once the other eleven are set.
#define FLAG_HOENN_PANGEA_VISITED_FIRST (HOENN_22_FLAGS_SHARED + 0x00) // +0x00-0x0B, one per biome
#define FLAG_HOENN_PANGEA_VISITED_EDGE       (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_EDGE)
#define FLAG_HOENN_PANGEA_VISITED_FOREST     (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_FOREST)
#define FLAG_HOENN_PANGEA_VISITED_RIVERLANDS (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_RIVERLANDS)
#define FLAG_HOENN_PANGEA_VISITED_SHORE      (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_SHORE)
#define FLAG_HOENN_PANGEA_VISITED_DEEP       (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_DEEP)
#define FLAG_HOENN_PANGEA_VISITED_CAVERNS    (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_CAVERNS)
#define FLAG_HOENN_PANGEA_VISITED_HIGHLANDS  (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_HIGHLANDS)
#define FLAG_HOENN_PANGEA_VISITED_DUNES      (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_DUNES)
#define FLAG_HOENN_PANGEA_VISITED_EMBER      (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_EMBER)
#define FLAG_HOENN_PANGEA_VISITED_FROST      (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_FROST)
#define FLAG_HOENN_PANGEA_VISITED_RUINS      (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_RUINS)
#define FLAG_HOENN_PANGEA_VISITED_HEART      (FLAG_HOENN_PANGEA_VISITED_FIRST + HOENN_PANGEA_HEART)
// (shared +0x0C on: 2.2-11's unlock, the sweep)

// ==== Lane A (2.2) ==========================================================
// (2.2 lane A's flags and vars go here: HOENN_22_LANE_A_FLAGS + n,
//  HOENN_22_LANE_A_DAILY + n, HOENN_22_LANE_A_VARS + n)

// ---- 2.2-07: scene streaming (src/hoenn_pangea_stream.c) -----------------
// A streamed map's empty pool slots take this flag, and the stream sets it on
// every map load, so an empty slot never spawns. Never cleared.
#define FLAG_HOENN_PANGEA_POOL_EMPTY (HOENN_22_LANE_A_FLAGS + 0x00)

// ---- 2.2-22: SUNKEN RUINS (data/maps/Pangea_Ruins_hoenn/scripts.inc) -------
// The heart's gate has shown its "all eleven marks glow" line (once).
#define FLAG_HOENN_PANGEA_GATE_OPENED (HOENN_22_LANE_A_FLAGS + 0x01)

// ---- 2.2-11: the unlock, the way in and out (src/hoenn_pangea_lane_a.c) ----
// HoennPangeaUnlockState's five conditions, in the order the journal's PANGEA
// tab lists them (bit n of HoennPangeaUnlockMask).
#define HOENN_PANGEA_COND_CHAMPION 0 // the story's end: champion of all three leagues
#define HOENN_PANGEA_COND_DEX      1 // every in-scope species caught (living_dex.py's 416)
#define HOENN_PANGEA_COND_JOURNAL  2 // every JOHTO, KANTO and HOENN journal entry found
#define HOENN_PANGEA_COND_RED      3 // the final Red (TRAINER_RED_POSTOBC_HNS)
#define HOENN_PANGEA_COND_FRIENDS  4 // BRIDGETTE, AIDAN and BROCK beaten on HARD
#define HOENN_PANGEA_COND_COUNT    5
#define FLAG_HOENN_PANGEA_ENTERED     (HOENN_22_LANE_A_FLAGS + 0x02) // CELEBI has taken you once (the long shrine scene)
#define FLAG_HOENN_PANGEA_ARRIVING    (HOENN_22_LANE_A_FLAGS + 0x03) // set by the shrine, cleared by THE EDGE's landing scene
#define FLAG_HOENN_CALL_PANGEA_ELM    (HOENN_22_LANE_A_FLAGS + 0x04) // ELM's call: everything's done (call 160)
#define FLAG_HOENN_PANGEA_DEBUG_UNLOCK (HOENN_22_LANE_A_FLAGS + 0x05) // debug menu only: every condition counts as met

// ---- 2.2-30: CLAUDE, the finale and the credits (src/hoenn_pangea_lane_a.c) --
#define FLAG_HOENN_PANGEA_MET_CLAUDE   (HOENN_22_LANE_A_FLAGS + 0x06) // CLAUDE has given you the message
#define FLAG_HOENN_PANGEA_CREDITS_SEEN (HOENN_22_LANE_A_FLAGS + 0x07) // the credits have rolled from THE HEART once
#define FLAG_HOENN_PANGEA_WAKING       (HOENN_22_LANE_A_FLAGS + 0x08) // set before the credits save; the wake-up scene clears it
#define FLAG_HOENN_CALL_PANGEA_MAY     (HOENN_22_LANE_A_FLAGS + 0x09) // retired in 2.2-39 (MAY's call; ETHAN/LYRA find you in person now). Don't reuse.
// HoennPangeaRollCredits (VAR_0x8004): where you wake after the credits.
#define HOENN_PANGEA_WAKE_SHRINE 0 // the ILEX shrine (32,37): the first time, and the plan's "wake at the shrine"
#define HOENN_PANGEA_WAKE_HEART  1 // beside CLAUDE: a replay from CLAUDE

// ---- 2.2-39: ETHAN or LYRA find you at the ILEX shrine (hoenn_pangea_claude.inc) --
// The wake-up scene's ETHAN/LYRA object (LOCALID_HOENN_ILEX_PANGEA_NEIGHBOR). Set on
// every ILEX FOREST load; the scene clears it, walks them in and removes them.
#define FLAG_HOENN_HIDE_PANGEA_NEIGHBOR (HOENN_22_LANE_A_FLAGS + 0x0A)
// 2.2-40: THE EDGE's CELEBI, shown only when your own CELEBI can't follow you there
// (followers switched off, or none in the party); THE EDGE's OnTransition decides it.
#define FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI (HOENN_22_LANE_A_FLAGS + 0x0B)

// ==== Lane B (2.2) ==========================================================
// (2.2 lane B's flags and vars go here: HOENN_22_LANE_B_FLAGS + n,
//  HOENN_22_LANE_B_DAILY + n, HOENN_22_LANE_B_VARS + n)

// ---- 2.2-38: CELEBI turns PANGEA's day to night (src/hoenn_pangea_lane_b.c) --
// THE HEART's CELEBI can flip PANGEA between day and night. The flip only
// changes how the hour looks inside PANGEA (UpdateTimeOfDay asks
// HoennPangeaForcedHour); the real clock, daily resets and the rest of the
// world are untouched, and leaving PANGEA clears it.
#define VAR_HOENN_PANGEA_TIME   (HOENN_22_LANE_B_VARS + 0x00)
#define HOENN_PANGEA_TIME_REAL  0 // the real clock
#define HOENN_PANGEA_TIME_DAY   1 // day (shown as 1 PM)
#define HOENN_PANGEA_TIME_NIGHT 2 // night (shown as 10 PM)

#endif // GUARD_CONSTANTS_HOENN_EVENTS_2_2_H
