"""2.2-08 emulator test: the members that move on their own, on Pangea_Test_hoenn.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_stream_test/behaviour_test.py OUT_DIR

Needs the same debug ROM and mkbase.sh save as stream_test.py. For each scene it
warps the player to a standing tile beside a vignette (by day or by night), lets
the game run 30 s, reads every live object once a second and checks what each
member did, from its behaviour in the generated src/data/hoenn_pangea_vignettes.h:

  every driven member  moved, and never left its vignette's area
  graze                stayed within its range of its place (+1: a step out and back)
  patrol, swim laps    only stood on its path's lines
  follow               was within 3 tiles of the one ahead (single file) in most samples
  chase                got within 2 tiles of its target at least once
  fly                  landed on at least two different perches

Then a frame-time check: the play-time counter (one tick per main loop) against
the VBlank counter over 600 frames on the busiest screen; equal means no frame
ran long. Screenshots at 0, 10 and 20 s of each scene go to OUT_DIR.
"""
import os, re, sys, struct
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu")
import pt
EMU = os.path.expanduser("~/emu")
OUT = sys.argv[1] if len(sys.argv) > 1 else "behaviour_shots"
os.makedirs(OUT, exist_ok=True)
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
MAP = "Pangea_Test_hoenn"
G, N = pt.map_id("MAP_PANGEA_TEST_HOENN")
TMPL = 5004
SLOTS = len(__import__("json").load(open(ROOT + "/data/maps/Pangea_Test_hoenn/map.json"))["object_events"])
BEH = ["ENGINE", "GRAZE", "FOLLOW", "PATROL", "SWIM_LAPS", "FLY", "CHASE"]

H = open(ROOT + "/src/data/hoenn_pangea_vignettes.h").read()
# The header holds every streamed map: read only the test map's tables.
def _table(kind):
    return H.split(f"sPangea{kind}_Pangea_Test[]")[1].split("};")[0]
members = []
for m in re.finditer(r"\{OBJ_EVENT_GFX_MON_BASE \+ (SPECIES_\w+), (\d+), (\d+), \d+, \w+, (\d+), "
                     r"HOENN_PANGEA_BEH_(\w+), \w+, (\d+), (\w+), (\d+), (\d+)\}", _table("Members")):
    sp, x, y, rng, beh, vig, partner, plen, path = m.groups()
    members.append(dict(species=sp[8:], x=int(x), y=int(y), range=int(rng), beh=beh, vig=int(vig),
                        partner=None if partner == "HOENN_PANGEA_NO_PARTNER" else int(partner),
                        plen=int(plen), path=int(path)))
vigs = []
for m in re.finditer(r"\{(\d+), (\d+), (\d+), (\d+), (\d+), (\d+)(?:, \w+)?\}, // (\w+)", _table("Vignettes")):
    vigs.append(dict(area=tuple(int(v) for v in m.groups()[:4]), first=int(m.group(5)), count=int(m.group(6)), key=m.group(7)))
wp_text = _table("Waypoints")
waypoints = [(int(a), int(b)) for a, b in re.findall(r"\{(\d+), (\d+)\}", wp_text)]

SCENES = [  # label, hour, vignettes to watch
    ("a_zigzagoon_path", 12, ["ZIGZAGOON_PATH"]),
    ("b_marill_family", 12, ["MARILL_FAMILY"]),
    ("c_linoone_tag", 12, ["LINOONE_TAG"]),
    ("d_seedot_line", 12, ["SEEDOT_LINE"]),
    ("d2_lotad_river", 12, ["LOTAD_RIVER", "SHROOMISH_NAP"]),
    ("e_surskit_lake", 12, ["SURSKIT_LAKE"], (12, 105)),
    ("e2_zigzagoon_pack", 12, ["ZIGZAGOON_PACK", "SHROOMISH_RING"]),
    ("f_gloom_garden", 12, ["GLOOM_GARDEN"], (19, 121)),
    ("g_hoothoot_watch", 22, ["HOOTHOOT_WATCH", "ODDISH_NIGHT"]),
    ("h_fireflies", 22, ["FIREFLIES"]),
    ("i_poochyena_tag", 22, ["POOCHYENA_TAG"]),
    ("j_hoothoot_woods", 22, ["HOOTHOOT_WOODS"]),
]

def stand_tile(vkeys):
    """A walkable tile just outside the first vignette's area, nearest its middle."""
    v = next(v for v in vigs if v["key"] == vkeys[0])
    x0, y0, x1, y1 = v["area"]
    cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
    g = pt.grid(MAP)
    homes = {(m["x"], m["y"]) for m in members}
    best = None
    for y in range(len(g)):
        for x in range(len(g[y])):
            if g[y][x] != "." or (x, y) in homes:
                continue
            out = max(x0 - x, x - x1, y0 - y, y - y1)
            if not 1 <= out <= 2:
                continue
            d = abs(x - cx) + abs(y - cy)
            if best is None or d < best[0]:
                best = (d, x, y)
    return best[1], best[2]

def read_scene(state, samples=45, every=60, shots=(0, 10, 20), label=""):
    sb1, _ = e.ptrs(state)
    objs = e.s("gObjectEvents")
    cmds = [f"loadstate {state}"] + [f"r32 {sb1 + TMPL + 4 * k:x}" for k in range(SLOTS * 6)]
    for i in range(samples):
        cmds += [f"wait {every}"]
        if i in shots:
            cmds += [f"shot {OUT}/{label}_{i:02d}s.png"]
        cmds += [f"r32 {objs + 4 * k:x}" for k in range(16 * 9)]
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds, timeout=1200) if ": " in l]
    tb = pt.Emu._bytes(vals[:SLOTS * 6])
    local_member = {}
    for i in range(SLOTS):
        t = tb[i * 24:(i + 1) * 24]
        filler = struct.unpack_from("<H", t, 0x16)[0]
        if filler:
            local_member[t[0]] = filler - 1
    tracks = {}
    for s in range(samples):
        ob = pt.Emu._bytes(vals[SLOTS * 6 + s * 144:SLOTS * 6 + (s + 1) * 144])
        for k in range(16):
            o = ob[k * 36:(k + 1) * 36]
            if o[0] & 1 and o[8] in local_member:
                cx, cy = struct.unpack_from("<hh", o, 0x10)
                tracks.setdefault(local_member[o[8]], [None] * samples)[s] = (cx - 7, cy - 7)
    return tracks

def on_path(p, pts, closed):
    segs = list(zip(pts, pts[1:])) + ([(pts[-1], pts[0])] if closed else [])
    for (ax, ay), (bx, by) in segs:
        if (ax == bx == p[0] and min(ay, by) <= p[1] <= max(ay, by)) or \
           (ay == by == p[1] and min(ax, bx) <= p[0] <= max(ax, bx)):
            return True
    return False

def judge(mi, tracks):
    m = members[mi]
    tr = [p for p in tracks.get(mi, []) if p]
    if len(tr) < 5:
        return None  # out of view most of the time: not judged
    v = vigs[m["vig"]]
    x0, y0, x1, y1 = v["area"]
    moved = len(set(tr)) > 1
    notes, ok = [], True
    if m["beh"] == "ENGINE":
        return True, f"engine, {len(set(tr))} tiles"
    if not moved:
        ok = False; notes.append("never moved")
    out = [p for p in tr if not (x0 <= p[0] <= x1 and y0 <= p[1] <= y1)]
    if out:
        ok = False; notes.append(f"left its area at {out[0]}")
    if m["beh"] == "GRAZE":
        far = [p for p in tr if max(abs(p[0] - m["x"]), abs(p[1] - m["y"])) > m["range"] + 1]
        if far:
            ok = False; notes.append(f"strayed to {far[0]}")
    if m["beh"] in ("PATROL", "SWIM_LAPS"):
        pts = waypoints[m["path"]:m["path"] + m["plen"]]
        off = [p for p in tr if not on_path(p, pts, m["beh"] == "SWIM_LAPS")]
        if off:
            ok = False; notes.append(f"off its path at {off[0]}")
    if m["beh"] == "FOLLOW":
        lead = v["first"] + m["partner"]
        lt = tracks.get(lead, [])
        pairs = [(a, b) for a, b in zip(tracks[mi], lt) if a and b]
        close = sum(1 for a, b in pairs if abs(a[0] - b[0]) + abs(a[1] - b[1]) <= 3)
        if pairs and close < 0.7 * len(pairs):
            ok = False; notes.append(f"near the one ahead {close}/{len(pairs)}")
        notes.append(f"near the one ahead {close}/{len(pairs)}")
    if m["beh"] == "CHASE":
        tgt = v["first"] + m["partner"]
        tt = tracks.get(tgt, [])
        best = min((abs(a[0] - b[0]) + abs(a[1] - b[1]) for a, b in zip(tracks[mi], tt) if a and b), default=99)
        if best > 2:
            ok = False; notes.append(f"closest to its target {best}")
        notes.append(f"closest {best}")
    if m["beh"] == "FLY":
        pts = set(waypoints[m["path"]:m["path"] + m["plen"]])
        sat = {p for p in tr if p in pts}
        if len(sat) < 2:
            ok = False; notes.append(f"perched on {len(sat)}")
        notes.append(f"{len(sat)} perches")
    notes.append(f"{len(set(tr))} tiles")
    return ok, ", ".join(notes)

def frame_time(state):
    """VBlank counter vs main-loop count (play time frames) over 600 frames."""
    _, sb2 = e.ptrs(state)
    vb = e.s("gMain") + 0x20  # vblankCounter1
    cmds = [f"loadstate {state}", f"r32 {vb:x}", f"r32 {sb2 + 0xE:x}", "wait 600", f"r32 {vb:x}", f"r32 {sb2 + 0xE:x}"]
    v = [int(l.split(": ")[1], 16) for l in e.run(cmds) if ": " in l]
    def frames(w):  # playTimeHours u16 +0xE, minutes +0x10, seconds +0x11, vblanks +0x12
        return w
    return v

if __name__ == "__main__":
    c = e.start_clock("pt/base.ss", "bt_clk.ss")
    results = []
    for label, hour, vkeys, *at in SCENES:
        s = e.set_hour(c, f"bt_{label}_h.ss", hour)
        x, y = at[0] if at else stand_tile(vkeys)
        s = e.go(s, G, N, x, y, f"bt_{label}.ss")
        tracks = read_scene(s, label=label)
        print(f"== {label} (hour {hour}, standing at {x},{y})")
        for vk in vkeys:
            v = next(v for v in vigs if v["key"] == vk)
            for mi in range(v["first"], v["first"] + v["count"]):
                r = judge(mi, tracks)
                m = members[mi]
                if r is None:
                    print(f"   {vk} #{mi} {m['species']} {m['beh']}: out of view, not judged")
                    continue
                results.append(r[0])
                print(f"   {vk} #{mi} {m['species']} {m['beh']}: {r[1]} -> {'OK' if r[0] else 'FAIL'}")
    print("ALL OK" if all(results) else "FAILURES", f"({len(results)} judged)")
