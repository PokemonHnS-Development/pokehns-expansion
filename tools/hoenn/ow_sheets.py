#!/usr/bin/env python3
"""Hoenn & Seek 2.2-03: how much sprite tile memory each overworld object costs.

The third screen budget (after objects and palettes, 2.1-03): OBJ VRAM holds
1,024 tiles of 8x8 pixels (TOTAL_OBJ_TILE_COUNT, include/gba/defines.h), and
every sprite on screen needs its tiles there. Map objects pay in two ways
(src/event_object_movement.c):

  Pokémon   Their graphics are compressed sheets (OVERWORLD_DATA in
            src/data/pokemon/species_info.h, `.compressed = OW_GFX_COMPRESS`).
            LoadSheetGraphicsInfo decompresses the *whole sheet* (every frame of
            every direction) into VRAM once, under the tag
            COMP_OW_TILE_TAG_BASE + graphicsId, plus one frame's worth of tiles
            in front of it (LoadCompressedSpriteSheetByTemplate's offset,
            TILE_SIZE_4BPP << sheetSpan). Every object with the *same graphicsId*
            shares that copy. So a sheet costs
                pixels / 64 + one frame        (32x32: 16 tiles, 64x64: 64)
            once per screen, and a second Pidgey costs nothing.
            The graphicsId includes the shiny and female bits, so a shiny (or a
            FEMALE-flagged) object loads its own copy of the tiles, even where
            the picture is the same.
  NPCs      Not compressed and no tile tag: every object allocates one frame of
            its own (`.size` bytes / 32), and nothing is shared.

This module reads those sizes from the source (no build needed):
  - each species' OVERWORLD(...) / OVERWORLD_FEMALE(...) picture table and
    size, through sPicTable_* (object_event_pic_tables_followers.h) and
    gObjectEventPic_* (src/data/graphics/pokemon.h) to the overworld.png;
  - each OBJ_EVENT_GFX_* graphics info's `.size` (NPCs).

Run it to write the per-species table:
  tools/hoenn/ow_sheets.py            writes data/hoenn/ow_sheet_tiles.json
                                      (2.2-07's vignette generator reads it)
check_screens.py imports it to count the tile budget per screen.
"""
import json, os, re, struct, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
OUT = P("data/hoenn/ow_sheet_tiles.json")

TILE_PIXELS = 64
FRAME_TILES = {"SIZE_32x32": 16, "SIZE_64x64": 64}


def png_size(path):
    """(width, height) from a PNG's IHDR, without PIL."""
    with open(path, "rb") as f:
        head = f.read(24)
    return struct.unpack(">II", head[16:24])


def _pic_paths():
    """gObjectEventPic_X -> graphics/.../overworld.png (from INCBIN_COMP)."""
    out = {}
    for m in re.finditer(r"(gObjectEventPic_\w+)\[\]\s*=\s*INCBIN_COMP\(\"([^\"]+)\.4bpp\"\)",
                         open(P("src/data/graphics/pokemon.h")).read()):
        out[m.group(1)] = m.group(2) + ".png"
    return out


def _pic_tables():
    """sPicTable_X -> gObjectEventPic_Y."""
    out = {}
    text = open(P("src/data/object_events/object_event_pic_tables_followers.h")).read()
    for m in re.finditer(r"(sPicTable_\w+)\[\]\s*=\s*\{\s*overworld_ascending_frames\((gObjectEventPic_\w+)", text):
        out[m.group(1)] = m.group(2)
    return out


def _macros(text):
    """Function-like #defines of a species file: name -> (params, body)."""
    out = {}
    for m in re.finditer(r"^#define (\w+)\(([^)]*)\)((?:.*\\\n)*.*)$", text, flags=re.M):
        out[m.group(1)] = ([p.strip() for p in m.group(2).split(",")], m.group(3).replace("\\\n", "\n"))
    return out


def _expand(macro, rest):
    """The body of a macro call whose arguments start `rest` (after the '(')."""
    params, body = macro
    args, depth, cur = [], 0, ""
    for ch in rest:
        if ch == "," and depth == 0:
            args.append(cur.strip()); cur = ""; continue
        if ch == "(":
            depth += 1
        elif ch == ")":
            if depth == 0:
                break
            depth -= 1
        cur += ch
    args.append(cur.strip())
    for p, a in zip(params, args):
        body = re.sub(r"\s*##\s*%s\b" % re.escape(p), a, body)
        body = re.sub(r"\b%s\s*##\s*" % re.escape(p), a, body)
        body = re.sub(r"\b%s\b" % re.escape(p), a, body)
    return body


def species_sheets():
    """SPECIES_X -> {"size", "tiles", "female_tiles"?}: the tiles one copy of its sheet takes.

    Blocks in gen_N_families.h start at "    [SPECIES_X] =" (4 spaces), as
    living_dex.py reads them. A species with no OVERWORLD(...) has no entry."""
    pics, tables = _pic_paths(), _pic_tables()

    def tiles(table, size):
        png = pics[tables[table]]
        w, h = png_size(P(png))
        return w * h // TILE_PIXELS + FRAME_TILES[size], png

    out = {}
    for n in range(1, 10):
        text = open(P("src/data/pokemon/species_info/gen_%d_families.h" % n)).read()
        macros = _macros(text)
        parts = re.split(r"^    \[(SPECIES_[A-Z0-9_]+)\]\s*=", text, flags=re.M)
        for i in range(1, len(parts), 2):
            name, body = parts[i], parts[i + 1]
            call = re.match(r"\s*([A-Z0-9_]+)\(", body)
            if call and call.group(1) in macros:  # e.g. [SPECIES_UNOWN_B] = UNOWN_MISC_INFO(B, ...)
                body = _expand(macros[call.group(1)], body[call.end():])
            m = re.search(r"\bOVERWORLD\(\s*(sPicTable_\w+),\s*(SIZE_\d+x\d+)", body)
            if not m:
                continue
            t, png = tiles(m.group(1), m.group(2))
            row = {"size": m.group(2)[5:], "tiles": t, "png": png}
            f = re.search(r"\bOVERWORLD_FEMALE\(\s*(sPicTable_\w+),\s*(SIZE_\d+x\d+)", body)
            if f:
                row["female_tiles"] = tiles(f.group(1), f.group(2))[0]
            out.setdefault(name, row)  # the first definition wins (#if branches)
    return out


def npc_frame_tiles():
    """OBJ_EVENT_GFX_X -> tiles one object of it allocates (one frame, not shared)."""
    infos = {}
    for m in re.finditer(r"const struct ObjectEventGraphicsInfo (gObjectEventGraphicsInfo_\w+) = \{(.*?)\};",
                         open(P("src/data/object_events/object_event_graphics_info.h")).read(), re.S):
        s = re.search(r"\.size = (\d+)", m.group(2))
        infos[m.group(1)] = int(s.group(1)) // 32 if s else 16
    out = {}
    for m in re.finditer(r"\[(OBJ_EVENT_GFX_\w+)\]\s*=\s*&(gObjectEventGraphicsInfo_\w+)",
                         open(P("src/data/object_events/object_event_graphics_info_pointers.h")).read()):
        out[m.group(1)] = infos.get(m.group(2), 16)
    return out


SHEETS = None
NPC_TILES = None


def _load():
    global SHEETS, NPC_TILES
    if SHEETS is None:
        SHEETS, NPC_TILES = species_sheets(), npc_frame_tiles()


def object_cost(gfx):
    """(share key, tiles) for one map object's graphics_id string.

    Objects with the same share key share their tiles (Pokémon sheets); NPCs get
    a unique key per call site, so the caller adds them up per object."""
    _load()
    g = gfx.replace(" ", "")
    m = re.match(r"OBJ_EVENT_GFX_MON_BASE\+SPECIES_(\w+?)((?:\+OBJ_EVENT_MON_\w+)*)$", g) \
        or re.match(r"OBJ_EVENT_GFX_SPECIES(?:_(SHINY|FEMALE|SHINY_FEMALE))?\((\w+)\)$", g)
    if m:
        if g.startswith("OBJ_EVENT_GFX_MON_BASE"):
            species, extra = m.group(1), m.group(2)
        else:
            species, extra = m.group(2), m.group(1) or ""
        # lane B's Kangaskhan baby (30a) is SPECIES_NONE with a 32x32 sheet of its own:
        # its own tag (graphicsId), Kangaskhan's size.
        row = SHEETS.get("SPECIES_" + ("KANGASKHAN" if species == "NONE" else species))
        if row is None:
            return ("MON:" + g, 112)  # unknown: assume a 32x32 sheet of 6 frames
        female = "FEMALE" in extra
        t = row.get("female_tiles", row["tiles"]) if female else row["tiles"]
        # The tag is the whole graphicsId: shiny and female each load a copy.
        return ("MON:" + species + ("+S" if "SHINY" in extra else "") + ("+F" if female else ""), t)
    return (None, NPC_TILES.get(g, 16))


def main():
    _load()
    data = {"_comment": [
        "Generated by tools/hoenn/ow_sheets.py (2.2-03). Do not edit.",
        "Tiles one copy of each species' overworld sheet takes in OBJ VRAM (1,024 tiles):",
        "pixels / 64 + one frame (16 for 32x32, 64 for 64x64). Shared by every object with the",
        "same graphicsId; shiny and female objects load their own copy (female_tiles if the",
        "species has a female sheet). See check_screens.py for the budget."],
        "species": {k: {kk: v[kk] for kk in ("size", "tiles", "female_tiles") if kk in v}
                    for k, v in sorted(SHEETS.items())}}
    text = json.dumps(data, indent=1) + "\n"
    if not os.path.exists(OUT) or open(OUT).read() != text:
        open(OUT, "w").write(text)
    big = sorted(SHEETS.items(), key=lambda kv: -kv[1]["tiles"])[:5]
    print("ow_sheets: %d species, biggest %s" % (len(SHEETS), ", ".join("%s %d" % (k[8:], v["tiles"]) for k, v in big)))


if __name__ == "__main__":
    sys.exit(main())
