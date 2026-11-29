# Full playtest scripts (Nov 29)

Findings: `hoenn-docs/full-playtest.md`. Run from `~/emu` (harness, `pt.gba`/`pt.elf` = debug build).

| Script | What it does |
|---|---|
| `placement_audit.py OUT.json` | Every object on every map: blocked tile, ledge, water, warp, elevation, stacked, off-map (no emulator) |
| `render_spots.py AUDIT.json PREFIX` | Contact sheets of those spots from an offline render (red = the object, yellow = others) |
| `fp.py` | Helpers: `run`/`step` play harness commands from a state with numbered screenshots, `walk`, `amash`, `montage` |
| `montage.py OUT COLS FILES…` | Labelled grid of screenshots |
