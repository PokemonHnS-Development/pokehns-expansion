#!/usr/bin/env python3
"""Hoenn & Seek 2.3 P11: OFFICER JENNY's sprites, from the artists' sheets.

Credits (the artists allow use with credit; CREDITS.md and the credits pages
list them too):
  trainer sprite    ginzhio (DeviantArt), "Officer Jenny (Rocky) Pokemon Gen 3
                    trainer sprite"
  overworld sprite  Teraneck (DeviantArt), compiled from kalarie's work

Sources, committed as they were downloaded: hoenn-docs/2.3-mockups/jenny/
  jenny_trainer_ginzhio.png     64x64 drawn at 3x, 36 colours on a flat
                                light-blue backdrop
  jenny_overworld_teraneck.png  16 frames of 16x24 drawn at 2x: rows down,
                                left, right, up; columns stand, step, stand,
                                step; 15 colours + transparent (index 16)

Writes graphics/hoenn/jenny/:
  jenny_front_pic.png   64x64, 15 colours + transparent (index 0). The 36
                        colours are merged by hand (GROUPS below): the blacks
                        and the near-black slates; the skin outline with the
                        dark reds; the light-blue shirt with the gloves' grey
                        shading (one blue-grey). Every other colour is kept.
  jenny_overworld.png   9 frames of 16x32 stacked vertically, in the order
                        HnS's 16x32 NPCs use (sAnimTable_Standard): face
                        down, up, left, walk down x2, up x2, left x2 (right is
                        left mirrored). Each 16x24 frame sits 8 pixels down,
                        so her feet are on row 30 like HnS's officer.

Usage: tools/hoenn/install_jenny_sprites.py   (no arguments)
"""
import os

from PIL import Image

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC = os.path.join(ROOT, "hoenn-docs/2.3-mockups/jenny")
OUT = os.path.join(ROOT, "graphics/hoenn/jenny")

BACKDROP = (139, 197, 219)
# (palette colour, original colours it stands for); index = place + 1.
GROUPS = [
    ((0, 0, 0), [(21, 30, 32), (25, 25, 41), (28, 39, 27), (28, 43, 47)]),
    ((40, 41, 87), [(48, 51, 67), (48, 65, 79)]),
    ((57, 59, 123), []),
    ((91, 93, 180), []),
    ((3, 68, 75), []),
    ((18, 111, 93), []),
    ((71, 162, 135), [(89, 170, 168)]),
    ((120, 56, 48), [(104, 72, 72), (120, 88, 80), (112, 88, 72), (125, 83, 36), (125, 45, 27), (152, 53, 54)]),
    ((192, 136, 104), []),
    ((232, 176, 144), []),
    ((248, 216, 200), [(243, 242, 192)]),
    ((220, 69, 55), [(172, 45, 78)]),
    ((228, 188, 57), []),
    ((176, 204, 220), [(158, 216, 231), (200, 204, 215), (205, 207, 222), (200, 200, 216),
                       (161, 166, 179), (106, 108, 114), (225, 230, 243)]),
    ((248, 248, 248), [(239, 242, 249)]),
]
# HnS frame -> (row, column) of the source sheet.
FRAMES = [(0, 0), (3, 0), (1, 0), (0, 1), (0, 3), (3, 1), (3, 3), (1, 1), (1, 3)]
SOURCE_TRANSPARENT = 16
DROP = 8


def save16(im, path):
    out = Image.frombytes("P", im.size, im.tobytes())
    out.putpalette(im.getpalette()[:48])
    out.save(path, bits=4)


def front_pic():
    src = Image.open(os.path.join(SRC, "jenny_trainer_ginzhio.png")).convert("RGB")
    assert src.size == (192, 192)
    small = src.resize((64, 64), Image.NEAREST)
    index = {BACKDROP: 0}
    for i, (colour, members) in enumerate(GROUPS):
        for c in [colour] + members:
            index[c] = i + 1
    px = [small.getpixel((x, y)) for y in range(64) for x in range(64)]
    missing = {p for p in px if p not in index}
    assert not missing, f"colours with no group: {missing}"
    out = Image.new("P", (64, 64))
    out.putdata([index[p] for p in px])
    pal = list(BACKDROP)
    for colour, _ in GROUPS:
        pal += list(colour)
    out.putpalette(pal)
    save16(out, os.path.join(OUT, "jenny_front_pic.png"))


def overworld():
    src = Image.open(os.path.join(SRC, "jenny_overworld_teraneck.png"))
    assert src.mode == "P" and src.size == (128, 192)
    sheet = src.resize((64, 96), Image.NEAREST)
    data = bytes(0 if b == SOURCE_TRANSPARENT else b for b in sheet.tobytes())
    assert max(data) < 16
    sheet = Image.frombytes("P", sheet.size, data)
    pal = src.getpalette()[:48]
    pal[0:3] = list(BACKDROP)
    tall = Image.new("P", (16, 32 * len(FRAMES)), 0)
    for f, (r, c) in enumerate(FRAMES):
        tall.paste(sheet.crop((16 * c, 24 * r, 16 * c + 16, 24 * r + 24)), (0, 32 * f + DROP))
    tall.putpalette(pal)
    save16(tall, os.path.join(OUT, "jenny_overworld.png"))


def main():
    os.makedirs(OUT, exist_ok=True)
    front_pic()
    overworld()
    print("jenny: front pic (15 colours) + 9 overworld frames")


if __name__ == "__main__":
    main()
