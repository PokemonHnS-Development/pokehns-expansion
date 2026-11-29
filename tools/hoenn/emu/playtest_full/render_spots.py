#!/usr/bin/env python3
"""Full playtest: contact sheets of flagged object spots (from placement_audit.py).

    render_spots.py AUDIT.json OUTPREFIX [--per 20] [--filter new]

Each cell is a 9x7-tile crop of the map (offline render: metatile layers only, no
day/night tint) with the object's tile outlined in red and other objects in yellow,
labelled with its number, map, sprite and flags. A sheet's cell numbers match the
list it prints, so a finding can be cited as "sheet 3 #12".
"""
import json, os, sys
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
import render_layout as RL

def main():
    recs = json.load(open(sys.argv[1])); pre = sys.argv[2]
    per = int(sys.argv[sys.argv.index("--per") + 1]) if "--per" in sys.argv else 20
    cache = {}
    cells = []
    for n, r in enumerate(recs):
        m = r["map"]
        if m not in cache:
            md = json.load(open(os.path.join(ROOT, f"data/maps/{m}/map.json")))
            try: cache[m] = (RL.render_image(md["layout"]), md)
            except Exception as ex: print("render fail", m, ex); cache[m] = (None, md)
        img, md = cache[m]
        if img is None: continue
        cw, ch = 9, 7
        x0, y0 = (r["x"] - cw // 2) * 16, (r["y"] - ch // 2) * 16
        crop = Image.new("RGB", (cw * 16, ch * 16), (0, 0, 0))
        crop.paste(img.crop((x0, y0, x0 + cw * 16, y0 + ch * 16)), (0, 0))
        d = ImageDraw.Draw(crop)
        for o in md.get("object_events") or []:
            ox, oy = o.get("x", 0) * 16 - x0, o.get("y", 0) * 16 - y0
            if 0 <= ox < cw * 16 and 0 <= oy < ch * 16 and (o.get("x"), o.get("y")) != (r["x"], r["y"]):
                d.rectangle((ox + 4, oy + 4, ox + 11, oy + 11), outline=(255, 230, 0))
        cx, cy = (cw // 2) * 16, (ch // 2) * 16
        d.rectangle((cx, cy, cx + 15, cy + 15), outline=(255, 0, 0), width=2)
        crop = crop.resize((crop.width * 2, crop.height * 2), Image.NEAREST)
        lab = Image.new("RGB", (crop.width, 30), (255, 255, 255))
        dl = ImageDraw.Draw(lab)
        g = r["gfx"].replace("OBJ_EVENT_GFX_", "").replace("MON_BASE+SPECIES_", "")
        dl.text((2, 1), f"#{n} {m[:30]} ({r['x']},{r['y']})", fill=0)
        dl.text((2, 15), f"{g[:18]} {','.join(r['flags'])}", fill=(180, 0, 0))
        cell = Image.new("RGB", (crop.width, crop.height + 30), (255, 255, 255))
        cell.paste(lab, (0, 0)); cell.paste(crop, (0, 30))
        cells.append(cell)
    cols = 5
    for s in range(0, len(cells), per):
        ch_ = cells[s:s + per]; W, H = ch_[0].width, ch_[0].height
        rows = (len(ch_) + cols - 1) // cols
        sheet = Image.new("RGB", (cols * (W + 4), rows * (H + 4)), (40, 40, 40))
        for i, c in enumerate(ch_): sheet.paste(c, ((i % cols) * (W + 4), (i // cols) * (H + 4)))
        sheet.save(f"{pre}_{s // per + 1:02d}.png")
    print(len(cells), "cells")

if __name__ == "__main__":
    main()
