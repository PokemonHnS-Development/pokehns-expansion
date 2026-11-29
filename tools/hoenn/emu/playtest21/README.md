# Claude's 2.1 playtest scripts (Nov 29)

Run from a harness directory (`tools/hoenn/emu/setup.sh` makes `~/emu`). Findings are in `hoenn-docs/2.1-playtest.md`. The scripts write to `~/emu/p21`.

| Script | What it plays |
|---|---|
| `p21lib.py` | Shared helpers: the late-game save (`late_state`), talk to an object and check its script ended (`talk_obj`, `script_status`), save to flash and reload (`save_reload`) |
| `sweep_objects.py STATE FILTER OUT.json [DAY HOUR]` | Talks to every object 2.1 added whose script contains FILTER (run `new_objects.py` first: it lists them in `p21/new_objects.json`) |
| `chain_run.py BROCK\|MISTY\|BLUE` | A leader's weekend chain, one step a weekend, with a save + reload after step 2 |
| `friend_run.py MAP Bridgette\|Aidan\|Brock` | A friend over several days: first battle, same day, RUN, a loss, a second win |
| `dan_run.py` | DAN's episodes week by week |
| `battle_levels.py STATE MAP X Y TAG` | Starts a trainer's battle, prints the foe's levels, wins it |

Running several at once: give each its own directory (symlink `harness`, `pt.gba`, `pt.elf`, `pt/`, `p21/`), since helpers write temp states into the working directory.
