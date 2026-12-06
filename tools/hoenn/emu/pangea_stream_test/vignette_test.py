"""2.2-24..29 emulator test: a biome's vignettes, spot by spot, by day and by night.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_stream_test/vignette_test.py OUT_DIR BIOME [BIOME...]

Needs the debug ROM and mkbase.sh save, as stream_test.py. For every spot (the
vignettes sharing an area) and both times it warps a few tiles south of the
spot, waits, then samples the live objects five times a second apart, and
checks:
  - every member of the spot that is out at that hour was seen (an object for
    its slot, not hidden), and none of the other half;
  - the screen never held more than 16 objects (the engine's own limit) and the
    sprite tile memory never filled up (sSpriteTileAllocBitmap, 1,024 tiles).
A screenshot of each spot and time goes to OUT_DIR, for the review grid.
"""
import json, os, re, sys, struct
from collections import OrderedDict, deque
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu")
sys.path.insert(0, ROOT + "/tools/hoenn")
import pt
import gen_hoenn_pangea as gp
import gen_pangea_vignette_layout as lay
EMU = os.path.expanduser("~/emu")
OUT = sys.argv[1]
os.makedirs(OUT, exist_ok=True)
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
TMPL = 5004
H = open(ROOT + "/src/data/hoenn_pangea_vignettes.h").read()


def load(mapname):
    sym = mapname.replace("_hoenn", "")
    sect = H.split(f"sPangeaMembers_{sym}[]")[1].split("};")[0]
    members = []
    for m in re.finditer(r"\{OBJ_EVENT_GFX_MON_BASE \+ (SPECIES_\w+), (\d+), (\d+), \d+, \w+, \d+, \w+, (\w+), (\d+),", sect):
        members.append(dict(species=m.group(1)[8:], x=int(m.group(2)), y=int(m.group(3)), flag=m.group(4), vig=int(m.group(5))))
    vsect = H.split(f"sPangeaVignettes_{sym}[]")[1].split("};")[0]
    vigs = [dict(area=tuple(int(v) for v in m.groups()[:4]), key=m.group(5))
            for m in re.finditer(r"\{(\d+), (\d+), (\d+), (\d+), \d+, \d+, \w+\}, // (\w+)", vsect)]
    return members, vigs


def out_at(member, hour):
    night = hour >= 20 or hour < 6
    return member["flag"] == "0" or (member["flag"] == "FLAG_DAY_POKEMON") != night


def stand_tile(mapname, area, members):
    m = json.load(open(f"{ROOT}/data/maps/{mapname}/map.json"))
    w, h, c = gp.cells(m["layout"])
    reach = lay.reachable(c, w, h, (m["warp_events"][0]["x"], m["warp_events"][0]["y"]), surf=True)
    busy = {(mm["x"], mm["y"]) for mm in members}
    cx, cy = (area[0] + area[2]) // 2, (area[1] + area[3]) // 2
    cands = [t for t in reach if c[t][2] in lay.LAND and t not in busy and not (area[0] <= t[0] <= area[2] and area[1] <= t[1] <= area[3])]
    return min(cands, key=lambda t: (abs(t[0] - cx) + abs(t[1] - cy), t[1] < cy, t))


def sample(state, nslots, label):
    sb1, _ = e.ptrs(state)
    objs, bm = e.s("gObjectEvents"), e.s("sSpriteTileAllocBitmap")
    cmds = [f"loadstate {state}", "wait 240", f"shot {OUT}/{label}.png"] + \
           [f"r32 {sb1 + TMPL + 4 * k:x}" for k in range(nslots * 6)]
    for _ in range(5):
        cmds += ["wait 60"] + [f"r32 {objs + 4 * k:x}" for k in range(16 * 9)] + [f"r32 {bm + 4 * k:x}" for k in range(32)]
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds, timeout=600) if ": " in l]
    tb = pt.Emu._bytes(vals[:nslots * 6])
    local_member = {}
    for i in range(nslots):
        t = tb[i * 24:(i + 1) * 24]
        filler = struct.unpack_from("<H", t, 0x16)[0]
        if filler:
            local_member[t[0]] = filler - 1
    seen, most_objs, most_tiles = set(), 0, 0
    base = nslots * 6
    for s in range(5):
        chunk = vals[base + s * 176: base + (s + 1) * 176]
        ob = pt.Emu._bytes(chunk[:144])
        n = 0
        for k in range(16):
            o = ob[k * 36:(k + 1) * 36]
            if o[0] & 1:
                n += 1
                if o[8] in local_member and not o[1] & 0x20:
                    seen.add(local_member[o[8]])
        most_objs = max(most_objs, n)
        most_tiles = max(most_tiles, sum(bin(v).count("1") for v in chunk[144:]))
    return seen, most_objs, most_tiles


def run(biome):
    mapname = lay.MAPS[biome]
    G, N = pt.map_id("MAP_" + mapname.upper())
    members, vigs = load(mapname)
    nslots = len(json.load(open(f"{ROOT}/data/maps/{mapname}/map.json"))["object_events"])
    spots = OrderedDict()
    for i, v in enumerate(vigs):
        spots.setdefault(v["area"], []).append(i)
    clock = e.start_clock("pt/base.ss", f"vt_{biome}_clk.ss")
    ok = True
    for si, (area, vis) in enumerate(spots.items()):
        mine = [i for i, m in enumerate(members) if m["vig"] in vis]
        at = stand_tile(mapname, area, members)
        for hour in (12, 22):
            want = {i for i in mine if out_at(members[i], hour)}
            if not want:
                continue
            label = f"{biome.lower()}_{si}_{'day' if hour == 12 else 'night'}"
            s = e.set_hour(clock, f"vt_{label}_h.ss", hour)
            s = e.go(s, G, N, at[0], at[1], f"vt_{label}.ss")
            seen, objs, tiles = sample(s, nslots, label)
            other = {i for i in mine if i not in want} & seen
            missing = want - seen
            good = not missing and not other and objs <= 16 and tiles < 1024
            ok &= good
            names = sorted({members[i]["species"] for i in want})
            print(f"{label} at {at}: {', '.join(vigs[v]['key'] for v in vis if any(members[i]['vig'] == v for i in want))}"
                  f" | {len(want)} out ({', '.join(names)}), missing {[members[i]['species'] for i in missing]},"
                  f" other half {[members[i]['species'] for i in other]}, max {objs} objects, {tiles} tiles"
                  f" -> {'OK' if good else 'FAIL'}")
    return ok


if __name__ == "__main__":
    results = [run(b.upper()) for b in sys.argv[2:]]
    print("ALL OK" if all(results) else "FAILURES")
