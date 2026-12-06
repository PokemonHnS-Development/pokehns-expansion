#!/usr/bin/env python3
"""montage.py OUT.png COLS FILE... : labelled grid of 240x160 screenshots (label = file stem)."""
import os, sys
from PIL import Image, ImageDraw
out, cols, files = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
W, H, L = 240, 160, 12
rows = (len(files) + cols - 1) // cols
img = Image.new("RGB", (cols * (W + 2), rows * (H + L + 2)), (30, 30, 30))
d = ImageDraw.Draw(img)
for i, f in enumerate(files):
    x, y = (i % cols) * (W + 2), (i // cols) * (H + L + 2)
    try: img.paste(Image.open(f).convert("RGB"), (x, y + L))
    except Exception: pass
    d.text((x + 2, y), os.path.splitext(os.path.basename(f))[0][:38], fill=(255, 255, 0))
img.save(out)
