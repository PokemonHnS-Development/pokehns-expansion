# Scene streaming test (2.2-07)

`stream_test.py` checks `src/hoenn_pangea_stream.c` on the test map
`Pangea_Test_hoenn` (Route 119's layout, 50 Pokémon in 5 zones, a pool cut to
36 slots so walking it must free and refill slots).

    cd ~/emu
    cp <repo>/pokehns.gba pt.gba; cp <repo>/pokehns.elf pt.elf
    bash <repo>/tools/hoenn/emu/mkbase.sh pt.gba pt/base.ss
    python3 <repo>/tools/hoenn/emu/pangea_stream_test/stream_test.py shots --day

After each leg it prints the player's tile and zone, how many members are loaded
against how many the zone and its neighbours want, and how many pool objects are
out; any mismatch, a slot holding a member at the wrong place, or an object out
for an empty slot is a FAIL. Route 119's log bridge (row 84) has a one-way ledge
south of it, so the walk goes no further south than the ponds; `--day` reaches the
woods by debug warp and walks back to the ponds.

Save and continue (by hand, Nov 29: passed): from the state the walk ends in
(`st_end.ss`, zone RIVER), START, SAVE, YES with `load st_flash.sav` attached;
then a new run with `load st_flash.sav`, `wait 300`, START ×6, A, A continues on
the test map. `check()` on that state matched (19 of 19), and walking on to the
institute (30 of 30) and the meadow (36 of 36) streamed as before.

## join_test.py (2.2 review)
Steps onto every `PangeaJoin_*` edge trigger of every Pangea map from inside it and checks the landing map, the tile, and that land meets land and water meets water. Run from `~/emu`: `python3 join_test.py [MAP...]`; the last line is "N triggers, M bad".
