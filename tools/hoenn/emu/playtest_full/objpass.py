import sys, os, json, subprocess
sys.path.insert(0, "/home/user/hoenn-and-seek/tools/hoenn/emu/playtest_full")
import fp
from pt import map_of
from PIL import Image, ImageDraw
state, outdir = sys.argv[1], sys.argv[2]
mode = sys.argv[3]  # day/night
os.makedirs(outdir, exist_ok=True)
d = json.load(open("full/newobjs.json"))["new"]
bymap = {}
for m, idx, gfx, x, y, scr, flag in d:
    if mode == "night" and "NIGHT" not in flag: continue
    if mode == "day" and "NIGHT_POKEMON" in flag: continue
    bymap.setdefault(m, []).append((x, y, gfx.split("SPECIES_")[-1].replace("OBJ_EVENT_GFX_", ""), scr.replace("HoennSeek_EventScript_", ""), flag))
views = []
for m, objs in sorted(bymap.items()):
    left = list(objs)
    while left:
        x0, y0 = left[0][0], left[0][1]
        grp = [o for o in left if abs(o[0] - x0) <= 6 and 0 <= o[1] - y0 <= 5 or (o[0], o[1]) == (x0, y0)]
        left = [o for o in left if o not in grp]
        cx = (min(o[0] for o in grp) + max(o[0] for o in grp)) // 2
        cy = max(o[1] for o in grp) + 2
        views.append((m, cx, cy, grp))
print(len(views), "views")
jobs = []
for i, (m, cx, cy, grp) in enumerate(views):
    try: g, n = map_of(m)
    except Exception as e: print("nomap", m); continue
    jobs.append((i, m, g, n, cx, cy, grp, os.path.join(outdir, f"{i:04d}_{m}.png")))
for k in range(0, len(jobs), 14):
    c = [f"loadstate {state}"]
    for i, m, g, n, cx, cy, grp, f in jobs[k:k + 14]:
        c += fp.warp_cmds(g, n, cx, cy, f, 280)
    subprocess.run(["./harness", "pt.gba"], input="\n".join(c) + "\n", capture_output=True, text=True, timeout=1200)
meta = []
for i, m, g, n, cx, cy, grp, f in jobs:
    if not os.path.exists(f): continue
    im = Image.open(f).convert("RGB"); dr = ImageDraw.Draw(im)
    for (x, y, gfx, scr, flag) in grp:
        sx, sy = 112 + (x - cx) * 16, 72 + (y - cy) * 16
        dr.rectangle((sx - 1, sy - 17, sx + 16, sy + 16), outline=(255, 0, 0))
    im.save(f.replace(".png", "_a.png"))
    meta.append([i, m, cx, cy, [[x, y, gfx, scr, flag] for (x, y, gfx, scr, flag) in grp], f.replace(".png", "_a.png")])
json.dump(meta, open(os.path.join(outdir, "meta.json"), "w"), indent=0)
