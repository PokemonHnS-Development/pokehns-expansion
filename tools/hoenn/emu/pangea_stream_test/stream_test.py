"""2.2-07 emulator test: scene streaming on Pangea_Test_hoenn.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_stream_test/stream_test.py OUT_DIR [--day]

Needs a debug ROM as ~/emu/pt.gba + pt.elf and a mkbase.sh save at ~/emu/pt/base.ss
(tools/hoenn/emu/mkbase.sh). Walks the test map's length and back and, after each
leg, reads every pool slot's template and the live objects: the slots must hold
exactly the members of the zone under the player and its neighbours (from the
generated src/data/hoenn_pangea_vignettes.h), at their places (engine-driven
ones; 2.2-08's walkers carry their template along), and no object may
be out for an empty slot. --day also starts the clock at noon, debug-warps into
the ponds and the woods and walks north. The save-and-continue check is done by
hand (README).
"""
import os, re, sys, struct
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu")
import pt
EMU = os.path.expanduser("~/emu")
OUT = sys.argv[1] if len(sys.argv) > 1 and not sys.argv[1].startswith("-") else "stream_shots"
os.makedirs(OUT, exist_ok=True)
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
MAP = "Pangea_Test_hoenn"
G, N = pt.map_id("MAP_PANGEA_TEST_HOENN")
TMPL = 5004  # offsetof(struct SaveBlock1, objectEventTemplates); pos is at +4
SLOTS = len(__import__("json").load(open(ROOT + "/data/maps/Pangea_Test_hoenn/map.json"))["object_events"])

# Members and zones, from the generated header.
H = open(ROOT + "/src/data/hoenn_pangea_vignettes.h").read()
# The header holds every streamed map (each biome since 2.2-12 on): keep only
# the test map's members and zones, or the indices are off.
def _table(kind):
    return re.search(r"s%s_Pangea_Test\[\][^{]*\{(.*?)\n\};" % kind, H, re.S).group(1)
H = _table("PangeaMembers") + "\n" + _table("PangeaZones")
members = [(m.group(1), int(m.group(2)), int(m.group(3)), m.group(5), m.group(4)) for m in
           re.finditer(r"\{OBJ_EVENT_GFX_MON_BASE \+ (SPECIES_\w+), (\d+), (\d+), \d+, \w+, \d+, (\w+), (\w+),", H)]
zones = [tuple(int(v) for v in m.groups()[:6]) + (int(m.group(7), 16),) for m in
         re.finditer(r"\{(\d+), (\d+), (\d+), (\d+), (\d+), (\d+), 0x([0-9A-F]+)\}", H)]
SPECIES = {v: k for k, v in pt.resolve(*{m[0] for m in members}).items()}

def zone_at(x, y):
    for i, z in enumerate(zones):
        if z[0] <= x <= z[2] and z[1] <= y <= z[3]:
            return i

def wanted(z):
    want = (1 << z) | zones[z][6]
    return {m for i, zz in enumerate(zones) if want >> i & 1 for m in range(zz[4], zz[4] + zz[5])}

def snapshot(state):
    sb1, _ = e.ptrs(state)
    objs = e.s("gObjectEvents")
    cmds = [f"loadstate {state}", f"r32 {sb1 + 4:x}"] + [f"r32 {sb1 + TMPL + 4 * k:x}" for k in range(SLOTS * 6)] + \
           [f"r32 {objs + 4 * k:x}" for k in range(16 * 9)]
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds)]
    px, py = vals[0] & 0xFFFF, vals[0] >> 16
    tb = pt.Emu._bytes(vals[1:1 + SLOTS * 6])
    ob = pt.Emu._bytes(vals[1 + SLOTS * 6:])
    slots = []
    for i in range(SLOTS):
        t = tb[i * 24:(i + 1) * 24]
        local, gfx, x, y, flag, filler = t[0], struct.unpack_from("<H", t, 1)[0], *struct.unpack_from("<hh", t, 4), *struct.unpack_from("<HH", t, 0x14)
        slots.append((local, gfx, x, y, flag, filler))
    active = []
    for k in range(16):
        o = ob[k * 36:(k + 1) * 36]
        if o[0] & 1 and o[8] < 0xF0 and o[8] != 0xFF:
            gfx = struct.unpack_from("<H", o, 4)[0]
            cx, cy = struct.unpack_from("<hh", o, 0x10)
            active.append((o[8], gfx, cx - 7, cy - 7))
    return px, py, slots, active

def check(state, label):
    px, py, slots, active = snapshot(state)
    z = zone_at(px, py)
    loaded = {s[5] - 1 for s in slots if s[5]}
    want = wanted(z)
    ok = loaded == want
    # every filled slot shows its member; empty ones are the empty template
    for s in slots:
        if s[5]:
            m = members[s[5] - 1]
            # at its place; a member that moves on its own (2.2-08) takes its
            # template with it, so only engine-driven members are checked
            if m[4] == "HOENN_PANGEA_BEH_ENGINE":
                ok &= (s[2], s[3]) == (m[1], m[2])
        else:
            ok &= s[4] != 0
    by_local = {s[0]: s for s in slots}
    stray = [a for a in active if a[0] in by_local and not by_local[a[0]][5]]
    ok &= not stray
    print(f"{label}: at ({px},{py}) zone {z}; {len(loaded)} loaded, want {len(want)}, "
          f"{'match' if loaded == want else 'MISMATCH ' + str(sorted(loaded ^ want))}; "
          f"{len(active)} pool objects out{'; STRAY ' + str(stray) if stray else ''} -> {'OK' if ok else 'FAIL'}")
    return ok, (px, py)

def walk_to(state, goal, label, shots=True):
    for attempt in range(6):
        _, x, y, _ = e.where(state)
        if (x, y) == goal:
            break
        path = pt.bfs_path(MAP, (x, y), goal)
        assert path, (x, y, goal)
        e.walk(state, state, path[:40])
    ok, pos = check(state, label)
    if shots:
        e.run([f"loadstate {state}", "wait 30", f"shot {OUT}/{label}.png"])
    return ok

def extra():
    c = e.start_clock("pt/base.ss", "st_clk.ss")
    e.set_hour(c, "st_day.ss", 12)
    s = e.go("st_day.ss", G, N, 28, 90, "st_d1.ss")
    e.run([f"loadstate {s}", "wait 60", f"shot {OUT}/10_day_ponds.png"])
    r = [check(s, "10_day_ponds")[0]]
    s = e.go(s, G, N, 22, 122, "st_d2.ss")
    e.run([f"loadstate {s}", "wait 60", f"shot {OUT}/11_day_woods_warp.png"])
    r.append(check(s, "11_day_woods_warp")[0])
    r.append(walk_to(s, (28, 96), "12_day_woods_to_ponds"))
    return r


if __name__ == "__main__":
    s = "st_0.ss"
    e.go("pt/base.ss", G, N, 31, 14, s)
    e.run([f"loadstate {s}", "wait 60", f"shot {OUT}/00_arrive.png", f"savestate {s}"])
    results = [check(s, "00_arrive")[0]]
    legs = [(31, 24, "01_river_south"), (28, 34, "02_institute"), (10, 46, "03_institute_west"),
            (16, 60, "04_meadow"), (28, 85, "05_ponds"), (12, 56, "06_back_meadow"),
            (31, 14, "07_back_river")]
    for gx, gy, label in legs:
        results.append(walk_to(s, (gx, gy), label))
    e.run([f"loadstate {s}", f"savestate st_end.ss"])
    if "--day" in sys.argv:
        results += extra()
    print("ALL OK" if all(results) else "FAILURES")
