# Full playtest scripts (Nov 29)

Findings: `hoenn-docs/full-playtest.md`. Run from `~/emu` (harness, `pt.gba`/`pt.elf` = debug build).

| Script | What it does |
|---|---|
| `placement_audit.py OUT.json` | Every object on every map: blocked tile, ledge, water, warp, elevation, stacked, off-map (no emulator) |
| `render_spots.py AUDIT.json PREFIX` | Contact sheets of those spots from an offline render (red = the object, yellow = others) |
| `fp.py` | Helpers: `run`/`step` play harness commands from a state with numbered screenshots, `walk`, `amash`, `montage` |
| `montage.py OUT COLS FILES…` | Labelled grid of screenshots |

### Leader battles at the cap (gyms from Route 31 on)
These run on a **test ROM** (`ptt.gba`/`ptt.elf`): a debug build with `Debug_EventScript_Script_7` = `givemon VAR_0x8004, VAR_0x8005, item=VAR_0x8006, move1..4=VAR_0x8008..0x800B` (all IVs 31) and `Script_8` = `additem VAR_0x8004, VAR_0x8005`. Put that in `data/scripts/debug.inc`, build, copy the ROM, restore the file. `PTROM=name` picks another test ROM (savestates only load on the ROM that made them; move between ROMs with an in-game save and `load X.sav`).

| Script | What it does |
|---|---|
| `enumval.py` | `ev(*names)`: values of any constants (enums too) through the compiler |
| `gym.py` | `set_party` (replace the party through Script 7), `warp`, `talk_up`, `mash_until_battle` |
| `smart.py` | Battle bot: each turn the move with the best power × type × STAB, skipping moves with no PP; never switches, plays doubles badly |
| `gymrun.py` | `gym(state, tag, team, map, x, y)`: party, warp below the leader, talk, battle, after-battle shots |
| `kanto.py`, `hoenn.py` | Leader lists, caps and teams per region |
| `e4.py`, `he4.py` | Elite Four rooms (`room()`: warp in, let the walk-in run, battle) |
| `weak.py` | Battle with the foes' HP lowered each turn (only for checking a scene after a fight the bot can't win) |
