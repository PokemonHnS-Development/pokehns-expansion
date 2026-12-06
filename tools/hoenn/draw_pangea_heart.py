#!/usr/bin/env python3
"""Hoenn & Seek 2.2-30: draws THE HEART (Aidan's approved redesign, Nov 30).

    draw_pangea_heart.py OP_JSON_OUT

Writes data/hoenn/pangea/mockups/heart.json's rows (full resolution: an oval moat drawn tile by tile,
its west arms following the winding path) and the Pangea_Heart_hoenn entry's one grid op in
data/hoenn/composed_maps.json (the sand path, standing stones, flower ring, trees, tufts, pools).
Then run gen_pangea_mockups.py heart and gen_hoenn_composed_maps.py (regen_all.sh does).
It prints BAD/NEAR if a stamp lands on water or trees, or next to water.
"""
import json, math, os, sys
# the moat: outer and inner ellipse radii (x, y); argv 2-5 override them for trying shapes
OA, OB, IA, IB = [float(v) for v in sys.argv[2:6]] if len(sys.argv) > 5 else (19.5, 14.8, 15.5, 10.6)
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..") + "/"
rows = [
"TTTTTTTTTTTTTTTTTTTTTTTTTTTT",
"TTTTTTTTTT,,,TTTTTTT,,TTTTTT",
"TTTTTT,,ff.....f,,,,..,,TTTT",
"TTTT,,f.....ff.......f.,TTTT",
"TTT,,.....~~~~~~~~.....f,TTT",
"TT,,f...~~~~~~~~~~~~~....,TT",
"TT,f...~~~~......~~~~~...,TT",
"T,,...~~~...........~~~..,TT",
"T,f...~~.............~~~.f,T",
"T,....~~.............~~~..,T",
"T,,...~~.............~~~~.,T",
"......................~~~..T",
"......................~~~.,T",
"T,f...~~.............~~~~f,T",
"T,,....~~............~~~.,,T",
"TT,....~~~..........~~~..,TT",
"TT,f....~~~~......~~~~..f,TT",
"TTT,,....~~~~~~~~~~~...f,TTT",
"TTTT,,ff....~~~~~.....,,TTTT",
"TTTTTT,,,ff......fff,,,TTTTT",
"TTTTTTTT,,,,,,,,,,,TTTTTTTTT",
]
rows = [r + "T" * (28 - len(r)) if len(r) < 28 else r for r in rows]
for i, r in enumerate(rows): assert len(r) == 28, (i, len(r))
W, H = 56, 42
# the processional way winds from the gate to the stone ring (Aidan: "a bit more winding")
sand = set()
def seg(x0, x1, y0, y1):
    for yy in range(y0, y1 + 1):
        for xx in range(x0, x1 + 1): sand.add((xx, yy))
AMP, HALF = 3.4, 1.35
pts = [(t / 20.0, 24.0 - (AMP * math.sin(math.pi * (t / 20.0 - 2) / 8.0) if 2 <= t / 20.0 < 18 else 0)) for t in range(0, 22 * 20 + 1)]
for yy in range(14, 32):
    for xx in range(0, 23):
        if min((xx + 0.5 - px) ** 2 + (yy + 0.5 - py) ** 2 for px, py in pts) <= HALF * HALF:
            sand.add((xx, yy))
for xx in range(0, 3): sand.update({(xx, 23), (xx, 24)})
changed = True
while changed:  # no 1-thick sand: Emerald's pieces need two rows and two columns
    changed = False
    for (xx, yy) in list(sand):
        n, s_ = (xx, yy - 1) in sand, (xx, yy + 1) in sand
        w, e = (xx - 1, yy) in sand or xx == 0, (xx + 1, yy) in sand
        if (not n and not s_) or (not w and not e):
            sand.discard((xx, yy)); changed = True
# full resolution, and the moat redrawn as a smooth ring (Aidan: the edges were jagged)
full = [[rows[y // 2][x // 2] for x in range(W)] for y in range(H)]
for y in range(H):
    for x in range(W):
        if full[y][x] == "~": full[y][x] = "."
MCX, MCY = 28.5, 23.0
def inside(x, y, a, b, cx=MCX, cy=MCY): return ((x + 0.5 - cx) / a) ** 2 + ((y + 0.5 - cy) / b) ** 2 <= 1
for y in range(H):
    for x in range(W):
        if inside(x, y, OA, OB, 28.3, 23.4) and not inside(x, y, IA, IB, 28.9, 22.7):
            full[y][x] = "~"
# the moat's west arms run on beside the path, so it winds between the waters (Aidan)
def sand_dist(x, y):
    return min(max(abs(x - sx), abs(y - sy)) for sx, sy in sand)
for y in range(H):
    for x in range(5, 22):
        if full[y][x] in ".f," and 2 <= sand_dist(x, y) <= 5 and not inside(x, y, IA - 1, IB - 1, 28.9, 22.7):
            full[y][x] = "~"
# the water comes up to the path, one strip of grass between (Aidan: "closer to the path")
for y in range(H):
    for x in range(W):
        if full[y][x] == "~" and any((x + dx, y + dy) in sand for dx in range(-1, 2) for dy in range(-1, 2)):
            full[y][x] = "."
changed = True
while changed:  # no water one tile thick: there are no banks for it
    changed = False
    for y in range(1, H - 1):
        for x in range(1, W - 1):
            if full[y][x] == "~" and ((full[y-1][x] != "~" and full[y+1][x] != "~") or (full[y][x-1] != "~" and full[y][x+1] != "~")):
                full[y][x] = "."; changed = True
    for y in range(1, H - 1):  # and no lone grass tile poking into the water
        for x in range(1, W - 1):
            if full[y][x] == "." and sum(full[y + dy][x + dx] == "~" for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0))) >= 3 and not any((x + a, y + b) in sand for a in (-1, 0, 1) for b in (-1, 0, 1)):
                full[y][x] = "~"; changed = True
rows = ["".join(r) for r in full]
ov = [[" "] * W for _ in range(H)]
def put(x, y, s):
    for j, line in enumerate(s.split("/")):
        for i, ch in enumerate(line):
            if ch != " ": ov[y + j][x + i] = ch
sandpiece = {}
for (xx, yy) in sand:
    n, s_, w, e = (xx, yy - 1) in sand, (xx, yy + 1) in sand, (xx - 1, yy) in sand or xx == 0, (xx + 1, yy) in sand
    sandpiece[(xx, yy)] = ("7" if not w else "9" if not e else "8") if not n else ("1" if not w else "3" if not e else "2") if not s_ else ("4" if not w else "6" if not e else "5")
# flowers tucked into the bends
put(3, 20, "ff f"); put(13, 22, " f/ff"); put(2, 27, "ff/fff"); put(16, 21, "f/ff"); put(18, 28, "ff"); 
# two stones stand where the way reaches the island, like gate posts
put(20, 20, "AB/CD"); put(20, 27, "AB/CD")
# CLAUDE's circle: seven standing stones round a double ring of flowers, open to the west
CX, CY = 28, 23
for (sx, sy) in [(27, 14), (33, 15), (36, 20), (35, 26), (30, 30), (24, 29), (22, 15)]:
    put(sx, sy, "AB/CD")
ring = ["    fffff    ",
        "  ff fff ff  ",
        " f ff   ff f ",
        " ff       ff ",
        "          ff ",
        " ff       ff ",
        " f ff   ff f ",
        "  ff fff ff  ",
        "    fffff    "]
for j, line in enumerate(ring):
    for i, ch in enumerate(line):
        if ch != " ": ov[CY - 4 + j][CX - 6 + i] = ch
# lone trees on the island and out in the meadow
for (tx, ty) in [(39, 17), (22, 27), (38, 26)]:
    put(tx, ty, "t/T/u")
for (tx, ty) in [(51, 20), (35, 4)]:
    put(tx, ty, "tt/TT/uu")
# tufts of tall grass
put(36, 17, ",,/,,,")
put(27, 30, " ,,/,,,")
# loose flower patches in the outer meadow
put(11, 8, "ff/ fff/  f")
put(20, 6, " ff/fff")
put(46, 12, "f/ff/ f")
put(40, 36, "ff f/ fff")
put(17, 37, "fff/ ff")
# reflecting pools on the island and in the meadow
put(20, 16, "qe/zc")
put(43, 7, "qe/zc")
put(46, 33, "qe/zc")
for (xx, yy), ch in sandpiece.items():
    assert ov[yy][xx] not in "ABCDtTu", ("path under a stone or tree", xx, yy)
    ov[yy][xx] = ch
bad = [(x, y, ov[y][x], rows[y][x]) for y in range(H) for x in range(W)
       if ov[y][x] != " " and ov[y][x] not in "741852963" and rows[y][x] in "~T"]
# also keep a free tile between a stamp and the water, so shores stay whole
near = [(x, y, ov[y][x]) for y in range(H) for x in range(W) if ov[y][x] in "ABCDtTuqwezxc,"
        and any(rows[min(H-1,max(0,y+dy))][min(W-1,max(0,x+dx))] == "~" for dx in (-1,0,1) for dy in (-1,0,1))]
if bad or near:
    print("BAD", bad, "NEAR", near, file=sys.stderr)
detail = ["".join(r) for r in ov]
L = {
 "7": ("LAYOUT_ROUTE119", 31, 7), "8": ("LAYOUT_ROUTE119", 32, 7), "9": ("LAYOUT_ROUTE119", 37, 7),
 "4": ("LAYOUT_ROUTE119", 30, 9), "5": ("LAYOUT_ROUTE119", 31, 8), "6": ("LAYOUT_ROUTE119", 33, 9),
 "1": ("LAYOUT_ROUTE119", 25, 35), "2": ("LAYOUT_ROUTE119", 34, 8), "3": ("LAYOUT_ROUTE119", 37, 8),
 "A": ("LAYOUT_ROUTE120", 3, 50), "B": ("LAYOUT_ROUTE120", 4, 50), "C": ("LAYOUT_ROUTE120", 3, 51), "D": ("LAYOUT_ROUTE120", 4, 51),
 "q": ("LAYOUT_ROUTE120", 4, 23), "w": ("LAYOUT_ROUTE120", 7, 57), "e": ("LAYOUT_ROUTE120", 5, 23),
 "a": ("LAYOUT_ROUTE120", 22, 33), "s": ("LAYOUT_ROUTE120", 9, 32), "d": ("LAYOUT_ROUTE120", 23, 33),
 "z": ("LAYOUT_ROUTE120", 4, 24), "x": ("LAYOUT_ROUTE120", 28, 36), "c": ("LAYOUT_ROUTE120", 5, 24),
 "f": ("LAYOUT_ROUTE119", 17, 82), ",": ("LAYOUT_ROUTE119", 34, 10),
 "t": ("LAYOUT_ROUTE120", 0, 28), "T": ("LAYOUT_ROUTE120", 8, 21), "u": ("LAYOUT_ROUTE120", 2, 21),
}
used = {c for r in detail for c in r if c != " "}
legend = {c: {"src": L[c][0], "from": [L[c][1], L[c][2]]} for c in sorted(used)}
op = {"_": "2.2-30b: the grander garden (Aidan, Nov 30): a sand processional way from the gate (Route 119's sand pieces), seven standing stones (Route 120's) round a ring of flowers where CLAUDE waits, reflecting pools (Route 120's puddles)",
      "grid": detail, "at": [0, 0], "legend": legend}
spec = json.load(open(R + "data/hoenn/pangea/mockups/heart.json"))
spec["rows"] = rows
spec["coarse"] = 1
spec["source"] = ["LAYOUT_FARAWAY_ISLAND_INTERIOR", "LAYOUT_ROUTE119"]
json.dump(spec, open(R + "data/hoenn/pangea/mockups/heart.json", "w"), indent=1)
cm = json.load(open(R + "data/hoenn/composed_maps.json"))
e = cm["maps"]["Pangea_Heart_hoenn"] if "maps" in cm else None
json.dump(op, open(sys.argv[1], "w"), indent=1)
print("\n".join(detail))
# splice the op into composed_maps.json (text edit, keeps the file's hand formatting)
txt = open(R + "data/hoenn/composed_maps.json").read()
start = txt.index('"Pangea_Heart_hoenn"')
a = txt.index('   "ops": [', start)
b = txt.index('\n   ],', a) + len('\n   ],')
lines = ['   "ops": [', '    {"_": ' + json.dumps(op["_"]) + ', "at": [0, 0],', '     "grid": [']
lines += ['      ' + json.dumps(r) + (',' if i < len(detail) - 1 else '') for i, r in enumerate(detail)]
lines += ['     ],', '     "legend": {']
items = list(legend.items())
lines += ['      ' + json.dumps(k) + ': ' + json.dumps(v) + (',' if i < len(items) - 1 else '') for i, (k, v) in enumerate(items)]
lines += ['     }}', '   ],']
txt = txt[:a] + "\n".join(lines) + txt[b:]
open(R + "data/hoenn/composed_maps.json", "w").write(txt)
