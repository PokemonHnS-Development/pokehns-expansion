#!/usr/bin/env python3
"""Hoenn & Seek (2.0 part 13b): battle backgrounds of their own for Hoenn places.

    gen_hoenn_battle_art.py              write the art, the C tables and the headers
    gen_hoenn_battle_art.py --mock DIR   only draw every style of every background to DIR

Reads the "art" section of data/hoenn/battle_environments.json. Each background starts
from one of HnS's modern battle backgrounds (graphics/battle_environment/<base>/: a 512x256
scene in tiles.png + map.bin, the entry strip in anim_tiles.png + anim_map.bin, and a day
palette with optional morning/night ones), then:

  * "palettes": colour overrides per palette file ("palette", "palette_morning",
    "palette_night"), as {"index": [r, g, b]}; index 0-47 covers the three battle
    palettes (the scene uses its tile's palette, the entry strip the third one).
    A base without a morning/night file falls back to its day palette before overriding.
  * "copies": tile blocks moved inside the scene, [from_col, from_row, to_col, to_row, w, h]
    on the 64x32 tile grid (used to clear the beach's palm trees off the desert);
  * "ridges": skylines (dunes) drawn as smooth curves through "points", filled down to
    "to" with the "fill" colour, a "rim" colour on top and "shade" on the falling slopes;
  * "stamps": small pictures drawn into the scene at pixel positions, from "sprites"
    (rows of characters: '.' keeps the pixel, a hex digit is a colour index of the
    palette the tile already uses).

A background can hold several "styles" (mockups); "style" picks the one that is built.
A style may take "pal_from", a .pal file used as its day, morning and night palette before
the overrides (the RavePossum E4, WALLACE and AQUA rooms are HnS's stadium/building art
with his palettes).

A background with "import" is a finished picture instead (Dec 4: Arnie's, the CFRU team's
and RavePossum's art from LibertyTwins' GBA Sprites Pack and Team Aqua's Asset Repo; credits
in graphics/hoenn/battle_bg_src/README.md): a 256x512 sheet whose top half is the scene's
left screen block and whose bottom half its right one, as those packs ship them. It is
cut into tiles, its colours packed into the scene's two palettes (nearest colours merged
until every tile fits one palette of 15), and given:
  * "evening"/"night": the same sheet recoloured (CFRU's Palette_Only files): each colour
    takes the colour its pixels have there;
  * otherwise "tint": "outdoor" makes evening and night palettes by tinting the day one
    (indoor and cave pictures keep their day palette at every hour);
  * "recolor": a named colour transform applied to the day colours before any "tint" ("ash": CFRU's snowy
    field turned into ROUTE 113's ash fields; "fog": MT. PYRE's mist);
  * "overlays": boxes of other sheets pasted on, {"from", "box": [x, y, w, h], "to": [x, y],
    "clear": colours left out} (MT. PYRE: the SOUL HOUSE's gravestones on CFRU's mountain);
  * "entry": the HnS background whose entry strip (and third palette) it uses.
Columns a sheet leaves empty at its right edge (a 240-wide picture) repeat its last column.
The scene is re-tiled afterwards (identical and mirrored tiles shared), so stamps cost
only the tiles they touch. Output goes to graphics/battle_environment/hoenn_<name>/,
src/data/graphics/hoenn_battle_environment.h (INCBINs) and src/data/hoenn_battle_art.h
(the background table and the map table read by src/hoenn_battle_bg.c).
"""
import json, os, shutil, struct, sys
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
P = lambda *a: os.path.join(ROOT, *a)
GFX = "graphics/battle_environment"
PAL_FILES = ["palette", "palette_morning", "palette_night"]
COLS, ROWS = 64, 32  # the scene is two 32x32 screen blocks side by side


def read_pal(path):
    lines = open(P(path)).read().split("\n")
    n = int(lines[2])
    return [tuple(int(c) for c in l.split()[:3]) for l in lines[3:3 + n]]


def write_pal(path, cols):
    # CRLF, as .gitattributes checks .pal files out (an LF file shows as modified).
    with open(P(path), "w", newline="\r\n") as f:
        f.write("JASC-PAL\n0100\n%d\n" % len(cols))
        for c in cols:
            f.write("%d %d %d\n" % c)


def read_tiles(path):
    im = Image.open(P(path))
    w, h = im.size
    px = im.load()
    return [[[px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)] for y in range(8)]
            for ty in range(h // 8) for tx in range(w // 8)]


def read_map(path):
    d = open(P(path), "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def cell(col, row):
    """Map entry index of scene cell (col, row): two 32x32 blocks, left then right."""
    return (col // 32) * 1024 + row * 32 + col % 32


class Scene:
    """The background as 64x32 cells, each an 8x8 pixel grid (flips applied) + palette."""

    def __init__(self, base):
        tiles = read_tiles(f"{GFX}/{base}/tiles.png")
        ents = read_map(f"{GFX}/{base}/map.bin")
        assert len(ents) == COLS * ROWS, base
        self.cells = {}
        for row in range(ROWS):
            for col in range(COLS):
                e = ents[cell(col, row)]
                t, hf, vf = tiles[e & 0x3FF], (e >> 10) & 1, (e >> 11) & 1
                px = [[t[7 - y if vf else y][7 - x if hf else x] for x in range(8)] for y in range(8)]
                self.cells[col, row] = [px, e >> 12]

    def copy(self, fc, fr, tc, tr, w, h):
        src = {(c, r): [[row[:] for row in self.cells[fc + c, fr + r][0]], self.cells[fc + c, fr + r][1]]
               for c in range(w) for r in range(h)}
        for (c, r), v in src.items():
            self.cells[tc + c, tr + r] = v

    def stamp(self, sprite, x0, y0):
        for y, line in enumerate(sprite):
            for x, ch in enumerate(line):
                if ch == ".":
                    continue
                X, Y = x0 + x, y0 + y
                self.cells[X // 8, Y // 8][0][Y % 8][X % 8] = int(ch, 16)

    def ridge(self, r):
        """A skyline (dunes, hills) through r["points"], filled down to y = r["to"]."""
        import math
        pts = r["points"]
        for x in range(COLS * 8):
            i = max(k for k in range(len(pts) - 1) if pts[k][0] <= x) if x < pts[-1][0] else len(pts) - 2
            (x0, y0), (x1, y1) = pts[i], pts[i + 1]
            t = (1 - math.cos(math.pi * (x - x0) / (x1 - x0))) / 2  # smooth between points
            top = round(y0 + (y1 - y0) * t)
            falling = y1 > y0
            for y in range(top, r["to"]):
                c = self.cells[x // 8, y // 8]
                if c[1] != 2:
                    continue
                ch = r["rim"] if y == top else (r["shade"] if falling and y - top < 3 else r["fill"])
                c[0][y % 8][x % 8] = int(ch, 16)

    def image(self, pal):
        im = Image.new("RGB", (COLS * 8, ROWS * 8))
        px = im.load()
        for (col, row), (p, pn) in self.cells.items():
            for y in range(8):
                for x in range(8):
                    i = (pn - 2) * 16 + p[y][x]
                    px[col * 8 + x, row * 8 + y] = pal[i] if 0 <= i < len(pal) else (0, 0, 0)
        return im

    def retile(self):
        """Tiles (deduplicated, mirrors shared) and map entries. Tile 0 stays blank."""
        tiles, index, ents = [[[0] * 8 for _ in range(8)]], {}, [0] * (COLS * ROWS)
        index[tuple(map(tuple, tiles[0]))] = (0, 0, 0)
        for (col, row), (p, pn) in sorted(self.cells.items(), key=lambda kv: (kv[0][1], kv[0][0])):
            hit = None
            for hf in (0, 1):
                for vf in (0, 1):
                    key = tuple(tuple(p[7 - y if vf else y][7 - x if hf else x] for x in range(8)) for y in range(8))
                    if key in index and hit is None:
                        hit = (index[key][0], hf, vf)
            if hit is None:
                index[tuple(map(tuple, p))] = (len(tiles), 0, 0)
                hit = (len(tiles), 0, 0)
                tiles.append(p)
            t, hf, vf = hit
            ents[cell(col, row)] = t | hf << 10 | vf << 11 | pn << 12
        assert len(tiles) <= 512, len(tiles)  # BG_CHAR_ADDR(2) holds 512 tiles before the screen blocks
        return tiles, ents


def palettes(base, over, pal_from=None):
    """The three palettes of a background with its overrides applied."""
    out = {}
    day = read_pal(pal_from or f"{GFX}/{base}/palette.pal")
    for f in PAL_FILES:
        path = f"{GFX}/{base}/{f}.pal"
        pal = list(day) if pal_from or not os.path.exists(P(path)) else read_pal(path)
        pal = pal + [(0, 0, 0)] * (48 - len(pal))
        for i, rgb in over.get(f, {}).items():
            pal[int(i)] = tuple(rgb)
        out[f] = pal
    return out


def build(name, bg, sprites, style_name):
    style = bg["styles"][style_name]
    base = style.get("base", bg["base"])
    scene = Scene(base)
    for c in style.get("copies", []):
        scene.copy(*c)
    for r in style.get("ridges", []):
        scene.ridge(r)
    for s in style.get("stamps", []):
        scene.stamp(sprites[s["sprite"]], *s["at"])
    return scene, palettes(base, style.get("palettes", {}), style.get("pal_from")), base


# --- Imported pictures (Dec 4) ---------------------------------------------------------

KEEP_ROWS = 20  # tile rows of each block that can show (the text box covers 112-159); the rest stay blank


def load_sheet(path):
    """A 256x512 sheet as rows of (r, g, b) in GBA 5-bit steps, right-edge padding filled."""
    im = Image.open(P(path)).convert("RGBA")
    w, h = im.size
    assert (w, h) == (256, 512), (path, im.size)
    px = im.load()
    rows = [[(r >> 3 << 3, g >> 3 << 3, b >> 3 << 3) for (r, g, b, a) in (px[x, y] for x in range(w))] for y in range(h)]
    for half in (0, 256):
        top = rows[half:half + 112]
        last = w
        while last > 200 and all(r[last - 1] == top[0][last - 1] for r in top) \
                and top[0][last - 1] in ((0, 0, 0), (248, 0, 248)):
            last -= 1
        for r in rows[half:half + 256]:
            for x in range(last, w):
                r[x] = r[last - 1]
    return rows


def recolor(c, how):
    import colorsys
    if how == "fog":
        # MT. PYRE's mist: colours pulled toward a cool grey-lilac, a little paler.
        h, s, v = colorsys.rgb_to_hsv(*(x / 255 for x in c))
        r, g, b = colorsys.hsv_to_rgb(h, s * 0.55, v)
        mist = (0.62, 0.62, 0.70)
        r, g, b = (r * 0.72 + mist[0] * 0.28, g * 0.72 + mist[1] * 0.28, b * 0.72 + mist[2] * 0.28)
        return tuple(min(248, int(x * 255) >> 3 << 3) for x in (r, g, b))
    if how == "ash":
        h, s, v = colorsys.rgb_to_hsv(*(x / 255 for x in c))
        # Everything greys toward a warm ash: snow becomes pale ash, sky a yellowish haze.
        s = s * 0.22 + 0.07
        v = v * 0.86 + 0.04
        r, g, b = colorsys.hsv_to_rgb(0.09, s, v)
        return tuple(min(248, int(x * 255) >> 3 << 3) for x in (r, g, b))
    raise ValueError(how)


def tint(c, when):
    r, g, b = c
    if when == "palette_morning":  # evening light
        r, g, b = r * 1.0 + 10, g * 0.86, b * 0.74
    else:  # night
        r, g, b = r * 0.42, g * 0.48, b * 0.72 + 16
    return tuple(max(0, min(248, int(x))) >> 3 << 3 for x in (r, g, b))


def pack(tilesets, n_pals=2, size=15):
    """Assign each tile's colour set to one of n_pals palettes of `size`, or None."""
    pals = []
    order = sorted(set(tilesets), key=lambda t: (-len(t), sorted(t)))
    where = {}
    for ts in order:
        best = None
        for i, p in enumerate(pals):
            u = len(p | ts)
            if u <= size and (best is None or u - len(p) < best[0]):
                best = (u - len(p), i)
        if best is None:
            if len(pals) == n_pals or len(ts) > size:
                return None
            pals.append(set(ts))
            where[ts] = len(pals) - 1
        else:
            pals[best[1]] |= ts
            where[ts] = best[1]
    return [sorted(p) for p in pals], where


def overlay(sheet, ov):
    """Copy a box of another sheet onto this one (both halves), skipping its "clear" colours."""
    src = load_sheet(ov["from"])
    sx, sy, w, h = ov["box"]
    clear = {tuple(c) for c in ov.get("clear", [[0, 0, 0]])}
    for half in (0, 256):
        tx, ty = ov["to"]
        for y in range(h):
            for x in range(w):
                c = src[sy + y][sx + x]
                if c not in clear:
                    sheet[half + ty + y][tx + x] = c


def build_import(name, bg):
    day = load_sheet(bg["import"])
    for ov in bg.get("overlays", []):
        overlay(day, ov)
    variants = {}
    for f, key in (("palette_morning", "evening"), ("palette_night", "night")):
        if key in bg:
            v = load_sheet(bg[key])
            votes = {}
            for y in range(512):
                for x in range(256):
                    votes.setdefault(day[y][x], {}).setdefault(v[y][x], 0)
                    votes[day[y][x]][v[y][x]] += 1
            variants[f] = {c: max(m, key=m.get) for c, m in votes.items()}
    # The 8x8 tiles that can show, as (block, col, row) -> pixels.
    cells = {}
    for col in range(COLS):
        for row in range(KEEP_ROWS):
            x0, y0 = (col % 32) * 8, (col // 32) * 256 + row * 8
            cells[col, row] = [day[y0 + y][x0:x0 + 8] for y in range(8)]
    merged = {}  # colour -> colour it was merged into

    def rep(c):
        while c in merged:
            c = merged[c]
        return c
    while True:
        sets = [frozenset(rep(c) for line in t for c in line) for t in cells.values()]
        res = pack(sets)
        if res:
            break
        # Merge the two closest colours (weighted RGB distance) and try again.
        cols = sorted({c for t in sets for c in t})
        d = lambda a, b: 3 * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + 2 * (a[2] - b[2]) ** 2
        a, b = min(((a, b) for i, a in enumerate(cols) for b in cols[i + 1:]), key=lambda ab: d(*ab))
        merged[b] = a
    pals, where = res
    while len(pals) < 2:
        pals.append([])
    scene = Scene.__new__(Scene)
    scene.cells = {}
    for col in range(COLS):
        for row in range(ROWS):
            if row >= KEEP_ROWS:
                scene.cells[col, row] = [[[0] * 8 for _ in range(8)], 2]
                continue
            t = cells[col, row]
            ts = frozenset(rep(c) for line in t for c in line)
            p = where[ts]
            scene.cells[col, row] = [[[pals[p].index(rep(c)) + 1 for c in line] for line in t], 2 + p]
    entry = bg["entry"]
    out = {}
    for f in PAL_FILES:
        path = f"{GFX}/{entry}/{f}.pal"
        third = (read_pal(path) if os.path.exists(P(path)) else read_pal(f"{GFX}/{entry}/palette.pal"))
        third = (third + [(0, 0, 0)] * 48)[32:48]
        rows = []
        for p in pals:
            cs = [p[0] if p else (0, 0, 0)] + p
            if f in variants:
                cs = [variants[f].get(c, c) for c in cs]
            else:
                if "recolor" in bg:  # recoloured first, so evening and night darken the new colours
                    cs = [recolor(c, bg["recolor"]) for c in cs]
                if f != "palette" and bg.get("tint") == "outdoor":
                    cs = [tint(c, f) for c in cs]
            rows += cs + [(0, 0, 0)] * (16 - len(cs))
        out[f] = rows + third
    if merged:
        print(f"  {name}: merged {len(merged)} colours to fit two palettes")
    return scene, out, entry


def build_any(name, bg, sprites, style_name=None):
    if "import" in bg:
        return build_import(name, bg)
    return build(name, bg, sprites, style_name or bg["style"])


def save_sheet(path, tiles, pal):
    w = 16
    h = (len(tiles) + w - 1) // w
    im = Image.new("P", (w * 8, h * 8))
    im.putpalette([v for c in pal[:16] for v in c] + [0] * (768 - 48))
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel(((i % w) * 8 + x, (i // w) * 8 + y), t[y][x])
    im.save(P(path))


def camel(name):
    return "".join(w.capitalize() for w in name.split("_"))


def mock(outdir):
    cfg = json.load(open(P("data/hoenn/battle_environments.json")))["art"]
    os.makedirs(outdir, exist_ok=True)
    for name, bg in cfg["backgrounds"].items():
        shots = []
        for style_name in bg.get("styles", [None]):
            scene, pals, _ = build_any(name, bg, cfg["sprites"], style_name)
            for f in PAL_FILES:
                # Two 240x112 views (the area above the text box): the left edge and the far half.
                im = scene.image(pals[f])
                shots.append(im.crop((0, 0, 240, 112)))
                shots.append(im.crop((272, 0, 512, 112)))
        grid = Image.new("RGB", (480, 112 * len(shots) // 2), "white")
        for i, s in enumerate(shots):
            grid.paste(s, ((i % 2) * 240, (i // 2) * 112))
        grid.resize((grid.width * 2, grid.height * 2), Image.NEAREST).save(os.path.join(outdir, f"{name}.png"))
        print(name, "->", os.path.join(outdir, f"{name}.png"), "styles:", list(bg.get("styles", ["import"])))


def main():
    if len(sys.argv) > 2 and sys.argv[1] == "--mock":
        return mock(sys.argv[2])
    cfg = json.load(open(P("data/hoenn/battle_environments.json")))
    art = cfg["art"]
    incbins, table, ids = [], [], {}
    for n, (name, bg) in enumerate(art["backgrounds"].items()):
        scene, pals, base = build_any(name, bg, art["sprites"])
        tiles, ents = scene.retile()
        out = f"{GFX}/hoenn_{name}"
        os.makedirs(P(out), exist_ok=True)
        save_sheet(f"{out}/tiles.png", tiles, pals["palette"])
        open(P(f"{out}/map.bin"), "wb").write(struct.pack("<%dH" % len(ents), *ents))
        for f in PAL_FILES:
            write_pal(f"{out}/{f}.pal", pals[f])
        for f in ["anim_tiles.png", "anim_map.bin"]:
            shutil.copyfile(P(f"{GFX}/{bg.get('entry', base)}/{f}"), P(f"{out}/{f}"))
        c = "Hoenn" + camel(name)
        incbins += [
            f'const u32 gBattleEnvironmentTiles_{c}[] = INCBIN_U32("{out}/tiles.4bpp.smol");',
            f'const u32 gBattleEnvironmentTilemap_{c}[] = INCBIN_U32("{out}/map.bin.smolTM");',
            f'const u32 gBattleEnvironmentAnimTiles_{c}[] = INCBIN_U32("{out}/anim_tiles.4bpp.smol");',
            f'const u32 gBattleEnvironmentAnimTilemap_{c}[] = INCBIN_U32("{out}/anim_map.bin.smolTM");',
            f'const u16 gBattleEnvironmentPalette_{c}[] = INCBIN_U16("{out}/palette.gbapal");',
            f'const u16 gBattleEnvironmentPalette_{c}Morning[] = INCBIN_U16("{out}/palette_morning.gbapal");',
            f'const u16 gBattleEnvironmentPalette_{c}Night[] = INCBIN_U16("{out}/palette_night.gbapal");',
        ]
        table.append(f"    [HOENN_BATTLE_BG_{name.upper()}] = {{gBattleEnvironmentTiles_{c}, gBattleEnvironmentTilemap_{c}, "
                     f"gBattleEnvironmentAnimTiles_{c}, gBattleEnvironmentAnimTilemap_{c}, "
                     f"{{gBattleEnvironmentPalette_{c}, gBattleEnvironmentPalette_{c}Morning, gBattleEnvironmentPalette_{c}Night}}}},")
        ids[name] = n
        print(f"{name}: {bg.get('style', 'import')}, {len(tiles)} tiles")

    import gen_hoenn_battle_bgs as B  # map constants and rule lookup, shared with part 20a's generator
    # Kept Hoenn maps, and (Dec 4) HnS's own maps and Hoenn & Seek's new ones.
    kept = set(json.load(open(P("data/hoenn/maps.json")))["items"])
    kept |= {n for n in os.listdir(P("data/maps")) if n.endswith(("_hns", "_hoenn"))}
    rows, seen = [], set()
    for rule in art["maps"]:
        pats = rule["map"] if isinstance(rule["map"], list) else [rule["map"]]
        names = [n for n in sorted(kept)
                 if any(n == m or (m.endswith("_") and n.startswith(m)) for m in pats)]
        assert names, "no map matches %s" % pats
        assert rule["background"] in ids or rule["background"] == "none", rule["background"]
        envs = rule["environment"] if isinstance(rule["environment"], list) else [rule["environment"]]
        for name in names:
            m = json.load(open(P("data/maps", name, "map.json")))
            for env in envs:
                if (m["id"], env) in seen:  # the first rule that names a map and environment wins
                    continue
                seen.add((m["id"], env))
                if rule["background"] == "none":  # keeps a later prefix rule off this map
                    continue
                time = rule.get("time", "HOENN_BATTLE_BG_ANY_TIME")
                rows.append(f"    {{{m['id']}, BATTLE_ENVIRONMENT_{env}, "
                            f"HOENN_BATTLE_BG_{rule['background'].upper()}, {time}}},")

    with open(P("src/data/graphics/hoenn_battle_environment.h"), "w") as f:
        f.write("// Generated by tools/hoenn/gen_hoenn_battle_art.py (2.0 part 13b). Included by src/hoenn_battle_bg.c.\n")
        f.write("\n".join(incbins) + "\n")
    with open(P("src/data/hoenn_battle_art.h"), "w") as f:
        f.write("// Generated by tools/hoenn/gen_hoenn_battle_art.py from data/hoenn/battle_environments.json\n")
        f.write("// (2.0 part 13b). Included by src/hoenn_battle_bg.c.\n\n")
        f.write("enum {\n" + "".join(f"    HOENN_BATTLE_BG_{k.upper()},\n" for k in ids) + "};\n\n")
        f.write("static const struct HoennBattleBg sHoennBattleBgs[] = {\n" + "\n".join(table) + "\n};\n\n")
        f.write("// {map, environment it replaces, background, time of day it always uses}\n")
        f.write("static const struct HoennBattleBgMap sHoennBattleBgMaps[] = {\n" + "\n".join(rows) + "\n};\n\n")
        sand = [json.load(open(P("data/maps", n, "map.json")))["id"] for n in art.get("sand_maps", [])]
        f.write("// Maps where sand tiles give the sand environment despite the map's own default.\n")
        f.write("static const u16 sHoennSandMaps[] = {" + ", ".join(sand) + "};\n")


if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    main()
