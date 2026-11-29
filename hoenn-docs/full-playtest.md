# Full start-to-finish playtest (Nov 29, 2026)

Aidan asked for a true playtest of the whole game, start to finish, with the **level cap on** (cheats like engineered Pokémon are fine), and a hard look at **visuals**: object, NPC, item and trainer placement (nothing on cliff sides, rock faces, walls or odd tiles), text boxes, sprites, palettes, maps and transitions. "The more things you bring up the better."

This file is the running log, so another account can pick it up if this one runs out of usage. RYAN's dialogue is being rewritten by Aidan: RYAN issues are reported here but his scripts are not changed.

- **Branch:** `claude/project-thread-bh4mxv`, based on PR #167's branch (the 2.1 playtest fixes), so the journal and POKéGEAR fixes are in the ROM tested here.
- **Scripts:** `tools/hoenn/emu/playtest_full/` (README there). Screenshots: `/mnt/project-files/hoenn-2.1/full-playtest/`.
- **Settings:** new game, CUSTOM mode (HnS's recommended rules kept), **LEVEL CAP: NORMAL**, player GOLD, starter CYNDAQUIL.

## Status / resume point
| Chunk | State |
|---|---|
| Static placement audit (every object on every map) | done, see section 1 |
| Intro → New Bark → starter | done |
| Johto 8 badges, E4, Lance | done (section 2, "Johto at the cap") |
| Kanto 8 badges, E4 rematch (Kanto champion) | done |
| Oak's ticket → ferry → Birch | done |
| Hoenn 8 badges, E4, Wallace, Brendan & May | done |
| Red, credits | done |
| Friends, Silver | done |
| Write-up, patch, PR | done |
| EV pass for the strong trainers + SERA/SOLA + re-test (section 4) | done |
| Hoenn (2.0) | not started |
| 2.1 content, post-game | not started |

## 1. Placement audit (static, every map)
`placement_audit.py` reads every object's tile from the layout (collision, elevation, behavior) and flags objects on blocked tiles, ledges, water, warps, or stacked on one tile. `render_spots.py` draws each flagged spot so it can be judged by eye.

### 1a. Hoenn overworld Pokémon on cliff faces, ridges and treetops (fixed)
Of the 372 generated scenery Pokémon (part 20a), about 100 stood on tiles no Pokémon should: **cliff and rock faces** (Ever Grande's Altaria and Roselia on the waterfall cliffs, Fallarbor's Spinda and Skarmory on the north cliff, Granite Cave's Aggron/Lairon/Hariyama on ridge walls, Desert Underpass's Ditto on ridges, Lavaridge's Slugma on the cliff corner), **treetops** (Jagged Pass Camerupt/Machoke/Grumpig, Petalburg Woods, Routes 102–104 and 117–121), **tree trunks** (Fortree's Swablu), and **lone sea rocks** for land Pokémon (Route 104 Mightyena). The generator's rules (out of reach, no top-layer graphics, no reachable tile two below) let these through because a cliff face or tree is "out of reach" too.

**Fix (`tools/hoenn/gen_hoenn_ow_mons.py`):** a land Pokémon now also needs a *ground* tile: a metatile that layouts across the game often let the player walk on (≥10 walkable uses and ≥15% of all its uses), which is what an unreachable cliff top or fenced patch is made of, and never what a cliff face, ridge, trunk or treetop is. Not on a lone sea rock (≥15 of the 25 tiles around must be land). A map that would crowd a screen past the sprite budget drops its last Pokémon (`check_screens` passes). Result: 278 Pokémon on 65 maps (was 372 on 88); every one was checked on a render.

Before/after screenshots (in-game, before ROM vs after ROM, same spot): `fix1_ow_mons_before_after_a.png`, `_b.png` and `fix1_ow_mons_new_spots.png` in the screenshot folder.

**For Aidan:** maps whose only out-of-reach spots were trees or cliffs now have none: **Petalburg Woods (8 before), Route 102 (6), Safari Zone South (6), Fallarbor (3), Petalburg (2), Rusturf Tunnel (2), Dewford, Littleroot, Verdanturf, Meteor Falls B1F 2R, Mt. Pyre 4F and 6F (1 each)**. If you'd like Pokémon there, they would have to stand somewhere you can walk up to (like HnS's town Pokémon), which is a design change.

### 1b. Hand-placed objects to check in the emulator
- Route 40 stranded AMPHAROS (31,32): the tile is between two sea-rock peaks; the script comment says it's meant to stand on the rock. Check at night that it doesn't look like it's standing in the water.
- Lilycove contest lobby receptionists (14–17,1), Celadon 4F decoration clerk (1,13), Mossdeep game corner mind reader (6,2): on blocked tiles behind counters; check they look right.
- Sinjoh Ruins Regi seal rocks (on warp tiles), Route 119 WINONA (elevation 3 on an elevation-4 tile).


### 1c. In-game look at every new or moved object (day)
`objpass.py` warped to all 849 objects that are new or moved since HnS 2.0.6 (681 views, trainer sight off, 12:00) and boxed each one in red. Findings:
- **Fixed: a Pokémon's top half covering a wall or cliff face.** The sprite is two tiles tall, so a mon on a ground tile right under a wall looked stuck to the wall: Crobat on Meteor Falls' and Shoal Cave's north walls, Camerupt among Route 112's cliff stripes, Numel on Lavaridge's cliff edge, Mightyena on Route 120's cliff edge. `gen_hoenn_ow_mons.py` now also needs the tile above to be ground (or open water). 230 Pokémon on 57 maps (was 278 on 65); Lavaridge, Slateport, Route 121, Routes 133–134, Safari Northwest/Southwest and Seafloor Cavern Room 5 lose theirs. Pictures: `fix2_wall_overlap_before_after.png`, `fix2_wall_overlap_new_spots.png`.
- Meteor Falls 1F_1R's upper floor (with the item ball) counts as out of reach for the generator, so its Crobat and Solrock/Lunatone stand where you can walk. They look fine; noted only because scenery mons are meant to be out of reach.
- HnS's own scenery Pokémon peek out of treetops on Routes 13 and 16 (Bellsprout, Doduo): upstream style, left alone.
- Storm flashes on Routes 124–128 turn the screen red and cyan for a frame: Emerald's thunderstorm, not a palette bug.
- Not checked in game: dark caves (Granite Cave B1F/B2F, Victory Road B1F/B2F) need Flash; their objects were checked on offline renders instead and stand on plateau tops.

## 2. The playthrough
### Intro and New Bark Town
- Options: in CUSTOM mode, the LEVEL CAP row offers NORMAL / HARD; the description "Maximum level is based on the next gym's highest P̲K̲M̲N̲ level" reads fine.
- The wall clock prompt after setting the calendar ("The calendar says it's SUNDAY. Change the day?") defaults to **YES**, so mashing A through the bedroom asks for the day a second time. Small: defaulting to NO would be safer. (HnS's own clock flow then opens the clock with "Press the R Button…".)
- Mom, POKéGEAR, Running Shoes, Elm's lab, the childhood friend (2.1-15) waiting by the starter table, CYNDAQUIL: all fine.

### Method for the gyms (from Route 31 on)
The legit run reached Route 31. From there the gyms were played on a test ROM (`ptt.gba`: two debug scripts give a Pokémon with set moves and items, all 31 IVs, or an item) with a team set to **exactly the cap** before each leader, a warp to the tile below the leader, and real battles. The battle bot (`~/emu/smart.py`, copied into `tools/hoenn/emu/playtest_full/` at the end) picks the move that does the most damage by type and skips moves with no PP; it never switches, so a loss means "hard without switching", not "unbeatable".

### Johto at the cap (caps 11 → 45, then 56)
Pictures: `johto_leaders_overworld.png`, `johto_leaders_battles.png`, `johto_hall_of_fame.png`.
- Every leader stands on their rug with their Pokémon (2.1-25), and every badge, TM, badge text and after-battle line showed fine. Whitney's crying scene and the lass's trigger work as in HGSS. Clair sends you to the Dragon's Den (the shrine test itself wasn't replayed; badge 8 was set by hand).
- Exp stops at the cap every time ("gained 0 Exp. Points"); the Exp. Share line still says the rest of the team gained Exp.
- **Difficulty at the cap:** Falkner close (Cyndaquil fainted to Noctowl's Mud-Slap); Whitney won with one Pokémon left; **Morty** (Misdreavus' Perish Song) and **Chuck** (5 Pokémon, Wood Hammer, Ice Punch) each beat a team of plain level-up moves, and fell to TM moves (Psychic, Flamethrower, Thunderbolt); Jasmine and Pryce won with one Pokémon left. Lance and the Elite Four at 56 were easy with TM moves.
- The Hall of Fame, HnS's credits and Elm's call in New Bark after the title screen all ran.
- Note: the jump from cap 45 (seven badges) to 56 (eight) is HnS's table, unchanged.

### Kanto at the cap (caps 60 → 69)
Pictures: `kanto_leaders_overworld.png`, `kanto_leaders_battles.png`.
- All eight leaders stand with their Pokémon (Onix behind Brock, Starmie beside Misty, Blaine has none, as planned). Blaine is in the Seafoam gym.
- **Misty at 62 is the hardest fight so far:** Quagsire (Earthquake) walls Electric leads and her rain team (Lapras, Vaporeon, Milotic, Starmie with Hydro Pump) beat two teams; a third with Grass + Electric coverage won with three Pokémon left. **Blaine at 67** (sun, Magcargo/Torkoal with Recover and Iron Defense) also took three Pokémon from a Water/Ground team, and stalled the first team out of PP. Brock, Surge, Erika, Janine and Sabrina were easy; Blue won with two left. These are HnS's teams; nothing to change, but worth knowing.
- **Elite Four rematch at cap 70** (Kanto champion): Will and Koga easy, but Bruno, Karen and Lance each left one Pokémon standing. The second Hall of Fame and credits ran; FLAG_IS_KANTO_CHAMPION was set.

### Kanto → Hoenn
Picture: `kanto_to_hoenn.png`.
- Oak's lab on the first visit with 8 Kanto badges: LYRA (2.1-16) waits, Oak offers her the field-aide job, she stays, says goodbye; then Oak gives the TIDAL TICKET and names Wallace and Mt. Silver. All lines fit.
- Vermilion's sailor: SLATEPORT CITY is the 6th row of the scrolling menu; the ferry sails, the harbor aide greets you by name with directions, Birch gives MUDKIP (to the PC with a full party, "BOX1") and Brendan's and May's numbers.
- (Setup note: the ship needs the Power Plant story done, `VAR_SSAQUA_STATE` 7 + `FLAG_RETURNED_MACHINE_PART`; poked here because Kanto's story was skipped.)
- HnS's follower drawing: a large lead (Mamoswine) one tile below the player covers most of the player while you face up to talk (Oak, Birch). Upstream behaviour, not changed.
- The Slateport harbor shows a black strip below its bottom row (outside the map) with the exit mat: Emerald's own harbor layout.

### Hoenn at the cap (caps 70 → 78, then 84)
Pictures: `hoenn_leaders_overworld.png`, `hoenn_leaders_battles.png`.
- Prerequisites were poked (`VAR_NEW_MAUVILLE_STATE` 2, `FLAG_HOENN_METEORITE_DELIVERED`, `FLAG_HOENN_WINONA_BACK`), then each leader fought at the cap. All eight stamps, badge texts, TMs and Rare Candies showed fine; Tate & Liza's double works with the shared script.
- **Difficulty:** Roxanne to Juan are easy at the cap. The leaders' aces are the cap or a little below (Wattson's Magnezone 70 at cap 72), so the player is never under-levelled. Tate & Liza (Lv 77 double) took four Pokémon from a bot that doesn't play doubles well.
- **Elite Four and Wallace at 84:** Sidney and Phoebe easy; Glacia and Drake each left one Pokémon standing; Wallace won with four left. Wallace's League badge line ("You already hold JOHTO's and KANTO's titles. Take HOENN's mark, too."), the Hall of Fame room and record, May's call and the return to the lobby all ran.
- **Brendan & May (Lv 85–87 double, Smart AI):** beat a Lv 87 team and a Lv 100 team played by the bot (Speed Boost Blaziken + Leaf Storm Sceptile; the bot can't play doubles). With the foes' HP lowered, the win, both eggs (Treecko, Torchic) and their going-home lines worked.

### Flagged: Brendan & May's double is too difficult (Aidan, Nov 29)
Aidan's call after reading this log: **flag it as too hard; not changed yet.** It comes straight after Wallace, when a player's team sits near the Hoenn cap (84; the cap is lifted once Wallace is beaten). Their six (`TRAINER_BRENDAN_LILYCOVE_MUDKIP` / `TRAINER_MAY_LILYCOVE_MUDKIP` in `data/hoenn/trainer_parties.party`) are Lv 85–87 with 31 IVs, full competitive EVs and natures, Life Orbs / Choice Specs / Scope Lens, Protect, Smart AI and two Full Restores each, in a double. The bot lost with Lv 87 and again with Lv 100 Pokémon. Every other fight in the game is HnS-style (fixed teams, no EVs). Levers when someone tunes it: levels down to the Hoenn cap (82–84), drop the EVs or the held items, one Full Restore each, or Smart AI off.

### Fix 3: Brendan & May stood on the edge of Birch's lab roof
`fix3_brendan_may_before_after.png`. Their Littleroot objects were at (9,11)/(10,11), the row right above the lab's roof, so the tile you talk to them from, (9,12), is the roof's top row: the player is drawn under the roof with only the cap showing. Moved both one tile up to (9,10)/(10,10), open grass between the two houses (no triggers there while `VAR_LITTLEROOT_TOWN_STATE` isn't 3). `regen_all.sh` is clean.

### Red and after
- Mt. Silver opens with `FLAG_HOENN_BEAT_BM`; Red (10,6) with Pikachu beside him, Lv 86–95, beaten by a Lv 100 team. His finale, the Hall of Fame and the credits ran, back to New Bark.
- Elm's first event call (the escapee CHIKORITA, "Congratulations on your first BADGE!") rang right after Red here, because this run reached Route 31 and then warped from gym to gym, so it never walked 256 steps outdoors between badge 1 and the end. In a normal game it rings soon after the first badge. Not a bug; noted because the line would read oddly if a player somehow avoided it.

### Friends and Silver (post-game, top-90 ladder)
- BRIDGETTE (Route 111) and AIDAN (Route 119) stand right above you on open ground; their intros, sprites and battle teams (Swampert, Lucario, Gengar; Aerodactyl, Jolteon) look right. Both beat a Lv 95 team played by the bot (they switch on predicted super-effective hits; the bot doesn't switch). A loss is an ordinary whiteout; RUN is the forfeit.
- SILVER at the Indigo Plateau Pokémon Center: his starter (Totodile, base stage because no Silver battle was fought in this run) stands behind him; his Lv 89 team beat the bot's Lv 95 team. (The rival's name in these shots is AAAAAAA from mashing A at the naming screen.)

### Absol and Amphy, every stage (Aidan's ask, Nov 29)
**Absol (Route 120, 2.0 part 22a).** Storm night (weather stage 1, 9 PM): walking up the west path onto row 52 plays the ridge scene (it turns to you, cry, lightning, gone, "Something white is moving in the tall grass"). It roams the grass (a Lv 77 ABSOL came up between Kecleon and Manectric) and was knocked out with one Earthquake. Not on the ridge on a normal night. The next storm night it is back on the ridge with its own line ("back on the ridge, rested and watching you"), the same flash, then roaming again; a Master Ball caught it (Lv 77, nickname prompt, sent to the PC), and on the following storm night the ridge stays empty and row 52 does nothing. May's call ("WINONA flew home to FORTREE in that storm…") rang on the route. **Small note, not changed:** her call ends "You'll need a way to stop it escaping", which reads oddly if you already caught it (here it rang after the catch because two older calls were queued first; in a normal game it rings about 256 steps after the ridge scene). **Lightning:** a storm's lightning flash turns the screen white with bright red cliffs; HnS's own Route 10 storm does the same, so it is the engine's look, not this event's.

**Fix 4: the flash left the night too dark.** `fix4_absol_flash_before_after.png`. The scene used `fadescreen FADE_TO_WHITE`/`FADE_FROM_WHITE` on the same map. A plain fade-out copies the *tinted* palettes back as the map's own (`FadeSelectedPals`, `src/field_weather.c`, whose comment warns about this), so fading back in put the night tint on twice: the route stayed far darker than night, even after warping out and back. It now uses `fadescreenswapbuffers`, like the Lugia shrine (34b) and Jirachi already did. Every other same-map fade pair in Hoenn & Seek's scripts had the same problem at night outdoors, so all were switched (Metagross fusion, the Ruins boulder, the ENIGMA STONE, Wally leaving the lab, Winona flying off, Charmander's old trainer, a glyph ring, ANAMARIA's two, the Burned Tower family, a fled starter, the Torkoal, Brendan & May going home). Fades before a warp are unchanged.

**Amphy (Route 40 + Olivine Lighthouse, 2.0 part 32).** Hidden by day; at night the AMPHAROS stands on the right-hand boulder, talked to from the water above it. Night 1, 2 and 3 (real days apart, nightly flag cleared at noon): offer → berry bag → "snatched the ORAN BERRY", "It still won't come near you" / "It edges a little closer", then on the third "It isn't shaking anymore" and the ride question. While surfing it isn't drawn (followers hide on Surf, HnS), so "climbed on behind you" has nothing on screen until you land: it appears as your follower on the beach. First step ashore: it hops down, its tail lights up, it runs off toward the lighthouse; the lighthouse top scene (up the stairs, JASMINE's and AMPHY's lines, "The two AMPHAROS blinked their tails at each other.") and you're back where you stepped. AMPHY's night line before ("a tiny light blinks… On, off.") and after ("The light on the water is gone"), the rescued one's line by day and night all read well. May's call (JASMINE keeps the LEAGUE posted, "A trainer from out of town won it over with BERRIES") rang on Route 40's beach afterwards.

**Fix 5: the rescued AMPHAROS stood on JASMINE.** `fix5_amphy_lighthouse_before_after.png`. It ended its walk at (157,8), right beside AMPHY (156,8) and above JASMINE (156,9): a 32-pixel Pokémon there covers half of each, so the arrival frame showed it over JASMINE's head and afterwards the two AMPHAROS as one blob. It now walks one more step right and lives at (158,8), still on the rug, clear of both (map.json and the scene's movement + `setobjectxyperm`).

## 3. Summary
- **Fixed (5):** overworld Pokémon on cliffs/ridges/treetops (fix 1), sprites overlapping the wall or cliff above (fix 2), Brendan & May on the edge of Birch's lab roof (fix 3), the Absol flash (and 13 other same-map fades) leaving the night too dark (fix 4), the rescued AMPHAROS standing on JASMINE (fix 5). Before/after sheets for each.
- **Played at the level cap:** all 24 leaders, three Elite Four runs with their champions, Brendan & May, Red; exp stops at every cap.
- **Hardest fights at the cap** (HnS's teams, not changed): Misty 62, Blaine 67, the Kanto Elite Four rematch at 70. The Hoenn gyms are easy at the cap.
- **Flagged as too difficult (Aidan):** Brendan & May's double after Wallace (see 2, "Flagged"). Toned down in section 4 (Lv 82–84, the new partial builds, one Full Restore each).
- **Small notes, not changed:** the wall-clock prompt defaults to YES; large followers cover the player when you face up to talk (HnS); Slateport harbor's black strip below the map (Emerald); borderline scenery spots listed in 1c.
- **Builds (debug patch in the project files):** release 32,950,868 B, debug 33,097,236 B (fewer overworld Pokémon objects than 2.1-37 prep: −3,392 B release, −3,392 B debug).

## 4. EV pass, SERA and SOLA, re-test (Aidan, Nov 29, after the playtest)
Aidan's ask: "good items and smart EVs" for the Kanto and Hoenn leaders (rematches too), the 15 Hoenn elites, the Kanto E4 + LANCE rematch, the Hoenn E4 + WALLACE, MAXIE and ARCHIE, RED, and Brendan & May toned down; partial EVs are fine, Johto stays as it is. Then an NPC who moves EVs between stats without numbers (Saffron, a twin in Mossdeep), a call so the player hears of her, CLEAR for one stat, and a lot of testing, including the friends' HARD option against a competitive team.

**Builds.** `tools/hoenn/gen_trainer_builds.py` (rules in its header, table in `trainer-builds.md`): 354 Pokémon in 61 trainers get a nature, one item each (none twice per team) and partial EVs from their moves and base stats: 252 in the attacking stat plus 128 in Speed (fast sweepers) or HP (slow ones); support sets 252 HP + 128 in the better defence. Re-runs start from `data/hoenn/trainer_builds_originals.json`, so they're idempotent. Brendan & May: Sceptile and Blaziken Lv 84, the rest 82, the new builds instead of their old full competitive sets, one Full Restore each.

**SERA and SOLA** (`hoenn_ev_editor.inc`, `src/hoenn_ev_editor.c`), every path checked in the emulator: a Lapras with 100 SP. ATK EVs gets "I can't feel enough strength in it yet"; at 510, moving into a full stat (SPEED 252) is refused; HALF of ATTACK into HP left 126/132 (rounded up), then ALL of the rest moved what fit (HP to 252, 6 left in ATTACK) with "it couldn't take in much more there"; CLEAR with NO at either prompt kept the EVs, YES + YES zeroed SPEED. SOLA's intro names her twin. LYRA's call ("A KANTO BADGE already!…") rang at New Bark after the first Kanto badge with every older call marked done.

**Re-test** with the same type-aware bot (it never switches and plays doubles badly), at the cap, against the new builds:
| Fight | Result |
|---|---|
| Kanto: BROCK, MISTY, SURGE, ERIKA, JANINE, SABRINA | won |
| Kanto: BLAINE (67) | **lost twice**: sun Houndoom (Life Orb) swept the Water/Ground team |
| Kanto: BLUE (69) | won, 2 left |
| Kanto E4 at 70: WILL, KOGA, KAREN | won |
| Kanto E4 at 70: BRUNO, LANCE | **lost** |
| Hoenn: ROXANNE → JUAN (70–78) | all won (Tate & Liza with 3 left; JUAN, a long stall, with 4 left) |
| Hoenn E4 + WALLACE at 84 | all won |
| Brendan & May (82–84 double) at 84 | **lost** (the bot's doubles play; not proof it's still too hard) |
| RED (86–95) with a Lv 90 team | **lost** |

**Friends' HARD (all Lv 100) vs a competitive Lv 100 team** (Life Orb Garchomp, Mewtwo, Rayquaza; Choice Band Scizor; Leftovers Ferrothorn and Rotom-Wash; Smogon sets): BRIDGETTE lost the first try (the bot misplayed: it never switches), won the second; AIDAN won with 2 left; BROCK won with 1 left. Their switch-outs on predicted super-effective hits and the switch lines showed.

**What this means:** the Kanto gyms and the Hoenn side stay beatable at the cap; BLAINE, BRUNO, LANCE and RED are now the walls for a player who doesn't switch. A human who switches should manage, but these four are the first to tune if Bryan finds them too much (drop the Speed EVs to HP, or swap Life Orbs for Leftovers, through `overrides` in `trainer_builds.json`).

**Builds:** release 32,957,476 B (582 KB free), debug 33,103,812 B (440 KB free): +6,580 B release, +6,544 B debug over fixes 4–5. Pictures: `ev_mediums.png` (SERA's intro, menu, a HALF move) in the project files.
