#ifndef GUARD_CONSTANTS_HOENN_PHONE_H
#define GUARD_CONSTANTS_HOENN_PHONE_H

// Hoenn & Seek (part 16d): event calls (src/hoenn_phone.c, data/scripts/hoenn_phone.inc).
#define HOENN_CALL_NONE    0
#define HOENN_CALL_BADGE1  1 // May: first Hoenn badge (Norman heard from the League)
#define HOENN_CALL_BADGE4  2 // Brendan: four badges; hints at Magma's station
#define HOENN_CALL_BADGE8  3 // May: eight badges; they're nearly done in Kanto
#define HOENN_CALL_ELM     4 // Elm: after Brendan & May, one of Birch's Johto starters got loose (2.0 part 15a)
#define HOENN_CALL_TEAMS   5 // Brendan: after the Maxie + Archie double
#define HOENN_CALL_RED     6 // May: after you beat Red
#define HOENN_CALL_CONTEST 7 // May: after your first contest win (part 17)
#define HOENN_CALL_BASE    8 // Brendan: after you make a secret base (part 18)
#define HOENN_CALL_SITES   9 // May: your base is at a reopened legendary site (2.0 part 12)
#define HOENN_CALL_JK_BASE 10 // Brendan: your base is in Johto or Kanto (2.0 part 13a)
#define HOENN_CALL_STRAIT  11 // May: you surfed the Tidal Strait into Hoenn (2.0 part 14)
#define HOENN_CALL_STARTER_FOUND 12 // Brendan: Birch's runaway Johto starter is with you (2.0 part 15a)
#define HOENN_CALL_KANTO_STARTER 13 // May: a Kanto starter from the 2.0 events chose you (2.0 part 16)
#define HOENN_CALL_POND   14 // Brendan: you saw the Swampert family dive on Route 102 (2.0 part 18)
#define HOENN_CALL_RALTS  15 // Wally: the Ralts on Route 102 chose you (2.0 part 18)
#define HOENN_CALL_KIYO   16 // Brendan: you watched Kiyo spar with a Machamp (2.0 part 18)
#define HOENN_CALL_SCIZOR 17 // May: you saw the Scizor at the National Park (2.0 part 18)
#define HOENN_CALL_GENGAR 18 // Brendan: a Gengar jumped out of your shadow in Lavender (2.0 part 19)
#define HOENN_CALL_PROPHECY 19 // May: the Slowking sage taught you its whole prophecy (2.0 part 19)
#define HOENN_CALL_MUNCHLAX 20 // Brendan: the Route 113 Munchlax woke up for you (2.0 part 20)
#define HOENN_CALL_SLAKING  21 // May: you caught the Slaking in Petalburg Woods (2.0 part 20)
#define HOENN_CALL_TROPIUS  22 // Brendan: you met the orchard Tropius on Route 119 (2.0 part 21)
#define HOENN_CALL_FEEBAS   23 // May: you fished the mirror pool Feebas (2.0 part 21)
#define HOENN_CALL_FEUD   24 // Brendan: you broke up Route 114's Zangoose vs. Seviper fight (2.0 part 21)
#define HOENN_CALL_ABSOL  25 // May: you saw Absol on Route 120's ridge (2.0 part 22a)
#define HOENN_CALL_WAILORD 26 // Brendan: you woke the Wailord in Route 131's strait (2.0 part 22b)
#define HOENN_CALL_CHIMECHO 27 // May: you found the Mt. Pyre chimes (2.0 part 22b)
#define HOENN_CALL_CHORUS 28 // May: you watched the Altaria chorus above Meteor Falls (2.0 part 23)
#define HOENN_CALL_BAGON 29 // Brendan: you met Bagon on its Meteor Falls ledge (2.0 part 23)
#define HOENN_CALL_METAGROSS 30 // Brendan: you saw two Metang fuse in Steven's cave (2.0 part 23)
#define HOENN_CALL_SINGING_SAND 31
#define HOENN_CALL_FLYGON 32 // May: you caught the Mirage Tower Flygon (2.0 part 24b)
#define HOENN_CALL_TRENCH 33 // Brendan: you followed the Chinchou lights into the Route 124 trench (2.0 part 25a)
#define HOENN_CALL_TRENCH_DOOR 34 // May: the trench's three guardians are caught and its door is open (2.0 part 25b)
#define HOENN_CALL_ICE_GLALIE 35 // Brendan: you met the Glalie in Shoal Cave's ice chamber (2.0 part 26a)
#define HOENN_CALL_FROST_FEATHER 36 // May: you found Articuno's feather behind the Froslass (2.0 part 26b)

// ---- Two builder lanes (since Nov 27, hoenn-docs/lanes/README.md) ----
// New event calls take an ID from their lane's range and go in that lane's
// section. Lane A's due checks are in src/hoenn_lane_a.c, lane B's in
// src/hoenn_lane_b.c; their switch cases in data/scripts/hoenn_lane_a/b.inc.
// Lane A: 37-69 (27a, started before the split, also takes its IDs from here).
#define HOENN_CALL_LANE_A_FIRST 37
#define HOENN_CALL_LANE_A_LAST  69
#define HOENN_CALL_CIPHER 37 // Brendan: the Ruins of Alph lab phoned Birch about a braille wall (2.0 part 27a)
#define HOENN_CALL_CIPHER_FRAGMENT 38 // May: the Ruins lab phoned Birch about a tablet fragment (2.0 part 27b)
#define HOENN_CALL_SNEASEL 39 // Brendan: Clair's gym report says the Ice Path thief was caught (2.0 part 31a; 38 is 27b's)
#define HOENN_CALL_CIPHER_SANCTUM 42 // Brendan: the Ruins lab phoned Birch about the sanctum (2.0 part 28; 39-41 are 31a, 32, 35b)
#define HOENN_CALL_AMPHAROS 40 // May: Jasmine told the LEAGUE the second light went out (2.0 part 32; 27b is 38, 31a 39)
#define HOENN_CALL_RAINBOW 41 // Brendan: the League heard of a rainbow over Ecruteak at dawn (2.0 part 35b; 38-40 are 27b, 31a, 32)
#define HOENN_CALL_LUGIA 46 // Brendan: Bill heard the Whirl Islands' sea went still (2.0 part 34b; 41-45 are 35b, 28 and 37)
#define HOENN_CALL_WISHES 43 // May: the Space Center phoned Birch about three wishes (2.0 part 37)
#define HOENN_CALL_DEOXYS 44 // Brendan: Birch heard the Space Center gave you the AURORA TICKET (2.0 part 37)
#define HOENN_CALL_REGIS 45 // May: Steven phoned Birch about the Sinjoh doors (2.0 part 37)
// (lane A's calls go here)

// Lane B: 70-99.
#define HOENN_CALL_LANE_B_FIRST 70
#define HOENN_CALL_LANE_B_LAST  99
// (lane B's calls go here, at the end of the file)
#define HOENN_CALL_MOON_HOLLOW  70 // Brendan: the beekeeper's letter about the moon hollow (part 31b)
#define HOENN_CALL_BIRDS        71 // May: a feather called a legendary bird down (part 34a)
#define HOENN_CALL_TUNNELS      72 // Brendan: you caught Rock Tunnel's crystal Onix (part 29)
#define HOENN_CALL_KANGASKHAN   73 // May: you brought the Safari's lost Kangaskhan baby home (part 30a)
#define HOENN_CALL_STAMPEDE     74 // Brendan: you caught the Safari stampede's lead bull (part 30b)
#define HOENN_CALL_TITANS       75 // Brendan: you caught Kyogre or Groudon (part 36)
#define HOENN_CALL_RAYQUAZA     76 // May: you caught Rayquaza (part 36)
#define HOENN_CALL_MEWTWO       77 // Brendan: you caught Mewtwo (part 35a)
#define HOENN_CALL_MEW          78 // May: your OLD SEA MAP is whole (part 35a)

// ---- Hoenn & Seek 2.1 (hoenn-docs/lanes/2.1-lanes.md) ----
#define HOENN_CALL_21_LANE_A_FIRST 100
#define HOENN_CALL_21_LANE_A_LAST  129
// (2.1 lane A's calls)
#define HOENN_CALL_JOURNAL_JOHTO 100 // 2.1-06: Elm, the JOHTO page is all found
#define HOENN_CALL_JOURNAL_KANTO 101 // Oak, KANTO
#define HOENN_CALL_JOURNAL_HOENN 102 // Birch, HOENN
#define HOENN_CALL_NEIGHBOR_BADGE2    103 // 2.1-15: ETHAN or LYRA, every other Johto badge: second (36c: not rung)
#define HOENN_CALL_NEIGHBOR_BADGE4    104 // fourth
#define HOENN_CALL_NEIGHBOR_BADGE6    105 // sixth (36c: not rung)
#define HOENN_CALL_NEIGHBOR_BADGE8    106 // eighth (36c: not rung)
#define HOENN_CALL_NEIGHBOR_CHAMPION  107 // Johto champion (they're off to help PROF. OAK)
#define HOENN_CALL_NEIGHBOR_KANTO2    108 // every other Kanto badge: second
#define HOENN_CALL_NEIGHBOR_KANTO4    109 // fourth (36c: not rung)
#define HOENN_CALL_NEIGHBOR_KANTO6    110 // sixth (PROF. OAK asks them to stay)
#define HOENN_CALL_NEIGHBOR_WALLACE   111 // Wallace beaten (their only Hoenn call; at 8 Kanto badges there's
                                          // no call: they decide to stay with OAK in a lab scene, 2.1-16)
#define HOENN_CALL_DAN                112 // 2.1-31: Brendan heard DAN's radio show in PEWTER and that you listen at the museum
#define HOENN_CALL_MEDIUMS            113 // ETHAN or LYRA: SERA in SAFFRON moves training between stats, and the leaders trained up (Nov 29)
#define HOENN_CALL_MAVIS              114 // ETHAN or LYRA: MAVIS in FALLARBOR teaches egg and event moves (Nov 29)
// 115 was 2.3 P2a's ETHAN or LYRA base call, replaced by their ILEX FOREST scene (hoenn_bases_23.inc)

#define HOENN_CALL_21_LANE_B_FIRST 130
#define HOENN_CALL_21_LANE_B_LAST  159
#define HOENN_CALL_WEEKENDS (HOENN_CALL_21_LANE_B_FIRST + 0) // 2.1-18: May, the leaders' weekends
#define HOENN_CALL_BROCK_CHAIN (HOENN_CALL_21_LANE_B_FIRST + 1) // 2.1-21: Brendan, Brock's ONIX DOLL
#define HOENN_CALL_MISTY_CHAIN (HOENN_CALL_21_LANE_B_FIRST + 2) // 2.1-22: May, Misty's water show
#define HOENN_CALL_BLUE_CHAIN  (HOENN_CALL_21_LANE_B_FIRST + 3) // 2.1-23: Brendan, Blue went home
#define HOENN_CALL_RYAN        (HOENN_CALL_21_LANE_B_FIRST + 4) // 2.1-30: May, you were on RYAN's broadcast
#define HOENN_CALL_WHITNEY_CHAIN (HOENN_CALL_21_LANE_B_FIRST + 5) // 2.3 P9a: May heard WHITNEY on the radio
#define HOENN_CALL_MORTY_CHAIN (HOENN_CALL_21_LANE_B_FIRST + 6) // 2.3 P9b: Brendan heard about MORTY's dance
#define HOENN_CALL_SABRINA_CHAIN (HOENN_CALL_21_LANE_B_FIRST + 7) // 2.3 P9c: May heard SABRINA's letter story
#define HOENN_CALL_JUAN_CHAIN (HOENN_CALL_21_LANE_B_FIRST + 8) // 2.3 P9d: May was in JUAN's audience
#define HOENN_CALL_FESTIVALS   (HOENN_CALL_21_LANE_B_FIRST + 9) // 2.3 P6: Brendan, Hoenn's festival days (+5..+8 are 2.3 P9's chains)
#define HOENN_CALL_JENNY       (HOENN_CALL_21_LANE_B_FIRST + 10) // 2.3 P11: OFFICER JENNY calls from her new city (all three sisters)
#define HOENN_CALL_CRUISE      (HOENN_CALL_21_LANE_B_FIRST + 11) // 2.3 P17: May, the S.S. TIDAL sails weekend cruises to JOHTO

// ---- Hoenn & Seek 2.2, Pangea (hoenn-docs/lanes/2.2-lanes.md) ----
#define HOENN_CALL_22_LANE_A_FIRST 160
#define HOENN_CALL_22_LANE_A_LAST  179
#define HOENN_CALL_PANGEA_ELM (HOENN_CALL_22_LANE_A_FIRST + 0) // 2.2-11: ELM, KURT felt the ILEX shrine stir (all five unlock conditions)
#define HOENN_CALL_PANGEA_MAY (HOENN_CALL_22_LANE_A_FIRST + 1) // 2.2-30, retired in 2.2-39 (ETHAN/LYRA find you at the shrine instead). Don't reuse.

#define HOENN_CALL_22_LANE_B_FIRST 180
#define HOENN_CALL_22_LANE_B_LAST  199
// (2.2 lane B's calls)

#endif // GUARD_CONSTANTS_HOENN_PHONE_H
