#!/usr/bin/env python3
"""Hoenn & Seek 2.2-30: put CLAUDE's overworld sprite into the game.

Reads hoenn-docs/2.2-mockups/claude/claude_c.png (2.2-06's option C, the Spark,
which Bryan picked on Nov 29; drawn by tools/hoenn/draw_claude_mockups.py) and
writes graphics/hoenn/claude/claude_overworld.png: the 10 frames of 16x32
stacked vertically, as install_friend_sprites.py does for the friends, so the
plain png -> 4bpp rule keeps each frame's tiles together. Index 0 (the mockup's
garden green) is the transparent colour.

The frames alternate: even ones are the light high and wide, odd ones a pixel
lower with the glow pulled in. CLAUDE uses MOVEMENT_TYPE_WALK_IN_PLACE_DOWN, so
the walking-down animation (frames 3, 0, 4, 0) is the hover and pulse.

Usage: tools/hoenn/install_claude_sprite.py   (no arguments)
"""
import os

from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
SRC = os.path.join(ROOT, "hoenn-docs/2.2-mockups/claude/claude_c.png")
OUT = os.path.join(ROOT, "graphics/hoenn/claude/claude_overworld.png")
FRAMES = 10


def main():
    sheet = Image.open(SRC)
    assert sheet.mode == "P", f"{SRC}: needs an indexed PNG"
    assert sheet.size == (16 * FRAMES, 32), f"{SRC}: {sheet.size}"
    assert max(sheet.tobytes()) < 16, f"{SRC}: uses more than 16 colours"
    tall = Image.new("P", (16, 32 * FRAMES), 0)
    for f in range(FRAMES):
        tall.paste(sheet.crop((16 * f, 0, 16 * f + 16, 32)), (0, 32 * f))
    out = Image.frombytes("P", tall.size, tall.tobytes())
    out.putpalette(sheet.getpalette()[:48])
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    out.save(OUT, bits=4)
    print(f"CLAUDE: {FRAMES} overworld frames -> {os.path.relpath(OUT, ROOT)}")


if __name__ == "__main__":
    main()
