# 18 PC boxes: harness test of the packed save (2.1-36d)

Tests `src/hoenn_save_stream.c` on a **test-only ROM**. Nothing here is built into the game.

1. Copy `hoenn_pc_boxes_test.c` into `src/`, add `def_special HoennPcBoxesTestRun` after
   `HoennOrganizeBoxes` in `data/specials.inc`, and put `special HoennPcBoxesTestRun` in
   `Debug_EventScript_Script_7` and `special SaveGame` + `waitstate` in `Debug_EventScript_Script_8`
   (`data/scripts/debug.inc`).
2. `make hns -j8`, copy `pokehns.gba`/`.elf` to `~/emu/pctest.gba`/`.elf`, then undo step 1.
3. In `~/emu`: `bash <repo>/tools/hoenn/emu/mkbase.sh pctest.gba pt/pc_base.ss`, then
   `python3 <repo>/tools/hoenn/emu/pc_boxes_test/pc_boxes_test.py [seed]`.

`HoennPcBoxesTestRun` fills all 540 slots from a seed: Pokémon of random bits with a right checksum
(every field, including the dropped ones, gets random values), real ones from `CreateBoxMon` with
fields set through `SetBoxMonData`, bad eggs (checksum off by one) and empty slots; the last slot is
always a random one, so the end of the stream is checked. It also randomizes the box names and
wallpapers and sets the current box to 18. The Python side saves (Script 8), reloads the save from
flash in a new emulator run and CONTINUEs, then checks every slot bit by bit: the kept bits are
written out by hand from `include/pokemon.h` (581 of 640, checked against the ROM's
`HoennPackedBoxMonBits`), a bad egg must come back flagged as one, every checksum must be right,
every dropped bit must be 0, and the names, wallpapers, current box and player name must match.

Setting `gHoennPcTest.pad[0]` (byte at +9) to 1 fills with real Pokémon only and keeps the default
box names: that's the mode for screenshots of the PC.

Result at 2.1-36d: PASS on seeds 1234, 7, 99 and 31337 (each 540 slots: ~225 random, ~205 real,
25–44 bad eggs, 61–84 empty).

**Save paths** (`pc_save_paths_test.py`): also add `def_special HoennPcBoxesTestSave` and put
`special HoennPcBoxesTestSave` + `waitstate` in Script 8 instead of `SaveGame`. Byte +10 of
`gHoennPcTest` picks the path: 0 `SAVE_NORMAL`, 1 the trade save (`LinkFullSave_*`), 2 `SAVE_LINK`
(Frontier, contests, link rooms), 3 record mixing (`WriteSaveBlock2` + `WriteSaveBlock1Sector`),
4 `SAVE_HALL_OF_FAME`. For each, the test saves PC A normally, fills PC B and marks a SaveBlock1
byte, saves that way and reloads: full saves must bring back PC B, link saves PC A whole; the mark
and the player name must survive every time. PASS on all five.
