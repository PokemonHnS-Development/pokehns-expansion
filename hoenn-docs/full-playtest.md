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
| Johto 8 badges | in progress |
| Kanto, Red | not started |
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
