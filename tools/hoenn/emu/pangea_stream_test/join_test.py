"""Every Pangea edge trigger (2.2 review): step onto it from inside the map and check where you land.
Run from ~/emu: python3 join_test.py [MAP...]. Prints one line per map, "N triggers, M bad" at the end."""
import os, re, sys, json
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "../../../.."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu")
import pt
EMU = os.path.expanduser("~/emu")
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
txt = open(ROOT + "/data/scripts/hoenn_pangea_joins.inc").read()
dest = {m.group(1): (m.group(2), int(m.group(3)), int(m.group(4))) for m in
        re.finditer(r"^(PangeaJoin_\w+)::\n\twarp (MAP_\w+), (\d+), (\d+)", txt, re.M)}
def mapname(const):  # MAP_PANGEA_EDGE_HOENN -> Pangea_Edge_hoenn
    for d in os.listdir(ROOT + "/data/maps"):
        if d.startswith("Pangea_") and "MAP_" + re.sub(r"(?<!^)(?=[A-Z])", "_", d.replace("_hoenn", "")).upper().replace("__", "_") + "_HOENN" == const:
            return d
    raise KeyError(const)
base = "pt/base.ss"
clk = e.start_clock(base, "jt_clk.ss"); day = e.set_hour(clk, "jt_day.ss", 12)
bad = 0; n = 0
only = sys.argv[1:]
for d in sorted(os.listdir(ROOT + "/data/maps")):
    if not d.startswith("Pangea_") or "Test" in d: continue
    if only and d not in only: continue
    mj = json.load(open(f"{ROOT}/data/maps/{d}/map.json"))
    lay = json.load(open(f"{ROOT}/data/layouts/layouts.json"))
    w = h = None
    for L in lay["layouts"]:
        if L["id"] == mj["layout"]: w, h = L["width"], L["height"]
    g = pt.grid(d)
    G, N = pt.map_id("MAP_" + mj["id"][4:]) if mj["id"].startswith("MAP_") else pt.map_id(mj["id"])
    for c in mj["coord_events"]:
        if not c["script"].startswith("PangeaJoin_"): continue
        x, y = c["x"], c["y"]
        if y == 0: sx, sy, key = x, 1, "UP"
        elif y == h - 1: sx, sy, key = x, y - 1, "DOWN"
        elif x == 0: sx, sy, key = 1, y, "LEFT"
        else: sx, sy, key = x - 1, y, "RIGHT"
        dm, dx, dy = dest[c["script"]]
        dname = mapname(dm)
        src_t, in_t, dst_t = g[y][x], g[sy][sx], pt.grid(dname)[dy][dx]
        s = e.go(day, G, N, sx, sy, "jt_a.ss")
        e.run([f"loadstate {s}", "wait 30", f"press {key} 16", "wait 200", "savestate jt_b.ss"])
        name, ax, ay, _ = e.where("jt_b.ss")
        ok = name.startswith(dname) and (ax, ay) == (dx, dy) and (src_t == "~") == (dst_t == "~")
        n += 1; bad += not ok
        if not ok or "-v" in os.environ.get("JT", ""):
            print(f"{d} ({x},{y}) [{in_t}{src_t}] -> {dname} ({dx},{dy}) [{dst_t}]: landed {name} ({ax},{ay}) {'OK' if ok else 'BAD'}", flush=True)
    print(f"{d}: done", flush=True)
print(f"{n} triggers, {bad} bad")
