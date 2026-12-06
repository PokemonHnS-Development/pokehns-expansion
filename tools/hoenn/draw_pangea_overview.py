#!/usr/bin/env python3
"""Hoenn & Seek 2.2-05: the Pangea overview (plan section 4.1), one picture.

    draw_pangea_overview.py [OUT.png]      default hoenn-docs/2.2-mockups/overview.png

Places the twelve biomes on the ring of the plan's layout, each as a thumbnail
of its mockup (hoenn-docs/2.2-mockups/<biome>.png, from gen_pangea_mockups.py)
or, until it has one, a coloured box. Lines are the joins (edge triggers);
the DEEP is reached by Dive from THE SHORE, THE HEART through the SUNKEN RUINS.
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MOCK = os.path.join(ROOT, "hoenn-docs/2.2-mockups")
CELL, GAP = 260, 90
# (file, name, column, row, colour of its box)
BIOMES = [
    ("frost", "FROSTREACH", 1, 0, (200, 220, 240)),
    ("ember", "EMBER PEAKS", 0, 1, (200, 110, 80)),
    ("highlands", "HIGHLANDS", 1, 1, (200, 200, 160)),
    ("dunes", "DUNE SEA", 2, 1, (230, 210, 140)),
    ("forest", "OLD FOREST", 0, 2, (110, 170, 90)),
    ("caverns", "CAVERNS", 1, 2, (120, 110, 100)),
    ("ruins", "SUNKEN RUINS", 2, 2, (170, 160, 130)),
    ("heart", "THE HEART", 3, 2, (240, 200, 230)),
    ("edge", "THE EDGE", 0, 3, (140, 210, 150)),
    ("riverlands", "RIVERLANDS", 1, 3, (110, 170, 210)),
    ("shore", "THE SHORE", 2, 3, (240, 230, 180)),
    ("deep", "THE DEEP", 2, 4, (60, 90, 160)),
]
JOINS = [("frost", "highlands"), ("ember", "highlands"), ("highlands", "dunes"), ("highlands", "caverns"),
         ("forest", "caverns"), ("caverns", "ruins"), ("ruins", "heart"), ("forest", "edge"),
         ("edge", "riverlands"), ("riverlands", "shore"), ("ruins", "shore"), ("shore", "deep")]
NOTES = {("ruins", "heart"): "gate", ("shore", "deep"): "Dive", ("edge", "riverlands"): ""}


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(MOCK, "overview.png")
    W, H = 4 * CELL + 3 * GAP + 80, 5 * CELL + 4 * GAP + 120
    im = Image.new("RGB", (W, H), (250, 250, 246))
    d = ImageDraw.Draw(im)
    try:
        f = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 18)
        fs = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 14)
        ft = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 26)
    except OSError:
        f = fs = ft = None
    d.text((40, 20), "Pangea: the twelve biomes (working names, 2.2-05)", fill="black", font=ft)
    box = {}
    for key, name, c, r, col in BIOMES:
        x, y = 40 + c * (CELL + GAP), 80 + r * (CELL + GAP)
        box[key] = (x, y)
    for a, b in JOINS:
        (xa, ya), (xb, yb) = box[a], box[b]
        ca, cb = (xa + CELL // 2, ya + CELL // 2), (xb + CELL // 2, yb + CELL // 2)
        d.line([ca, cb], fill=(120, 120, 120), width=6)
        if NOTES.get((a, b)):
            d.text(((ca[0] + cb[0]) // 2 + 8, (ca[1] + cb[1]) // 2 - 8), NOTES[(a, b)], fill=(60, 60, 60), font=fs)
    for key, name, c, r, col in BIOMES:
        x, y = box[key]
        png = os.path.join(MOCK, key + ".png")
        d.rectangle([x - 3, y - 3, x + CELL + 3, y + CELL + 3], fill=(60, 60, 60))
        if os.path.exists(png):
            t = Image.open(png).convert("RGB")
            t.thumbnail((CELL, CELL), Image.LANCZOS)
            d.rectangle([x, y, x + CELL, y + CELL], fill=(40, 40, 40))
            im.paste(t, (x + (CELL - t.width) // 2, y + (CELL - t.height) // 2))
            tag = ""
        else:
            d.rectangle([x, y, x + CELL, y + CELL], fill=col)
            tag = "(mockup to come)"
        d.rectangle([x, y + CELL - 30, x + CELL, y + CELL], fill=(0, 0, 0))
        d.text((x + 8, y + CELL - 26), name, fill="white", font=f)
        if tag:
            d.text((x + 8, y + 8), tag, fill=(40, 40, 40), font=fs)
    d.text((40, H - 34), "Lines are the ways between biomes (edge triggers). You land at THE EDGE; the heart opens once every biome is visited.",
           fill=(60, 60, 60), font=fs)
    im.save(out)
    print("overview:", out)


if __name__ == "__main__":
    main()
