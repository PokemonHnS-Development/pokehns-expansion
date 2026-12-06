#ifndef GUARD_CONSTANTS_HOENN_EVENTS_2_1_H
#define GUARD_CONSTANTS_HOENN_EVENTS_2_1_H

// Hoenn & Seek 2.1: who owns which 2.1 flags and vars (2.1-02).
//
// 2.0's event flags (constants/hoenn_events.h) are nearly used up, so 2.1 has
// its own range (constants/hoenn_layout.h: flags 0x2400-0x26FF, vars
// 0x7100-0x713F), split between the two builder lanes like 2.0's lane setup
// (hoenn-docs/lanes/2.1-lanes.md). The rules are 2.0's:
// - Names start with FLAG_HOENN_ / VAR_HOENN_ (gen_hoenn_ids.py skips them).
// - Define a part's flags in its lane's section below, as LANE_START + n,
//   kept together under a "// 2.1-NN: ..." comment. Never move a block:
//   numbers are saved.
// - Daily flags reset with the 2.0 ones at midnight; a night event's daily flag
//   also goes in sNightlyFlags (src/hoenn_flags.c). Weekly flags reset when a
//   new week starts.
// - 2.1 hidden items need a flag below 0x20E9, which this range isn't: take
//   them from the top of your 2.0 lane's hidden-item range, counting down
//   (HOENN_LANE_A_HIDDEN / HOENN_LANE_B_HIDDEN in constants/hoenn_events.h).
// - Since 2.2-01 the top third of each lane, the spare blocks and the spare
//   daily/weekly halves are 2.2's (constants/hoenn_events_2_2.h). A 2.1 fix that
//   runs out of its lane takes from 2.1's shared block.
// - src/hoenn_flags.c checks at build time that the blocks are in order and fit.

#include "constants/hoenn_layout.h"

// ---- Event flags (0x2400-0x267F) ---------------------------------------
#define HOENN_21_FLAGS_SHARED       (HOENN_21_FLAGS_START + 0x000) //  64  2.1-02, the sweep, anything both lanes use
#define HOENN_21_LANE_A_FLAGS       (HOENN_21_FLAGS_START + 0x040) // 128  lane A (the next 64 are 2.2 lane A's)
#define HOENN_21_LANE_A_FLAGS_COUNT 0x80
#define HOENN_21_LANE_B_FLAGS       (HOENN_21_FLAGS_START + 0x100) // 128  lane B (the next 64 are 2.2 lane B's)
#define HOENN_21_LANE_B_FLAGS_COUNT 0x80
#define HOENN_21_JOURNAL_FLAGS      (HOENN_21_FLAGS_START + 0x1C0) // 128  Seeker's Journal "heard" flags (generated, 2.1-05)
#define HOENN_21_JOURNAL_FLAGS_COUNT 0x80
#define HOENN_21_FLAGS_SPARE        (HOENN_21_FLAGS_START + 0x240) //  64  2.2's shared block since 2.2-01
#define HOENN_21_FLAGS_BLOCKS_END   HOENN_21_DAILY_FLAGS_START

// ---- Daily (0x2680-0x26BF) and weekly (0x26C0-0x26FF) flags ------------
#define HOENN_21_LANE_A_DAILY       (HOENN_21_DAILY_FLAGS_START + 0x00) // 16
#define HOENN_21_LANE_A_DAILY_COUNT 16
#define HOENN_21_LANE_B_DAILY       (HOENN_21_DAILY_FLAGS_START + 0x10) // 16
#define HOENN_21_LANE_B_DAILY_COUNT 16
#define HOENN_21_DAILY_SPARE        (HOENN_21_DAILY_FLAGS_START + 0x20) // 32, 2.2's since 2.2-01
#define HOENN_21_LANE_A_WEEKLY      (HOENN_21_WEEKLY_FLAGS_START + 0x00) // 16
#define HOENN_21_LANE_A_WEEKLY_COUNT 16
#define HOENN_21_LANE_B_WEEKLY      (HOENN_21_WEEKLY_FLAGS_START + 0x10) // 16
#define HOENN_21_LANE_B_WEEKLY_COUNT 16
#define HOENN_21_WEEKLY_SPARE       (HOENN_21_WEEKLY_FLAGS_START + 0x20) // 32, 2.2's since 2.2-01

// ---- Vars (0x7100-0x713F) -----------------------------------------------
#define HOENN_21_VARS_SHARED        (HOENN_21_VARS_START + 0x00) //  8
#define HOENN_21_LANE_A_VARS        (HOENN_21_VARS_START + 0x08) // 16 (the next 8 are 2.2 lane A's)
#define HOENN_21_LANE_A_VARS_COUNT  16
#define HOENN_21_LANE_B_VARS        (HOENN_21_VARS_START + 0x20) // 16 (the next 8 are 2.2 lane B's)
#define HOENN_21_LANE_B_VARS_COUNT  16
#define HOENN_21_VARS_SPARE         (HOENN_21_VARS_START + 0x38) //  8, 2.2's shared since 2.2-01
#define HOENN_21_VARS_BLOCKS_END    (HOENN_21_VARS_START + HOENN_21_VARS_COUNT)

// ==== Shared (2.1-02 on) ====================================================

// 2.1-02: scaled-opponent ladders for HoennScaledAce (src/hoenn_scaling.c,
// which explains each). Script constants, not flags: pass one in VAR_0x8004 to
// specialvar VAR_RESULT, HoennScaledAceForScript.
#define HOENN_LADDER_PROGRESS   0 // the progress cap; 85 after Wallace (DAMIAN, part 29's wild events)
#define HOENN_LADDER_TOP_90     1 // PROGRESS, then 85 / 87 / 90 after Wallace / Brendan & May / Red (Silver, rival, friends)
#define HOENN_LADDER_ELITE      2 // next Hoenn leader's ace - 1; 83 with 8 badges, 84 after Wallace (elite trainers)

// ==== Lane A (2.1) ==========================================================

// ---- 2.1-05: the SEEKER'S JOURNAL (src/hoenn_journal.c) -------------------
// Its heard flags are generated (one per event, tools/hoenn/gen_hoenn_journal.py
// from data/hoenn/journal.json): FLAG_HOENN_HEARD_<KEY> in HOENN_21_JOURNAL_FLAGS,
// numbers locked in data/hoenn/journal_flags.json.
#include "constants/hoenn_journal.h"

// ---- 2.1-35 (the sweep): shared flags ------------------------------------
#define FLAG_HOENN_MET_WEEKEND_LEADER  (HOENN_21_FLAGS_SHARED + 0x00) // unused since 2.3 P1 (was: met any leader at a weekend spot)
// The strength mediums (after the full playtest, Nov 29): SERA in SAFFRON, SOLA in
// MOSSDEEP move or clear a Pokémon's effort values. src/hoenn_ev_editor.c.
#define FLAG_HOENN_MET_SERA            (HOENN_21_FLAGS_SHARED + 0x01) // SERA's introduction was given
#define FLAG_HOENN_MET_SOLA            (HOENN_21_FLAGS_SHARED + 0x02) // SOLA's introduction was given
#define FLAG_HOENN_CALL_MEDIUMS        (HOENN_21_FLAGS_SHARED + 0x03) // ETHAN or LYRA's call about SERA rang
#define FLAG_HOENN_TUTOR_EGG           (HOENN_21_FLAGS_SHARED + 0x04) // MAVIS's screen is open on egg moves (cleared on every way out)
#define FLAG_HOENN_TUTOR_EVENT         (HOENN_21_FLAGS_SHARED + 0x05) // MAVIS's screen is open on event moves (cleared on every way out)
#define FLAG_HOENN_MET_MAVIS           (HOENN_21_FLAGS_SHARED + 0x06) // MAVIS's introduction was given
#define FLAG_HOENN_CALL_MAVIS          (HOENN_21_FLAGS_SHARED + 0x07) // ETHAN or LYRA's call about MAVIS rang
// 2.3 P2a: secret bases start in GOLDENROD (data/scripts/hoenn_bases_23.inc).
#define FLAG_HOENN_NEIGHBOR_BASE_SCENE (HOENN_21_FLAGS_SHARED + 0x08) // 2.3 P2a: ETHAN or LYRA showed you SECRET POWER in ILEX FOREST
#define FLAG_HOENN_MET_BASE_CAMPER     (HOENN_21_FLAGS_SHARED + 0x09) // the GOLDENROD camper explained SECRET BASES
// (+0x0A-0x0F and +0x38-0x3B are 2.3 P6's festivals, +0x10-0x1F P9's chains, +0x20-0x37 P1's weekend leaders)
#define FLAG_HOENN_NEIGHBOR_TOWN_BLACKTHORN (HOENN_21_FLAGS_SHARED + 0x3C) // 2.3 P2a: ETHAN or LYRA's BLACKTHORN walk-up done

// 2.1.3 capped Mom at one gift a day and berries once a week (HOENN_21_DAILY_SPARE + 0 and
// HOENN_21_WEEKLY_SPARE + 0, free again). Since Dec 3 (Brock) she shops 15 times less often and
// buys 15 at a time instead: this var counts battle savings toward her next berry run.
// (Was HOENN_21_VARS_SHARED + 0 in #234, which 2.3 P9's chain block also took; moved to a
// lane A var that hoenn-2.2 doesn't use either: 2.2 has +0x10-0x17.)
#define VAR_HOENN_MOM_BERRY_SAVED      (HOENN_21_LANE_A_VARS + 0x0B)  // money saved from battles since her last berry run (capped at MOM_RANDOM_THRESHOLD)
#define HOENN_EV_NONE       0 // HoennEvTrainingState / HoennEvStatState
#define HOENN_EV_SOME       1
#define HOENN_EV_FULL       2
#define HOENN_EV_HALF       0 // VAR_0x8007 for HoennEvMove (the menu's order)
#define HOENN_EV_ALL        1
#define HOENN_EV_MOVED_ALL  0 // HoennEvMove's result
#define HOENN_EV_MOVED_SOME 1 //   the stat it went to filled up; the rest stayed
#define HOENN_EV_MOVED_NONE 2 //   that stat was already full; nothing moved
#define FLAG_HOENN_GOT_SEEKERS_JOURNAL (HOENN_21_LANE_A_FLAGS + 0x00) // Elm's aide gave it

// ---- 2.1-06: the journal's rewards (a region's page all found) -------------
#define FLAG_HOENN_JOURNAL_DOLL_JOHTO  (HOENN_21_LANE_A_FLAGS + 0x01) // Elm gave the CELEBI DOLL
#define FLAG_HOENN_JOURNAL_DOLL_KANTO  (HOENN_21_LANE_A_FLAGS + 0x02) // Oak gave the MEW DOLL
#define FLAG_HOENN_JOURNAL_DOLL_HOENN  (HOENN_21_LANE_A_FLAGS + 0x03) // Birch gave the JIRACHI DOLL
#define FLAG_HOENN_CALL_JOURNAL_JOHTO  (HOENN_21_LANE_A_FLAGS + 0x04) // Elm's call rang
#define FLAG_HOENN_CALL_JOURNAL_KANTO  (HOENN_21_LANE_A_FLAGS + 0x05) // Oak's
#define FLAG_HOENN_CALL_JOURNAL_HOENN  (HOENN_21_LANE_A_FLAGS + 0x06) // Birch's

// ---- 2.1-07: the daily swarm (src/hoenn_swarm.c) ----------------------------
#define FLAG_HOENN_SWARM_MET           (HOENN_21_LANE_A_FLAGS + 0x07) // met a swarm Pokémon (the journal's found)
#define VAR_HOENN_SWARM_TODAY          (HOENN_21_LANE_A_VARS + 0x00)  // today's row in sHoennSwarms + 1 (0 = not rolled yet)

// ---- 2.1-08: SILVER keeps up (src/hoenn_silver.c) ---------------------------
#define FLAG_HOENN_HIDE_SILVER_LEAGUE  (HOENN_21_LANE_A_FLAGS + 0x08) // his object at the Ever Grande Pokémon League (set until Wallace is beaten)
#define FLAG_HOENN_MET_SILVER_HOENN    (HOENN_21_LANE_A_FLAGS + 0x09) // talked to him there once
#define FLAG_HOENN_SILVER_CELEBI_LINE  (HOENN_21_LANE_A_FLAGS + 0x0A) // he told you what he remembered after the Route 22 scene
#define FLAG_HOENN_BM_SILVER_LINE      (HOENN_21_LANE_A_FLAGS + 0x0B) // Brendan or May told you they met him

// 2.1-12/14: the three friend trainers (src/hoenn_friends.c; one per friend, in HOENN_FRIEND_* order)
#define FLAG_HOENN_MET_BRIDGETTE       (HOENN_21_LANE_A_FLAGS + 0x0C) // talked once (her name line is first-meeting only)
#define FLAG_HOENN_MET_AIDAN           (HOENN_21_LANE_A_FLAGS + 0x0D)
#define FLAG_HOENN_MET_BROCK           (HOENN_21_LANE_A_FLAGS + 0x0E)
#define FLAG_HOENN_HARD_BEAT_BRIDGETTE (HOENN_21_LANE_A_FLAGS + 0x0F) // first HARD win (2.1-14; Pangea reads them)
#define FLAG_HOENN_HARD_BEAT_AIDAN     (HOENN_21_LANE_A_FLAGS + 0x10)
#define FLAG_HOENN_HARD_BEAT_BROCK     (HOENN_21_LANE_A_FLAGS + 0x11)
#define FLAG_HOENN_BROCK_BEST_FRIEND   (HOENN_21_LANE_A_FLAGS + 0x12) // 2.1-14: you've beaten ATHLETE BROCK once (he calls you his best friend)
// 2.1-15: the second rival, ETHAN or LYRA (Elm's neighbor; the other gender from the player)
#define FLAG_HOENN_HIDE_LAB_NEIGHBOR       (HOENN_21_LANE_A_FLAGS + 0x13) // 2.1-15: ETHAN/LYRA in Elm's lab (decided on every arrival)
#define FLAG_HOENN_NEIGHBOR_PHONE_ETHAN    (HOENN_21_LANE_A_FLAGS + 0x14) // number registered (a female player's neighbor)
#define FLAG_HOENN_NEIGHBOR_PHONE_LYRA     (HOENN_21_LANE_A_FLAGS + 0x15) // (a male player's neighbor)
#define FLAG_HOENN_HIDE_ROUTE29_NEIGHBOR   (HOENN_21_LANE_A_FLAGS + 0x16) // their object on Route 29 (only out during the catching demo)
#define FLAG_HOENN_CALL_NEIGHBOR_FIRST     (HOENN_21_LANE_A_FLAGS + 0x17) // their milestone calls, one flag each, in
#define FLAG_HOENN_CALL_NEIGHBOR_LAST      (HOENN_21_LANE_A_FLAGS + 0x1F) //   HOENN_CALL_NEIGHBOR_* order (9 flags)
#define FLAG_HOENN_NEIGHBOR_TOWN_FIRST     (HOENN_21_LANE_A_FLAGS + 0x20) // 2.1-16: their in-person scenes done, one flag
#define FLAG_HOENN_NEIGHBOR_TOWN_LAST      (HOENN_21_LANE_A_FLAGS + 0x28) //   per HOENN_NEIGHBOR_TOWN_* below (9 flags)
#define FLAG_HOENN_NEIGHBOR_STAYED         (FLAG_HOENN_NEIGHBOR_TOWN_FIRST + 8) // the Oak's-lab scene: they stay in Kanto as Oak's field aide
#define FLAG_HOENN_HIDE_NEIGHBOR_TOWN      (HOENN_21_LANE_A_FLAGS + 0x29) // their object in each scene's map (decided on every arrival)
#define VAR_HOENN_NEIGHBOR_STATE           (HOENN_21_LANE_A_VARS + 0x04)  // HOENN_NEIGHBOR_* below
// VAR_HOENN_NEIGHBOR_STATE
#define HOENN_NEIGHBOR_NOT_MET   0 // in Elm's lab from your first visit
#define HOENN_NEIGHBOR_WAITING   1 // you have your starter: they want a word before you leave the lab
#define HOENN_NEIGHBOR_PHONE     2 // number given; the catching demo waits on Route 29
#define HOENN_NEIGHBOR_DEMO_DONE 3 // they showed you how to catch and gave you POKé BALLS
// 2.1-16: their in-person scenes (VAR_0x8004 for the specials). Each town's is
// out while you're short of the badge that's next there; the lab's after 16.
// 2.3 P2a (Brock, Dec 3): VIOLET, AZALEA, GOLDENROD and ECRUTEAK were dropped
// (they meet you at MR. POKéMON's and in ILEX FOREST instead), so 0-3 are
// retired; BLACKTHORN takes 0's place with a flag of its own, because a save
// may have 0's flag set from VIOLET.
#define HOENN_NEIGHBOR_TOWN_BLACKTHORN 0 // 8 Johto badges, before the Johto title: ROUTE 45's shortcut
#define HOENN_NEIGHBOR_TOWN_RETIRED_1  1 // was AZALEA
#define HOENN_NEIGHBOR_TOWN_RETIRED_2  2 // was GOLDENROD
#define HOENN_NEIGHBOR_TOWN_RETIRED_3  3 // was ECRUTEAK
#define HOENN_NEIGHBOR_TOWN_OLIVINE   4 // before your 6th
#define HOENN_NEIGHBOR_TOWN_VERMILION 5 // Johto champion, before all 8 Kanto badges
#define HOENN_NEIGHBOR_TOWN_CERULEAN  6 // same
#define HOENN_NEIGHBOR_TOWN_PEWTER    7 // same
#define HOENN_NEIGHBOR_TOWN_OAKS_LAB  8 // all 8 Kanto badges: they tell OAK they'll stay
#define HOENN_NEIGHBOR_TOWN_COUNT     9
// 2.1-32: ANAMARIA, the professional organizer (Cherrygrove House 3; lane B's
// part, built by lane A, so it takes lane A's IDs). src/hoenn_organizer.c.
#define FLAG_HOENN_MET_ANAMARIA            (HOENN_21_LANE_A_FLAGS + 0x2A) // her introduction was given
#define FLAG_HOENN_HIDE_ORGANIZER_YOUNGSTER (HOENN_21_LANE_A_FLAGS + 0x2B) // the youngster who used to live there (gone once he's complained)
#define VAR_HOENN_ORGANIZER_SKIP           (HOENN_21_LANE_A_VARS + 0x05)  // boxes to leave alone + 1 (0 = never asked)
#define VAR_HOENN_ORGANIZER_NAMED          (HOENN_21_LANE_A_VARS + 0x06)  // bit n: she named box n (BY TYPE), so she may rename it
#define HOENN_ORGANIZE_BY_NUMBER 0 // VAR_0x8004 for HoennOrganizeBoxes (her menu's order)
#define HOENN_ORGANIZE_BY_TYPE   1
#define HOENN_ORGANIZE_BY_LEVEL  2
#define HOENN_ORGANIZE_DEX_NATIONAL 0 // VAR_0x8007 for BY NUMBER (2.2.1): which POKéDEX's numbers
#define HOENN_ORGANIZE_DEX_JOHTO    1
#define HOENN_ORGANIZE_DEX_KANTO    2
#define HOENN_ORGANIZE_DEX_HOENN    3
#define HOENN_ORGANIZE_DONE      0 // HoennOrganizeBoxes' result
#define HOENN_ORGANIZE_PACKED    1 // BY TYPE: the box breaks didn't fit, so the boxes are packed tightly
#define HOENN_ORGANIZE_EMPTY     2 // nothing to sort in the chosen boxes
#define HOENN_ORGANIZE_FAILED    3 // a check failed; nothing was moved (or, after moving, the totals differ)
// 2.1-31: DAN, the history broadcaster (PEWTER MUSEUM 2F; lane B's part, built
// by lane A, so lane A's IDs). src/hoenn_dan.c.
#define FLAG_HOENN_MET_DAN                 (HOENN_21_LANE_A_FLAGS + 0x2C) // his introduction was given
#define FLAG_HOENN_DAN_ALL_TOLD            (HOENN_21_LANE_A_FLAGS + 0x2D) // you've heard his last episode to the end
#define FLAG_HOENN_CALL_DAN                (HOENN_21_LANE_A_FLAGS + 0x2E) // Brendan's call about his show rang
#define FLAG_HOENN_WEEKLY_DAN              (HOENN_21_LANE_A_WEEKLY + 0)   // an episode was finished this week
#define VAR_HOENN_DAN_EPISODE              (HOENN_21_LANE_A_VARS + 0x07)  // the episode he's on (index, append-only list)
#define VAR_HOENN_DAN_PART                 (HOENN_21_LANE_A_VARS + 0x08)  // installments of it you've heard
#define HOENN_DAN_NEW      0 // HoennDanState: a new episode starts
#define HOENN_DAN_CONTINUE 1 //   its next installment
#define HOENN_DAN_WAIT     2 //   finished; the next one comes with the new week
#define HOENN_DAN_DONE     3 //   every episode told
#define HOENN_DAN_TEXT_PART   0 // callnative HoennSeek_DanText's .byte
#define HOENN_DAN_TEXT_TEASER 1
#define HOENN_DAN_TEXT_REPLAY 2
// 2.1-33: box wallpapers (lane B's part, built by lane A, so lane A's IDs).
// src/hoenn_wallpapers.c; the wallpaper IDs are in constants/hoenn_wallpapers.h.
#define VAR_HOENN_WALLPAPER_NEWS           (HOENN_21_LANE_A_VARS + 0x09)  // bit n: the AWARDS wallpaper n was announced
// 2.1-36d (18 PC boxes): ANAMARIA's named boxes past 16 (src/hoenn_organizer.c).
#define VAR_HOENN_ORGANIZER_NAMED_HI       (HOENN_21_LANE_A_VARS + 0x0A)  // bit n: she named box 16 + n
#define FLAG_HOENN_DAILY_BRIDGETTE     (HOENN_21_LANE_A_DAILY + 0)    // battled today
#define FLAG_HOENN_DAILY_AIDAN         (HOENN_21_LANE_A_DAILY + 1)
#define FLAG_HOENN_DAILY_BROCK         (HOENN_21_LANE_A_DAILY + 2)
#define VAR_HOENN_FRIEND_LV_BRIDGETTE  (HOENN_21_LANE_A_VARS + 0x01)  // her ace's level in your last battle (0 = never)
#define VAR_HOENN_FRIEND_LV_AIDAN      (HOENN_21_LANE_A_VARS + 0x02)
#define VAR_HOENN_FRIEND_LV_BROCK      (HOENN_21_LANE_A_VARS + 0x03)
#define HOENN_FRIEND_BRIDGETTE 0 // VAR_0x8004 for the friends' specials
#define HOENN_FRIEND_AIDAN     1
#define HOENN_FRIEND_BROCK     2
#define HOENN_FRIEND_COUNT     3
#define HOENN_NAME_OTHER       0 // HoennFriendNameLine
#define HOENN_NAME_AIDAN       1
#define HOENN_NAME_BRIDGET     2
#define HOENN_NAME_BROCK       3
#define HOENN_FRIEND_STATE_FIRST    0 // HoennFriendTalkState: first meeting (sets the met flag)
#define HOENN_FRIEND_STATE_AGAIN    1
#define HOENN_FRIEND_STATE_STRONGER 2 // the ladder is higher than at your last battle
#define HOENN_FRIEND_STATE_TODAY    3 // already battled today
#define HOENN_FRIEND_TEXT_MEET      0 // callnative HoennSeek_FriendText, .byte HOENN_FRIEND_TEXT_*
#define HOENN_FRIEND_TEXT_NAME      1 // the line for your name (only when HoennFriendHasNameLine)
#define HOENN_FRIEND_TEXT_AGAIN     2 // ends with the "battle?" question
#define HOENN_FRIEND_TEXT_STRONGER  3 // ends with the "battle?" question
#define HOENN_FRIEND_TEXT_ASK       4 // first meeting's question
#define HOENN_FRIEND_TEXT_GO        5
#define HOENN_FRIEND_TEXT_WON       6
#define HOENN_FRIEND_TEXT_RAN       7
#define HOENN_FRIEND_TEXT_DECLINE   8
#define HOENN_FRIEND_TEXT_TODAY     9
#define HOENN_FRIEND_TEXT_HARD_WON  10
#define HOENN_FRIEND_TEXT_COUNT     11
#define HOENN_FRIEND_CHOICE_NORMAL  0 // the NORMAL / HARD / NO menu after the final Red
#define HOENN_FRIEND_CHOICE_HARD    1

// ==== Lane B (2.1) ============================================

// 2.1-34: Teleport to your secret base. Your own base's entrance, recorded each
// time you walk into it (HoennRecordBaseEntrance, src/hoenn_2_1_lane_b.c).
#define VAR_HOENN_BASE_TELEPORT_ID   (HOENN_21_LANE_B_VARS + 0) // the base's secretBaseId; 0 = none recorded
#define VAR_HOENN_BASE_TELEPORT_MAP  (HOENN_21_LANE_B_VARS + 1) // mapGroup << 8 | mapNum of the map outside
#define VAR_HOENN_BASE_TELEPORT_XY   (HOENN_21_LANE_B_VARS + 2) // x | y << 8: the tile you walked in from
// HoennTeleportGo's choice (VAR_RESULT): the menu's order.
#define HOENN_TELEPORT_TO_CENTER 0
#define HOENN_TELEPORT_TO_BASE   1

// 2.1-18 to 20: gym leaders' weekends. Three flags per leader (gym, spot, dojo),
// 24 leaders; the names are generated (constants/hoenn_weekends.h, from
// data/hoenn/leader_weekends.json, whose "slot" picks the leader's three).
#define HOENN_21_WEEKEND_FLAGS       (HOENN_21_LANE_B_FLAGS + 0x00) // 72 flags: +0x00-0x47
#define FLAG_HOENN_CALL_WEEKENDS     (HOENN_21_LANE_B_FLAGS + 0x48) // May: the League's weekend memo
// 2.3 P1: one "met at the weekend spot" flag per leader (FLAG_HOENN_WEEKEND_MET_<KEY>, by
// slot), for the journal's leader rows. Shared +0x08-0x1F stay free for small 2.1 fixes.
#define HOENN_WEEKEND_MET_FLAGS      (HOENN_21_FLAGS_SHARED + 0x20) // 24 flags: +0x20-0x37
#include "constants/hoenn_weekends.h"

// 2.1-21 to 23: fan-favorite chains (Brock, Misty, Blue; data/hoenn/fan_chains.json,
// src/hoenn_2_1_lane_b.c). Four flags and two vars per chain: the flags hide the chain's
// own objects away from the weekend spot (one per place) and mark its phone call.
#define HOENN_21_CHAIN_FLAGS         (HOENN_21_LANE_B_FLAGS + 0x49) // 12 flags: +0x49-0x54, 4 per chain
#define VAR_HOENN_CHAIN_POOL_TURN    (HOENN_21_LANE_B_VARS + 3)     // counts pool lines said (they take turns)
// Brock (2.1-21): MUSEUM → MT. MOON → the DAY CARE → MUSEUM, an ONIX DOLL.
#define FLAG_HOENN_CHAIN_BROCK_MTMOON  (HOENN_21_CHAIN_FLAGS + 0) // hides Brock (and his GOLEM) in MT. MOON
#define FLAG_HOENN_CHAIN_BROCK_DAYCARE (HOENN_21_CHAIN_FLAGS + 1) // hides Brock at ROUTE 34's DAY CARE
#define FLAG_HOENN_CALL_BROCK_CHAIN    (HOENN_21_CHAIN_FLAGS + 3) // Brendan's call once the doll is yours
#define VAR_HOENN_CHAIN_BROCK          (HOENN_21_LANE_B_VARS + 4) // steps done, 0-4 (HOENN_CHAIN_DONE = 4)
#define VAR_HOENN_CHAIN_BROCK_WEEKEND  (HOENN_21_LANE_B_VARS + 5) // the weekend of the last step (HoennChainWeekendId)
#define FLAG_HOENN_CHAIN_MISTY_SEAFOAM (HOENN_21_CHAIN_FLAGS + 4) // hides Misty (and her STARMIE) in SEAFOAM 1F
#define FLAG_HOENN_CHAIN_MISTY_GYM     (HOENN_21_CHAIN_FLAGS + 5) // hides Misty's rehearsal in CERULEAN GYM
#define FLAG_HOENN_CALL_MISTY_CHAIN    (HOENN_21_CHAIN_FLAGS + 7) // May's call once the doll is yours
#define VAR_HOENN_CHAIN_MISTY          (HOENN_21_LANE_B_VARS + 6)
#define VAR_HOENN_CHAIN_MISTY_WEEKEND  (HOENN_21_LANE_B_VARS + 7)
#define HOENN_CHAIN_BROCK 0 // VAR_0x8004 for the chain specials (the order of fan_chains.json)
#define HOENN_CHAIN_MISTY 1
#define FLAG_HOENN_CHAIN_BLUE_DAISY    (HOENN_21_CHAIN_FLAGS + 8)  // hides Blue at DAISY's house
#define FLAG_HOENN_CHAIN_BLUE_LAB      (HOENN_21_CHAIN_FLAGS + 9)  // hides Blue in OAK's lab
#define FLAG_HOENN_CALL_BLUE_CHAIN     (HOENN_21_CHAIN_FLAGS + 11) // Brendan's call once the doll is yours
#define VAR_HOENN_CHAIN_BLUE           (HOENN_21_LANE_B_VARS + 8)
#define VAR_HOENN_CHAIN_BLUE_WEEKEND   (HOENN_21_LANE_B_VARS + 9)
#define HOENN_CHAIN_BLUE  2
#define HOENN_CHAIN_DONE  4 // every chain has four steps
// 2.3 P9: more weekend chains. The 2.1 chain block is full, so 2.3's chains take a
// block of the 2.1 shared flags (+0x10-0x1F, four per chain) and the 2.1 shared vars
// (+0-7, two per chain): room for four chains. Not 2.1's spare blocks, which 2.2 owns.
#define HOENN_23_CHAIN_FLAGS           (HOENN_21_FLAGS_SHARED + 0x10) // 16 flags: +0x10-0x1F
#define HOENN_23_CHAIN_VARS            (HOENN_21_VARS_SHARED + 0)      // 8 vars: +0-7
// Whitney (2.3 P9a): MOOMOO FARM → the BARN → the RADIO TOWER → MOOMOO FARM, a MILTANK DOLL.
#define FLAG_HOENN_CHAIN_WHITNEY_BARN  (HOENN_23_CHAIN_FLAGS + 0) // hides Whitney in ROUTE 39's BARN
#define FLAG_HOENN_CHAIN_WHITNEY_RADIO (HOENN_23_CHAIN_FLAGS + 1) // hides Whitney at the RADIO TOWER 1F
#define FLAG_HOENN_CALL_WHITNEY_CHAIN  (HOENN_23_CHAIN_FLAGS + 3) // May's call once the doll is yours
#define VAR_HOENN_CHAIN_WHITNEY        (HOENN_23_CHAIN_VARS + 0)
#define VAR_HOENN_CHAIN_WHITNEY_WEEKEND (HOENN_23_CHAIN_VARS + 1)
#define HOENN_CHAIN_WHITNEY 3
// Morty (2.3 P9b): the THEATER → the BURNED TOWER → the dance teacher's house → the THEATER, a GENGAR DOLL.
#define FLAG_HOENN_CHAIN_MORTY_TOWER   (HOENN_23_CHAIN_FLAGS + 4) // hides Morty in the BURNED TOWER 1F
#define FLAG_HOENN_CHAIN_MORTY_DANCE   (HOENN_23_CHAIN_FLAGS + 5) // hides Morty at the dance teacher's house
#define FLAG_HOENN_CALL_MORTY_CHAIN    (HOENN_23_CHAIN_FLAGS + 7) // Brendan's call once the doll is yours
#define VAR_HOENN_CHAIN_MORTY          (HOENN_23_CHAIN_VARS + 2)
#define VAR_HOENN_CHAIN_MORTY_WEEKEND  (HOENN_23_CHAIN_VARS + 3)
#define HOENN_CHAIN_MORTY 4
// Sabrina (2.3 P9c): the SOUL HOUSE → LAVENDER's RADIO TOWER → SAFFRON's train station → the SOUL HOUSE, an ABRA DOLL.
#define FLAG_HOENN_CHAIN_SABRINA_RADIO   (HOENN_23_CHAIN_FLAGS + 8)  // hides Sabrina at LAVENDER's RADIO TOWER 1F
#define FLAG_HOENN_CHAIN_SABRINA_STATION (HOENN_23_CHAIN_FLAGS + 9)  // hides Sabrina at SAFFRON's MAGNET TRAIN station
#define FLAG_HOENN_CALL_SABRINA_CHAIN    (HOENN_23_CHAIN_FLAGS + 11) // May's call once the doll is yours
#define VAR_HOENN_CHAIN_SABRINA          (HOENN_23_CHAIN_VARS + 4)
#define VAR_HOENN_CHAIN_SABRINA_WEEKEND  (HOENN_23_CHAIN_VARS + 5)
#define HOENN_CHAIN_SABRINA 5
// Juan (2.3 P9d): the CONTEST LOBBY → the LILYCOVE MUSEUM 2F → SOOTOPOLIS's GYM island → the LOBBY, a LUVDISC DOLL.
#define FLAG_HOENN_CHAIN_JUAN_MUSEUM     (HOENN_23_CHAIN_FLAGS + 12) // hides Juan at the LILYCOVE MUSEUM 2F
#define FLAG_HOENN_CHAIN_JUAN_ISLAND     (HOENN_23_CHAIN_FLAGS + 13) // hides Juan on SOOTOPOLIS's GYM island
#define FLAG_HOENN_CALL_JUAN_CHAIN       (HOENN_23_CHAIN_FLAGS + 15) // May's call once the doll is yours
#define VAR_HOENN_CHAIN_JUAN             (HOENN_23_CHAIN_VARS + 6)
#define VAR_HOENN_CHAIN_JUAN_WEEKEND     (HOENN_23_CHAIN_VARS + 7)
#define HOENN_CHAIN_JUAN 6
// 2.1-30: RYAN at the BATTLE FRONTIER (src/hoenn_ryan.c; THE LIBRARIAN left in 2.1-36c).
#define FLAG_HOENN_RYAN_MET          (HOENN_21_LANE_B_FLAGS + 0x55) // the first meeting is done
#define FLAG_HOENN_CALL_RYAN         (HOENN_21_LANE_B_FLAGS + 0x56) // May's call: BRENDAN saw you meet him
// One per lobby, set = RYAN hidden there (HoennUpdateRyan, every map load).
#define FLAG_HOENN_RYAN_HIDE_TOWER   (HOENN_21_LANE_B_FLAGS + 0x57)
#define FLAG_HOENN_RYAN_HIDE_DOME    (HOENN_21_LANE_B_FLAGS + 0x58)
#define FLAG_HOENN_RYAN_HIDE_PALACE  (HOENN_21_LANE_B_FLAGS + 0x59)
#define FLAG_HOENN_RYAN_HIDE_ARENA   (HOENN_21_LANE_B_FLAGS + 0x5A)
#define FLAG_HOENN_RYAN_HIDE_FACTORY (HOENN_21_LANE_B_FLAGS + 0x5B)
#define FLAG_HOENN_RYAN_HIDE_PIKE    (HOENN_21_LANE_B_FLAGS + 0x5C)
#define FLAG_HOENN_RYAN_HIDE_PYRAMID (HOENN_21_LANE_B_FLAGS + 0x5D)
// (HOENN_21_LANE_B_DAILY + 0) is free again since 2.1-36c (it was RYAN's run of the day).
// 2.3 P4 step 2: the doorless buildings' once-a-day gifts (data/hoenn/buildings.json). +0 stays free.
#define FLAG_HOENN_DAILY_BERRY_FARMER  (HOENN_21_LANE_B_DAILY + 1)    // CERULEAN's berry farmer gave today's berry
#define FLAG_HOENN_DAILY_HERBALIST     (HOENN_21_LANE_B_DAILY + 2)    // VIRIDIAN's herbalist gave today's herb
#define FLAG_HOENN_DAILY_SHELL_HOUSE   (HOENN_21_LANE_B_DAILY + 3)    // CIANWOOD's shell collector gave today's find
#define VAR_HOENN_RYAN_TURN          (HOENN_21_LANE_B_VARS + 10)    // rants said (they take turns)
// (HOENN_21_LANE_B_VARS + 11) is free again since 2.1-36c (THE LIBRARIAN's phrase); +12 and +13 are 2.3 P17's cruise vars.
// 2.3 P6: festival days (src/hoenn_festivals.c). Shared flags +0x0A-0x0F and +0x38-0x3B,
// 2.1 lane B weekly +0/+1 (other 2.3 parts took shared +0x08/0x09, +0x10-0x37).
#define FLAG_HOENN_FESTIVAL_HIDE_MARKET   (HOENN_21_FLAGS_SHARED + 0x0A) // set = GOLDENROD's market is packed away (every map load)
#define FLAG_HOENN_FESTIVAL_HIDE_DANCE    (HOENN_21_FLAGS_SHARED + 0x0B) // set = no dance outside ECRUTEAK's theater
#define FLAG_HOENN_FESTIVAL_HIDE_LANTERNS (HOENN_21_FLAGS_SHARED + 0x0C) // set = no lantern night on MT. PYRE
#define FLAG_HOENN_FESTIVAL_HIDE_FISH     (HOENN_21_FLAGS_SHARED + 0x0D) // set = no fish market in SLATEPORT
#define FLAG_HOENN_CALL_FESTIVALS         (HOENN_21_FLAGS_SHARED + 0x0E) // Brendan's call about the Hoenn festivals rang
#define FLAG_HOENN_FESTIVAL_AWAY_DANCE    (HOENN_21_FLAGS_SHARED + 0x0F) // set = ECRUTEAK's lass and her EEVEE make room for the dance
#define FLAG_HOENN_FESTIVAL_SEEN_MARKET   (HOENN_21_FLAGS_SHARED + 0x38) // talked to the merchant (journal found)
#define FLAG_HOENN_FESTIVAL_SEEN_DANCE    (HOENN_21_FLAGS_SHARED + 0x39) // talked to the lead dancer
#define FLAG_HOENN_FESTIVAL_SEEN_LANTERNS (HOENN_21_FLAGS_SHARED + 0x3A) // talked to the lantern keeper
#define FLAG_HOENN_FESTIVAL_SEEN_FISH     (HOENN_21_FLAGS_SHARED + 0x3B) // talked to the fishmonger
#define FLAG_HOENN_WEEKLY_FESTIVAL_DANCE  (HOENN_21_LANE_B_WEEKLY + 0)   // the dance warmed your lead Pokémon this week
#define FLAG_HOENN_WEEKLY_FESTIVAL_LANTERN (HOENN_21_LANE_B_WEEKLY + 1)  // the keeper gave this week's lantern gift
#define HOENN_FESTIVAL_MARKET   0 // VAR_0x8004 for the festival specials
#define HOENN_FESTIVAL_DANCE    1
#define HOENN_FESTIVAL_LANTERNS 2
#define HOENN_FESTIVAL_FISH     3
#define HOENN_FESTIVAL_COUNT    4

// 2.3 P11: OFFICER JENNY's city cases (src/hoenn_jenny.c explains them; design in
// hoenn-docs/2.3-jenny.md). 2.1 lane A flags +0x40-0x4F and vars +0x0C-0x0F: lane A's
// 2.1 parts stopped at flags +0x2E and vars +0x0B, and hoenn-2.2 owns lane A flags
// +0x80 on and vars +0x10 on (HOENN_22_LANE_A_*), so this block clashes with neither.
#define HOENN_23_JENNY_FLAGS             (HOENN_21_LANE_A_FLAGS + 0x40) // 16 flags: +0x40-0x4F
#define FLAG_HOENN_JENNY_HIDE_JOHTO      (HOENN_23_JENNY_FLAGS + 0)  // set = no JOHTO JENNY on this map (every map load)
#define FLAG_HOENN_JENNY_HIDE_KANTO      (HOENN_23_JENNY_FLAGS + 1)
#define FLAG_HOENN_JENNY_HIDE_HOENN      (HOENN_23_JENNY_FLAGS + 2)
#define FLAG_HOENN_JENNY_LEAD_JOHTO      (HOENN_23_JENNY_FLAGS + 3)  // set = no JOHTO case lead on this map (every map load)
#define FLAG_HOENN_JENNY_LEAD_KANTO      (HOENN_23_JENNY_FLAGS + 4)
#define FLAG_HOENN_JENNY_LEAD_HOENN      (HOENN_23_JENNY_FLAGS + 5)
#define FLAG_HOENN_JENNY_GOT_DOLL        (HOENN_23_JENNY_FLAGS + 6)  // the first region finished: the GROWLITHE DOLL
#define FLAG_HOENN_JENNY_GOT_SECOND      (HOENN_23_JENNY_FLAGS + 7)  // the second: a FIRE STONE
#define FLAG_HOENN_JENNY_GOT_THIRD       (HOENN_23_JENNY_FLAGS + 8)  // the third: the sisters' thank-you
// Story NPCs' one-time lines about a solved case (jenny_cases.json "mentions").
#define FLAG_HOENN_JENNY_TOLD_SENTRET     (HOENN_23_JENNY_FLAGS + 9)  // PROF. ELM
#define FLAG_HOENN_JENNY_TOLD_TAILS       (HOENN_23_JENNY_FLAGS + 10) // KURT
#define FLAG_HOENN_JENNY_TOLD_MEDICINE    (HOENN_23_JENNY_FLAGS + 11) // the CIANWOOD pharmacist
#define FLAG_HOENN_JENNY_TOLD_UNDERGROUND (HOENN_23_JENNY_FLAGS + 12) // the RADIO TOWER DIRECTOR
#define FLAG_HOENN_JENNY_TOLD_ICE_THIEF   (HOENN_23_JENNY_FLAGS + 13) // CLAIR
#define FLAG_HOENN_JENNY_HIDE_STANDOFF    (HOENN_23_JENNY_FLAGS + 14) // clear while ROCKET holds GOLDENROD: JENNY + ARCANINE vs a grunt
// (+0x0F spare)
// P11c: HOENN's story NPCs' lines (the JENNY block above is full). 2.1 lane A flags +0x50-0x5F,
// free on hoenn and hoenn-2.2 (which starts at +0x80); +0x55-0x5F are KANTO's (P11b, below).
#define HOENN_23_JENNY_MENTION_FLAGS      (HOENN_21_LANE_A_FLAGS + 0x50) // 5 flags: +0x50-0x54
#define FLAG_HOENN_JENNY_TOLD_ZIGZAGOON   (HOENN_23_JENNY_MENTION_FLAGS + 0) // PROF. BIRCH
#define FLAG_HOENN_JENNY_TOLD_SANDCASTLES (HOENN_23_JENNY_MENTION_FLAGS + 1) // BRAWLY
#define FLAG_HOENN_JENNY_TOLD_SHOPLIFTER  (HOENN_23_JENNY_MENTION_FLAGS + 2) // WATTSON
#define FLAG_HOENN_JENNY_TOLD_BAD_LUCK    (HOENN_23_JENNY_MENTION_FLAGS + 3) // WINONA
#define FLAG_HOENN_JENNY_TOLD_SNORING     (HOENN_23_JENNY_MENTION_FLAGS + 4) // the PACIFIDLOG girl
// 2.3 P11b: KANTO's cases. 2.1 lane A flags +0x55-0x5F, after HOENN's five (exactly 11).
#define HOENN_23_JENNY_KANTO_FLAGS        (HOENN_21_LANE_A_FLAGS + 0x55) // 11 flags: +0x55-0x5F
#define FLAG_HOENN_JENNY_TOLD_SQUIRTLE    (HOENN_23_JENNY_KANTO_FLAGS + 0)  // LT. SURGE
#define FLAG_HOENN_JENNY_TOLD_LOOKOUT     (HOENN_23_JENNY_KANTO_FLAGS + 1)  // the POWER PLANT manager
#define FLAG_HOENN_JENNY_TOLD_LOOKOUT_2   (HOENN_23_JENNY_KANTO_FLAGS + 2)  // MISTY
#define FLAG_HOENN_JENNY_TOLD_BACK_ROOM   (HOENN_23_JENNY_KANTO_FLAGS + 3)  // ERIKA
#define FLAG_HOENN_JENNY_TOLD_SHADOWS     (HOENN_23_JENNY_KANTO_FLAGS + 4)  // MR. FUJI
#define FLAG_HOENN_JENNY_TOLD_GAUNTLET    (HOENN_23_JENNY_KANTO_FLAGS + 5)  // BLUE
#define FLAG_HOENN_JENNY_GAUNTLET_WON     (HOENN_23_JENNY_KANTO_FLAGS + 6)  // VIRIDIAN's gauntlet won (the last case's lead)
// The gauntlet's objects in VIRIDIAN (hand-placed, LOCALID_HOENN_GAUNTLET_*): set on every
// map load (HoennUpdateJenny); the scene clears one group at a time and addobjects it.
#define FLAG_HOENN_JENNY_HIDE_GAUNTLET_1  (HOENN_23_JENNY_KANTO_FLAGS + 7)  // the grunt pair
#define FLAG_HOENN_JENNY_HIDE_GAUNTLET_2  (HOENN_23_JENNY_KANTO_FLAGS + 8)  // the single grunt
#define FLAG_HOENN_JENNY_HIDE_GAUNTLET_3  (HOENN_23_JENNY_KANTO_FLAGS + 9)  // PROTON and PETREL
#define FLAG_HOENN_JENNY_HIDE_GAUNTLET_4  (HOENN_23_JENNY_KANTO_FLAGS + 10) // ARCHER, ARIANA, her ARBOK and JENNY's ARCANINE
// (block full)
#define VAR_HOENN_JENNY_JOHTO            (HOENN_21_LANE_A_VARS + 0x0C) // cases solved * 4 + step (HOENN_JENNY_STEP_*)
#define VAR_HOENN_JENNY_KANTO            (HOENN_21_LANE_A_VARS + 0x0D)
#define VAR_HOENN_JENNY_HOENN            (HOENN_21_LANE_A_VARS + 0x0E)
#define VAR_HOENN_JENNY_CALLS            (HOENN_21_LANE_A_VARS + 0x0F) // move-on calls rung: 4 bits per region (JOHTO in bits 0-3)
// Regions (VAR_0x8004 for the JENNY specials), in data/hoenn/jenny_cases.json's order.
#define HOENN_JENNY_JOHTO   0
#define HOENN_JENNY_KANTO   1
#define HOENN_JENNY_HOENN   2
#define HOENN_JENNY_REGIONS 3
// The step part of a region's tracker (var % 4).
#define HOENN_JENNY_STEP_NEW     0 // not briefed yet
#define HOENN_JENNY_STEP_BRIEFED 1 // the lead is out
#define HOENN_JENNY_STEP_LEAD    2 // the lead is done: report back
#define HOENN_JENNY_STEPS        4
// specialvar VAR_RESULT, HoennJennyState: what talking to her does now.
#define HOENN_JENNY_WAIT        0 // the story hasn't reached her case (its gate)
#define HOENN_JENNY_BRIEF       1 // she explains the case
#define HOENN_JENNY_BRIEF_DONE  2 // she explains it, and an "event" lead is already done
#define HOENN_JENNY_REMIND      3 // the lead is out
#define HOENN_JENNY_REPORT      4 // the lead is done
#define HOENN_JENNY_DONE        5 // every case of the region is solved
// callnative HoennSeek_JennyText, .byte HOENN_JENNY_TEXT_*: the current case's text in data[0].
#define HOENN_JENNY_TEXT_WAIT     0
#define HOENN_JENNY_TEXT_BRIEF    1
#define HOENN_JENNY_TEXT_REMIND   2
#define HOENN_JENNY_TEXT_REPORT   3
#define HOENN_JENNY_TEXT_MOVE     4 // after the report: where she's off to (the region's last case: her thanks)
#define HOENN_JENNY_TEXT_DONE     5 // the region's line once every case is solved
#define HOENN_JENNY_TEXT_ALREADY  6 // BRIEF_DONE: "you already did it?"
#define HOENN_JENNY_TEXT_CALL     7 // the move-on call, from her new city (the case she's on now)

// 2.3 P17: the S.S. TIDAL's weekend cruise between LILYCOVE and OLIVINE
// (src/hoenn_cruise.c explains it). Lane B's free flags +0x60 on, and two of its
// free vars (+12, +13; +11 stays free).
#define HOENN_23_CRUISE_FLAGS              (HOENN_21_LANE_B_FLAGS + 0x60) // 16 flags: +0x60-0x6F
#define FLAG_HOENN_CRUISE_HIDE_DOCKED      (HOENN_23_CRUISE_FLAGS + 0)  // set = no S.S. TIDAL or steward at OLIVINE's pier (weekdays; every map load)
#define FLAG_HOENN_CRUISE_TAKEN            (HOENN_23_CRUISE_FLAGS + 1)  // finished a cruise (the journal's found)
#define FLAG_HOENN_CALL_CRUISE             (HOENN_23_CRUISE_FLAGS + 2)  // May's call about the cruise rang
#define FLAG_HOENN_CRUISE_AWAY_BRIDGETTE   (HOENN_23_CRUISE_FLAGS + 3)  // set = she's on the cruise this weekend, not on ROUTE 111 (every map load)
#define FLAG_HOENN_CRUISE_AWAY_AIDAN       (HOENN_23_CRUISE_FLAGS + 4)
#define FLAG_HOENN_CRUISE_AWAY_BROCK       (HOENN_23_CRUISE_FLAGS + 5)
#define FLAG_HOENN_CRUISE_HIDE_BRIDGETTE   (HOENN_23_CRUISE_FLAGS + 6)  // set = she isn't aboard (every map load)
#define FLAG_HOENN_CRUISE_HIDE_AIDAN       (HOENN_23_CRUISE_FLAGS + 7)
#define FLAG_HOENN_CRUISE_HIDE_BROCK       (HOENN_23_CRUISE_FLAGS + 8)
#define FLAG_HOENN_CRUISE_ANNOUNCED        (HOENN_23_CRUISE_FLAGS + 9)  // the corridor's welcome chime has played this trip
#define VAR_HOENN_CRUISE_SCENE             (HOENN_21_LANE_B_VARS + 12) // watching the voyage: trip << 4 | shot + 1 (0 = no scene)
#define VAR_HOENN_CRUISE_TRIP              (HOENN_21_LANE_B_VARS + 13) // aboard to relax: HOENN_CRUISE_TO_* (| HOENN_CRUISE_ARRIVED after the nap; 0 = not aboard)
// Trips (VAR_0x8004 for HoennCruiseBegin, the low bits of VAR_HOENN_CRUISE_TRIP).
#define HOENN_CRUISE_TO_OLIVINE    1
#define HOENN_CRUISE_TO_LILYCOVE   2
#define HOENN_CRUISE_ARRIVED       0x10
// The voyage's shots (VAR_0x8007 after HoennCruiseShotSetup).
#define HOENN_CRUISE_SHOT_PASS     0 // the ship sails across the screen, then the next shot
#define HOENN_CRUISE_SHOT_ARRIVE   1 // the ship sails in to the pier and stops: the trip ends here
#define HOENN_CRUISE_SHOT_HARBOR   2 // LILYCOVE's harbor: the ship is already in, the trip ends here

#endif // GUARD_CONSTANTS_HOENN_EVENTS_2_1_H
