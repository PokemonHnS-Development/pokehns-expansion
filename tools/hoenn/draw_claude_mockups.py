#!/usr/bin/env python3
"""Hoenn & Seek 2.2-06: mockups of Claude's overworld sprite and Celebi's shrine scene.

    tools/hoenn/draw_claude_mockups.py OUT_DIR [--edge EDGE_PNG]

Claude stands in THE HEART at the end of Pangea (hoenn-docs/2.2-plan.md, 2.2-30).
Plan section 3 asks for 2-3 sprite options beside HnS sprites for scale, and a
storyboard of the Ilex shrine scene (2.2-11), both shown to Bryan before any art
goes in. Nothing here touches the game.

Sprite options (HnS overworld sheets: 10 frames of 16x32, the order every HnS
NPC uses: down, up, side, then two walking frames each). A and B are repaints
of HnS sprites in the build, as 2.1-01's friend mockups were, so they match the
game's style and scale; C is drawn here.

  A  THE GARDENER   HnS's SCIENTIST (M): a cream coat over a clay-orange shirt,
                    warm brown hair. Reads as a friendly researcher.
  B  THE WANDERER   HnS's SCIENTIST (F): long dark-brown hair, a clay-orange coat.
  C  THE SPARK      no person at all: a small warm light that hovers and pulses
                    (a soft four-point glow, 16x16, bobbing a pixel).

Claude gets a palette of its own (lanes doc: the palette tag after 0x119F), so
the repaints don't have to fit the shared NPC palette.

Writes:
  claude_options.png   the three options (down, up, side, a walking frame) beside
                       GOLD and CELEBI from the build, at 4x
  claude_<a|b|c>.png   each option's full 10-frame sheet (indexed, 16 colours)
  shrine_storyboard.png  the Ilex shrine scene in four panels, drawn on the real
                       map (render_layout.py) with the real sprites; the landing
                       panel uses lane B's THE EDGE mockup (--edge, from 2.2-05)
"""
import argparse
import os
import sys

from PIL import Image, ImageDraw

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render_layout import render_image  # noqa: E402

PEOPLE = os.path.join(ROOT, "graphics/object_events/pics/people")
CELEBI = os.path.join(ROOT, "graphics/pokemon/celebi/overworld.png")
GOLD = os.path.join(PEOPLE, "gold/walking_hns.png")

CLAY = (217, 119, 87)        # Claude's warm orange
CLAY_DARK = (156, 74, 52)
CLAY_DEEP = (96, 40, 28)
CREAM = (250, 240, 222)
CREAM_SHADE = (222, 204, 178)


def load(path):
    im = Image.open(path)
    assert im.mode == "P", path
    return im.copy()


def set_pal(im, colours):
    pal = im.getpalette()[:48]
    pal += [0] * (48 - len(pal))
    for i, c in colours.items():
        pal[3 * i:3 * i + 3] = list(c)
    im.putpalette(pal + [0] * (768 - len(pal)))


def rgba(im):
    """Index 0 is transparent in every overworld sheet."""
    out = im.convert("RGBA")
    px, src = out.load(), im.load()
    for y in range(im.height):
        for x in range(im.width):
            if src[x, y] == 0:
                px[x, y] = (0, 0, 0, 0)
    return out


# ---------------------------------------------------------------- A
def gardener():
    im = load(os.path.join(PEOPLE, "scientist_m_hns.png"))
    set_pal(im, {
        5: (176, 120, 84), 6: (124, 78, 52), 7: (66, 38, 26),     # hair: warm brown
        14: CREAM, 11: CREAM_SHADE,                               # coat
        12: CLAY, 13: CLAY_DARK,                                  # shirt and trousers
    })
    return im


# ---------------------------------------------------------------- B
def wanderer():
    im = load(os.path.join(PEOPLE, "scientist_f_hns.png"))
    set_pal(im, {
        2: (52, 36, 32), 3: (84, 60, 50), 4: (128, 96, 82),      # hair: dark brown
        15: CLAY, 12: CLAY_DARK, 13: CLAY_DEEP,                    # coat
    })
    return im


# ---------------------------------------------------------------- C
SPARK = [  # 16x16; . clear, o outline, c clay, l light, w white core
    "................",
    ".......o........",
    ".......co.......",
    "......oclo......",
    "......olco......",
    ".....oclwco.....",
    "..oocclwwlccoo..",
    "oolllwwwwwwllloo",
    "..oocclwwlccoo..",
    ".....oclwco.....",
    "......oclo......",
    "......olco......",
    ".......co.......",
    ".......o........",
    "................",
    "................",
]


def spark():
    pal = {".": 0, "o": 1, "c": 2, "l": 3, "w": 4}
    im = Image.new("P", (160, 32), 0)
    set_pal(im, {0: (115, 197, 164), 1: CLAY_DEEP, 2: CLAY, 3: (246, 182, 140), 4: (255, 248, 236),
                 5: (240, 160, 120)})
    px = im.load()
    for f in range(10):
        bob = (0, 1, 0, 1, 0, 1, 0, 1, 0, 1)[f]          # hovers a pixel up and down
        small = f % 2 == 1                                 # every other frame the glow pulls in
        for y, row in enumerate(SPARK):
            for x, ch in enumerate(row):
                i = pal[ch]
                if small and ch == "l" and abs(x - 7.5) + abs(y - 7) > 5:
                    i = 2
                if i:
                    px[f * 16 + x, 12 + y - bob] = i
        # a soft halo under it on the ground
        for x in (5, 6, 7, 8, 9, 10):
            px[f * 16 + x, 30] = 5
    return im


# ---------------------------------------------------------------- sheets
def frame(sheet, i, w=16):
    return rgba(sheet).crop((i * w, 0, i * w + w, sheet.height))


def options_sheet(opts, out):
    gold, celebi = load(GOLD), load(CELEBI)
    cell, scale = 40, 4
    cols = [("GOLD (you)", [frame(gold, i) for i in (0, 1, 2, 3)])]
    cols += [(name, [frame(sh, i) for i in (0, 1, 2, 3)]) for name, sh in opts]
    cols += [("CELEBI", [frame(celebi, i, 32) for i in (0, 2, 4, 1)])]
    W = sum(max(f.width for f in fr) * 4 + 16 for _, fr in cols)
    img = Image.new("RGB", (W * scale // 2 + 20, 32 * scale // 2 + 56), (112, 168, 112))
    d = ImageDraw.Draw(img)
    x = 10
    for name, frames in cols:
        d.text((x, 6), name, fill=(255, 255, 255))
        fx = x
        for f in frames:
            big = f.resize((f.width * scale // 2, f.height * scale // 2), Image.NEAREST)
            img.paste(big, (fx, 24), big)
            fx += big.width + 4
        x = fx + 18
    d.text((10, img.height - 22), "down, up, side, walking  (2x; the game shows them at 1x)", fill=(255, 255, 255))
    img = img.resize((img.width * 2, img.height * 2), Image.NEAREST)
    img.save(out)


# ---------------------------------------------------------------- storyboard
def map_crop(cx, cy):
    """The 15x10-tile screen around tile (cx, cy), as the GBA camera shows it."""
    m = render_image("LAYOUT_ILEX_FOREST_HNS")
    x0, y0 = (cx - 7) * 16, (cy - 4) * 16 - 8
    return m.crop((x0, y0, x0 + 240, y0 + 160)).convert("RGBA")


def put(scene, sprite, tx, ty, cx, cy, dy=0):
    """Put a sprite whose feet are on tile (tx, ty) into a screen centred on (cx, cy)."""
    x = (tx - cx + 7) * 16 + (16 - sprite.width) // 2
    y = (ty - cy + 4) * 16 - 8 + 16 - sprite.height + dy
    scene.alpha_composite(sprite, (max(x, 0), max(y, 0)))


def glow(scene, tx, ty, cx, cy, r, colour=(255, 236, 170)):
    layer = Image.new("RGBA", scene.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(layer)
    x = (tx - cx + 7) * 16 + 8
    y = (ty - cy + 4) * 16 - 8 + 8
    for k in range(r, 0, -2):
        d.ellipse((x - k, y - k, x + k, y + k), fill=colour + (int(70 * (1 - k / r)) + 20,))
    scene.alpha_composite(layer)


def storyboard(edge_png, out):
    gold, celebi = load(GOLD), load(CELEBI)
    you_up, you_down = frame(gold, 1), frame(gold, 0)
    cel = frame(celebi, 0, 32)
    # The shrine is solid at Ilex (32,35-36); HnS's own Celebi appears on (32,37)
    # in front of it, so here you stand a step back, on (32,38).
    cx, cy = 32, 38
    sy = 1  # sprites are drawn one tile lower than their tile: the render's camera sits a tile high
    panels = []

    p = map_crop(cx, cy)
    put(p, you_up, 32, 38 + sy, cx, cy)
    glow(p, 32, 35 + sy, cx, cy, 16)
    panels.append((p, "1. Everything done: the shrine glows. You check it."))

    p = map_crop(cx, cy)
    glow(p, 32, 37 + sy, cx, cy, 22, (200, 255, 200))
    put(p, cel, 32, 37 + sy, cx, cy, dy=-4)
    put(p, you_up, 32, 38 + sy, cx, cy)
    panels.append((p, "2. CELEBI comes out of the shrine and looks at you."))

    p = map_crop(cx, cy)
    for (tx, ty) in ((31, 38), (33, 38), (32, 37)):
        put(p, cel, tx, ty + sy, cx, cy, dy=-8)
    put(p, you_up, 32, 38 + sy, cx, cy)
    white = Image.new("RGBA", p.size, (255, 255, 255, 150))
    p.alpha_composite(white)
    panels.append((p, "3. It circles you; the forest fades to white."))

    if edge_png and os.path.exists(edge_png):
        e = Image.open(edge_png).convert("RGBA")
        s = e.width // 64                     # the mockup's pixels per tile
        ecx, ecy = 27, 47                    # the glade where the path ends
        x0, y0 = (ecx - 7) * 16, (ecy - 4) * 16 - 8
        p = e.resize((e.width * 16 // s, e.height * 16 // s), Image.NEAREST).crop((x0, y0, x0 + 240, y0 + 160))
        put(p, you_down, 27, 47, ecx, ecy)
        put(p, cel, 28, 47, ecx, ecy, dy=-6)
        caption = "4. You land in THE EDGE's glade. CELEBI stays here: talk to it to go home."
    else:
        p = Image.new("RGBA", (240, 160), (120, 180, 120, 255))
        caption = "4. You land at THE EDGE (lane B's mockup not found)."
    panels.append((p, caption))

    W, H = 240 * 2, 160 * 2
    sheet = Image.new("RGB", (W * 2 + 30, (H + 40) * 2 + 20), (32, 32, 40))
    d = ImageDraw.Draw(sheet)
    for i, (img, cap) in enumerate(panels):
        x, y = 10 + (i % 2) * (W + 10), 10 + (i // 2) * (H + 40)
        sheet.paste(img.convert("RGB").resize((W, H), Image.NEAREST), (x, y))
        d.text((x, y + H + 8), cap, fill=(240, 240, 240))
    sheet.save(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--edge", help="lane B's THE EDGE mockup (hoenn-docs/2.2-mockups/edge.png)")
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    opts = [("A  GARDENER", gardener()), ("B  WANDERER", wanderer()), ("C  SPARK", spark())]
    for name, sh in opts:
        sh.save(os.path.join(a.out, "claude_%s.png" % name[0].lower()))
    options_sheet(opts, os.path.join(a.out, "claude_options.png"))
    edge = a.edge or os.path.join(ROOT, "hoenn-docs/2.2-mockups/edge.png")
    storyboard(edge, os.path.join(a.out, "shrine_storyboard.png"))


if __name__ == "__main__":
    main()
