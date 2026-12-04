# 2.3 P3 interior mockups

Draws the themed-interior mockup sheets in `hoenn-docs/2.3-mockups/p3/` from the game's own tiles. Nothing here touches the ROM.

    python3 tools/hoenn/p3_mockups/olivine.py    # batch 1, Olivine's six harbor buildings
    python3 tools/hoenn/p3_mockups/ecruteak.py   # batch 2, Ecruteak + Cianwood
    python3 tools/hoenn/p3_mockups/kanto.py      # batch 3a, Cerulean, Vermilion, Viridian, Celadon
    python3 tools/hoenn/p3_mockups/saffron.py    # batch 3b, Saffron

Each script writes its sheet over the one in `hoenn-docs/2.3-mockups/p3/` (or to a path given as the first argument).

- `mt.py`: loads a tileset pair (through `tools/hoenn/render_layout.py`) and draws one metatile, whole or top layer only.
- `room.py`: a room is a grid of cells. Each cell is a stack of (tileset pair, metatile, whole/top) layers, so a mockup can put furniture from one tileset on a floor from another.
- `styles.py`: one room builder per look: port, lighthouse, theater, barn, House_Lab house, Celadon Mansion, Silph Co., Fan Club and S.S. Aqua.
- `sheet.py`: draws the exterior crop with the building outlined, the floor grids, the NPC/stair tags and the page layout.
- `ids.py LAYOUT x0 y0 x1 y1 out.png`: prints a layout's metatile ids over its picture. Use it to find pieces to stamp.

A room that mixes pieces from two secondaries can't be built as is, because a map has only one secondary tileset. Building a theme means making one new secondary from those pieces first (see `hoenn-docs/2.3-p3-interiors.md`).
