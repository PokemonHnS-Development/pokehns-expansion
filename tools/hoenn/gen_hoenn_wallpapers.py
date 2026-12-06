#!/usr/bin/env python3
"""Hoenn & Seek 2.1-33: the PC box wallpapers Hoenn & Seek adds.

Reads data/hoenn/wallpapers.json (its _comment documents the format) and builds
each wallpaper the way Emerald's are stored: a 20x18-tile tilemap (tilemap.bin),
the tiles it uses (tiles.png, 4bpp, tile 0 blank) and two 16-colour palettes
(frame.pal for the title strip, bg.pal for the box), in
graphics/pokemon_storage/wallpapers/hoenn/<key>/. It also writes
  include/constants/hoenn_wallpapers.h  wallpaper and menu IDs, set lists
  src/data/hoenn_wallpapers.h           graphics, table rows, menu texts

How a picture is made (placeholder art until Bryan draws his own, 2.1 plan
section 13):
  1. One of Emerald's wallpapers is rendered and recoloured (`tint`: a hue,
     saturation/brightness factors, and `colorize`, a saturation for grey
     pixels). Its frame and box pattern stay.
  2. The title strip's picture (118x16 inside the frame) is a crop of a real
     map (`header`: a layout, its top-left pixel, and a scale: 2 shrinks a
     236x32 area to fit).
  3. POKéMON icons are stamped on the box (`icons`: species, and a tile
     position inside the box; icons are 4x4 tiles).
  4. The title strip and the box are each reduced to 15 colours (+ transparent),
     cut into 8x8 tiles, and repeated tiles (also flipped ones) are shared.
     The engine gives a wallpaper 256 tiles; the generator stops if one uses more.

Deterministic: re-running changes nothing. `--mock FILE` also writes a sheet of
every wallpaper (2x) for review.
"""
import argparse, colorsys, json, os, struct, sys
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import render_layout  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
WALL = "graphics/pokemon_storage/wallpapers"
OUT = WALL + "/hoenn"
FIRST_ID = 17          # after Emerald's 16 and WALLPAPER_FRIENDS (Walda's)
MAX_TILES = 256        # LoadWallpaperGfx: a wallpaper's tiles sit at offset * 256
HEADER = (18, 1, 142, 23)      # the title strip's frame, pixels (x0, y0, x1, y1)
PICTURE = (21, 4, 139, 20)     # the picture inside it (118x16)
BOX = (0, 24, 160, 144)        # the box: rows 3-17
CLEAR = (255, 0, 255)          # transparent in the rendered picture
SETS = ["JOHTO_KANTO", "HOENN", "AWARDS"]
MAX_NAME = 11                  # the storage menu's widest text fits 13 tiles


def fail(msg):
    sys.exit("wallpapers.json: " + msg)


def read_gbapal(path):
    d = open(P(path), "rb").read()
    out = []
    for i in range(16):
        c = d[2 * i] | d[2 * i + 1] << 8
        out.append(((c & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c >> 10 & 31) * 255 // 31))
    return out


def read_pal(path):
    """A JASC .pal (or its .gbapal) as 16 RGB triples."""
    jasc = os.path.splitext(P(path))[0] + ".pal"
    if os.path.exists(jasc):
        lines = open(jasc).read().split()
        n = int(lines[2])
        return [tuple(int(v) for v in lines[3 + 3 * i:6 + 3 * i]) for i in range(n)][:16]
    return read_gbapal(path)


def render_emerald(name):
    """One of Emerald's wallpapers as a 160x144 RGB picture (CLEAR where nothing is drawn)."""
    base = P(WALL, name)
    tiles = open(os.path.join(base, "tiles.4bpp"), "rb").read() if os.path.exists(os.path.join(base, "tiles.4bpp")) \
        else open(os.path.join(base, "frame.4bpp"), "rb").read() + open(os.path.join(base, "bg.4bpp"), "rb").read()
    tm = struct.unpack("<360H", open(os.path.join(base, "tilemap.bin"), "rb").read())
    pals = {1: read_pal(f"{WALL}/{name}/frame.gbapal"), 2: read_pal(f"{WALL}/{name}/bg.gbapal")}
    im = Image.new("RGB", (160, 144), CLEAR)
    px = im.load()
    for r in range(18):
        for c in range(20):
            e = tm[r * 20 + c]
            t, hf, vf, p = e & 0x3FF, e >> 10 & 1, e >> 11 & 1, e >> 12
            b = tiles[t * 32:t * 32 + 32]
            for y in range(8):
                for x in range(8):
                    sx, sy = (7 - x if hf else x), (7 - y if vf else y)
                    byte = b[sy * 4 + sx // 2]
                    v = byte >> 4 if sx & 1 else byte & 15
                    if v:
                        px[c * 8 + x, r * 8 + y] = pals[p][v]
    return im


def tint(im, spec, box):
    """Recolour the pixels inside box: hue set to spec['hue'] (degrees) where
    the colour has any saturation, saturation and brightness multiplied."""
    if not spec:
        return
    hue = spec.get("hue")
    sat, val = spec.get("sat", 1.0), spec.get("val", 1.0)
    grey = spec.get("colorize")  # saturation given to grey pixels (Emerald's grey CRAG)
    px = im.load()
    cache = {}
    for y in range(box[1], box[3]):
        for x in range(box[0], box[2]):
            c = px[x, y]
            if c == CLEAR:
                continue
            if c not in cache:
                h, s, v = colorsys.rgb_to_hsv(*(ch / 255 for ch in c))
                if grey is not None and s <= 0.08:
                    s = grey
                if hue is not None and s > 0.08:
                    h = (hue % 360) / 360
                s, v = min(1, s * sat), min(1, v * val)
                cache[c] = tuple(round(ch * 255) for ch in colorsys.hsv_to_rgb(h, s, v))
            px[x, y] = cache[c]


def species_icon(species):
    """Frame 1 of a POKéMON's box icon (32x32, RGBA)."""
    path = P("graphics/pokemon", *species.split("/"), "icon.png")
    if not os.path.exists(path):
        fail(f"no icon for {species}")
    ic = Image.open(path)
    pal = ic.getpalette()
    ic = ic.crop((0, 0, 32, 32))
    rgba = Image.new("RGBA", (32, 32))
    for y in range(32):
        for x in range(32):
            i = ic.getpixel((x, y))
            if i:
                rgba.putpixel((x, y), tuple(pal[3 * i:3 * i + 3]) + (255,))
    return rgba


def map_strip(spec, cache={}):
    """The title picture: a crop of a real map, shrunk by spec['scale']."""
    lay = spec["layout"]
    if lay not in cache:
        cache[lay] = render_layout.render_image(lay)
    scale = spec.get("scale", 1)
    w, h = PICTURE[2] - PICTURE[0], PICTURE[3] - PICTURE[1]
    x, y = spec["x"], spec["y"]
    crop = cache[lay].crop((x, y, x + w * scale, y + h * scale))
    if scale != 1:
        crop = crop.resize((w, h), Image.BOX)
    return crop


def quantize(im, box, colors=15):
    """Reduce box to `colors` colours (CLEAR stays transparent). Returns the
    palette (index 0 = transparent) and a dict pixel -> index."""
    region = im.crop(box)
    used = {c for c in region.get_flattened_data() if c != CLEAR}
    if len(used) <= colors:
        pal = sorted(used)
        return pal, {c: i + 1 for i, c in enumerate(pal)}
    solid = Image.new("RGB", region.size)
    pts = [c for c in region.get_flattened_data() if c != CLEAR]
    solid.putdata(pts + [pts[0]] * (region.size[0] * region.size[1] - len(pts)))
    q = solid.quantize(colors, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    qp = q.getpalette()[:3 * colors]
    pal = [tuple(qp[3 * i:3 * i + 3]) for i in range(colors)]
    def nearest(c):
        return min(range(colors), key=lambda i: sum((a - b) ** 2 for a, b in zip(c, pal[i])))
    return pal, {c: nearest(c) + 1 for c in used}


def gba(c):
    """Round a colour to what the GBA shows (5 bits a channel), so the mock matches."""
    return tuple((ch * 31 + 127) // 255 * 255 // 31 for ch in c)


def build(w):
    im = render_emerald(w["base"])
    tint(im, w.get("tint"), (0, 0, 160, 144))
    if "header" in w:
        im.paste(map_strip(w["header"]), PICTURE[:2])
    for ic in w.get("icons", []):
        tx, ty = ic["at"]
        if not (0 <= tx <= 20 - 4 and 3 <= ty + 3 <= 18 - 4):
            fail(f"{w['key']}: icon {ic['species']} at {ic['at']} is outside the box")
        sprite = species_icon(ic["species"])
        if ic.get("flip"):
            sprite = sprite.transpose(Image.FLIP_LEFT_RIGHT)
        im.paste(sprite, (tx * 8, (ty + 3) * 8), sprite)
    # Two palettes: 1 = the title strip, 2 = the box.
    pal1, map1 = quantize(im, (0, 0, 160, 24))
    pal2, map2 = quantize(im, BOX)
    pal1, pal2 = [gba(c) for c in pal1], [gba(c) for c in pal2]
    # Cut into tiles; tile 0 is blank (rows 0-2 outside the strip use it).
    tiles, index, tilemap = [bytes(64)], {bytes(64): (0, 0, 0)}, []
    px = im.load()
    for r in range(18):
        for c in range(20):
            pn, cmap = (1, map1) if r < 3 else (2, map2)
            t = bytes(cmap[px[c * 8 + x, r * 8 + y]] if px[c * 8 + x, r * 8 + y] != CLEAR else 0
                      for y in range(8) for x in range(8))
            if not any(t):
                tilemap.append(0)
                continue
            if t not in index:
                rows = [t[y * 8:y * 8 + 8] for y in range(8)]
                n = len(tiles)
                tiles.append(t)
                index[t] = (n, 0, 0)
                hf = b"".join(row[::-1] for row in rows)
                vf = b"".join(rows[::-1])
                hv = b"".join(row[::-1] for row in rows[::-1])
                for v, flips in ((hf, (1, 0)), (vf, (0, 1)), (hv, (1, 1))):
                    index.setdefault(v, (n,) + flips)
            n, hflip, vflip = index[t]
            tilemap.append(n | hflip << 10 | vflip << 11 | pn << 12)
    if len(tiles) > MAX_TILES:
        fail(f"{w['key']}: {len(tiles)} tiles (at most {MAX_TILES})")
    preview = Image.new("RGB", (160, 144), CLEAR)
    pp = preview.load()
    for r in range(18):
        for c in range(20):
            e = tilemap[r * 20 + c]
            t, hf, vf, pn = tiles[e & 0x3FF], e >> 10 & 1, e >> 11 & 1, e >> 12
            pal = pal1 if pn == 1 else pal2
            for y in range(8):
                for x in range(8):
                    v = t[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                    if v:
                        pp[c * 8 + x, r * 8 + y] = pal[v - 1]
    return tiles, tilemap, pal1, pal2, preview


def write_outputs(w, tiles, tilemap, pal1, pal2):
    d = P(OUT, w["key"].lower())
    os.makedirs(d, exist_ok=True)
    def jasc(path, pal):
        cols = [(0, 0, 0)] + pal + [(0, 0, 0)] * (15 - len(pal))
        with open(path, "w", newline="\r\n") as f:
            f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in cols))
    jasc(os.path.join(d, "frame.pal"), pal1)
    jasc(os.path.join(d, "bg.pal"), pal2)
    sheet = Image.new("P", (16 * 8, (len(tiles) + 15) // 16 * 8), 0)
    sheet.putpalette([v for c in [(0, 0, 0)] + pal1 + [(0, 0, 0)] * (15 - len(pal1)) for v in c])
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                sheet.putpixel((i % 16 * 8 + x, i // 16 * 8 + y), t[y * 8 + x])
    sheet.save(os.path.join(d, "tiles.png"), optimize=False)
    open(os.path.join(d, "tilemap.bin"), "wb").write(struct.pack("<360H", *tilemap))


def c_name(key):
    return "".join(p.capitalize() for p in key.split("_"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--mock")
    a = ap.parse_args()
    data = json.load(open(P("data/hoenn/wallpapers.json"), encoding="utf-8"))
    walls = data["wallpapers"]
    keys = [w["key"] for w in walls]
    if len(set(keys)) != len(keys):
        fail("duplicate key")
    previews = []
    for w in walls:
        if w["set"] not in SETS:
            fail(f"{w['key']}: set must be one of {SETS}")
        if len(w["name"]) > MAX_NAME:
            fail(f"{w['key']}: name longer than {MAX_NAME}")
        tiles, tilemap, pal1, pal2, preview = build(w)
        write_outputs(w, tiles, tilemap, pal1, pal2)
        previews.append((w, preview, len(tiles)))
    if FIRST_ID + len(walls) > 255:
        fail("too many wallpapers (IDs are a byte)")

    h = ["// Generated by tools/hoenn/gen_hoenn_wallpapers.py from data/hoenn/wallpapers.json.",
         "// Do not edit: change the JSON and re-run (tools/hoenn/regen_all.sh does).",
         "#ifndef GUARD_CONSTANTS_HOENN_WALLPAPERS_H", "#define GUARD_CONSTANTS_HOENN_WALLPAPERS_H", "",
         "// Wallpaper IDs (saved, one byte per box): append only, never reorder.",
         f"#define HOENN_WALLPAPER_FIRST {FIRST_ID}"]
    for i, w in enumerate(walls):
        h.append(f"#define HOENN_WALLPAPER_{w['key']} {FIRST_ID + i}")
    h += [f"#define HOENN_WALLPAPER_COUNT {len(walls)}",
          "#define HOENN_WALLPAPER_END (HOENN_WALLPAPER_FIRST + HOENN_WALLPAPER_COUNT)", "",
          "// Appended to Emerald's wallpaper enum (src/data/wallpapers.h), after WALLPAPER_FRIENDS.",
          "#define HOENN_WALLPAPER_ENUM \\"]
    h += [f"    WALLPAPER_HOENN_{w['key']}, \\" for w in walls]
    h += ["", "// The storage menu's IDs: a wallpaper's is MENU_FOREST + its wallpaper ID, so",
          "// MENU_HOENN_WP_FRIENDS (Walda's, 16) comes first. Sets go after MENU_ETCETERA.",
          "#define HOENN_WALLPAPER_MENU_ENUM \\", "    MENU_HOENN_WP_FRIENDS, \\"]
    h += [f"    MENU_HOENN_WP_{w['key']}, \\" for w in walls]
    h += ["", "#define HOENN_WALLPAPER_SET_MENU_ENUM \\"] + [f"    MENU_HOENN_SET_{s}, \\" for s in SETS]
    h += ["", "// Sets, in the order of the menu's set list (index from MENU_HOENN_SET_JOHTO_KANTO).",
          f"#define HOENN_WALLPAPER_SET_COUNT {len(SETS)}"]
    for i, s in enumerate(SETS):
        h.append(f"#define HOENN_WALLPAPER_SET_{s} {i}")
    h += ["", "#endif // GUARD_CONSTANTS_HOENN_WALLPAPERS_H", ""]
    open(P("include/constants/hoenn_wallpapers.h"), "w", newline="\n").write("\n".join(h))

    d = ["// Generated by tools/hoenn/gen_hoenn_wallpapers.py from data/hoenn/wallpapers.json.",
         "// Do not edit: change the JSON and re-run (tools/hoenn/regen_all.sh does).",
         "// Included at the end of src/data/wallpapers.h (graphics) and from src/hoenn_wallpapers.c.", ""]
    d.append("#ifdef HOENN_WALLPAPER_GRAPHICS")
    for w in walls:
        n, k = c_name(w["key"]), w["key"].lower()
        d += [f"static const u16 sWallpaperPalettes_Hoenn{n}[][16] =", "{",
              f'    INCBIN_U16("{OUT}/{k}/frame.gbapal"),',
              f'    INCBIN_U16("{OUT}/{k}/bg.gbapal"),', "};",
              f'static const u32 sWallpaperTiles_Hoenn{n}[] = INCBIN_U32("{OUT}/{k}/tiles.4bpp.smol");',
              f'static const u32 sWallpaperTilemap_Hoenn{n}[] = INCBIN_U32("{OUT}/{k}/tilemap.bin.smolTM");', ""]
    d += ["#define HOENN_WALLPAPER_ENTRIES \\"]
    d += [f"    [WALLPAPER_HOENN_{w['key']}] = WALLPAPER_ENTRY(Hoenn{c_name(w['key'])}), \\" for w in walls]
    d += ["", "#define HOENN_WALLPAPER_TITLE_COLORS \\"]
    d += [f"    [WALLPAPER_HOENN_{w['key']}] = {{RGB(7, 7, 7), RGB_WHITE}}, \\" for w in walls]
    d += ["", "#define HOENN_WALLPAPER_MENU_TEXTS \\",
          '    [MENU_HOENN_WP_FRIENDS] = COMPOUND_STRING("FRIENDS"), \\']
    d += [f'    [MENU_HOENN_WP_{w["key"]}] = COMPOUND_STRING("{w["name"]}"), \\' for w in walls]
    names = {"JOHTO_KANTO": "JOHTO-KANTO", "HOENN": "HOENN", "AWARDS": "AWARDS"}
    d += [f'    [MENU_HOENN_SET_{s}] = COMPOUND_STRING("{names[s]}"), \\' for s in SETS]
    d += ["", "#endif // HOENN_WALLPAPER_GRAPHICS", "", "#ifdef HOENN_WALLPAPER_SETS",
          "// Each set's wallpapers, in menu order (src/hoenn_wallpapers.c decides which are shown)."]
    for s in SETS:
        members = [w for w in walls if w["set"] == s]
        if s == "AWARDS":
            if len(members) > 6:
                fail("AWARDS holds at most 6 (WALDA's FRIENDS is the 7th)")
        elif not 1 <= len(members) <= 7:
            fail(f"set {s}: 1-7 wallpapers")
        d.append(f"static const u8 sHoennWallpaperSet_{c_name(s)}[] = {{"
                 + ", ".join(f"HOENN_WALLPAPER_{w['key']}" for w in members) + "};")
    d += ["", "static const u8 *const sHoennWallpaperSets[HOENN_WALLPAPER_SET_COUNT] =", "{"]
    d += [f"    [HOENN_WALLPAPER_SET_{s}] = sHoennWallpaperSet_{c_name(s)}," for s in SETS]
    d += ["};", "", "static const u8 sHoennWallpaperSetSizes[HOENN_WALLPAPER_SET_COUNT] =", "{"]
    d += [f"    [HOENN_WALLPAPER_SET_{s}] = ARRAY_COUNT(sHoennWallpaperSet_{c_name(s)})," for s in SETS]
    d += ["};", "", "// Menu names, for the news line (STR_VAR_1).",
          "static const u8 *const sHoennWallpaperNames[HOENN_WALLPAPER_COUNT] =", "{"]
    d += [f'    [HOENN_WALLPAPER_{w["key"]} - HOENN_WALLPAPER_FIRST] = COMPOUND_STRING("{w["name"]}"),' for w in walls]
    d += ["};", "", "#endif // HOENN_WALLPAPER_SETS", ""]
    open(P("src/data/hoenn_wallpapers.h"), "w", newline="\n").write("\n".join(d))

    if a.mock:
        cols = 4
        rows = (len(previews) + cols - 1) // cols
        sheet = Image.new("RGB", (cols * 170, rows * 160), (48, 48, 48))
        from PIL import ImageDraw
        dr = ImageDraw.Draw(sheet)
        for i, (w, pv, nt) in enumerate(previews):
            x, y = i % cols * 170 + 5, i // cols * 160 + 3
            sheet.paste(pv, (x, y))
            dr.text((x, y + 145), f"{w['name']} ({nt} tiles)", fill=(255, 255, 255))
        sheet = sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST)
        sheet.save(a.mock)
    print(f"gen_hoenn_wallpapers: {len(walls)} wallpapers, "
          f"{max(n for _, _, n in previews)} tiles in the largest")


if __name__ == "__main__":
    main()
