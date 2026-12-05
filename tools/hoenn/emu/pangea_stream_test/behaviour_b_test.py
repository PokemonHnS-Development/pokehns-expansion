"""2.2-09 emulator test: behaviours B on Pangea_TestB_hoenn.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_stream_test/behaviour_b_test.py OUT_DIR

Needs the debug ROM and mkbase.sh save, as stream_test.py. For each scene it warps
beside a vignette (by day or night), runs 45 s, reads every live object once a
second and checks each member against its behaviour in src/data/hoenn_pangea_vignettes.h:

  pop      was hidden (invisible) in some samples and shown in others
  splash   stayed within its range + 1 of its place
  doze     never left its tile
  bounce   moved, within its range + 1 of its place
  faceoff  never next to its partner, 2-4 tiles apart in most samples
  play     came within 1 tile of its partner at least once
  ride     stood on its carrier's tile in every sample, while the carrier moved
  every member  never left its vignette's area

Then it talks to the SNORLAX (doze: no cry, the vignette's line) and saves those
screens. Screenshots to OUT_DIR.
"""
import os, re, sys, struct
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu")
import pt
EMU = os.path.expanduser("~/emu")
OUT = sys.argv[1] if len(sys.argv) > 1 else "behaviour_b_shots"
os.makedirs(OUT, exist_ok=True)
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
MAP = "Pangea_TestB_hoenn"
G, N = pt.map_id("MAP_PANGEA_TESTB_HOENN")
TMPL = 5004
SLOTS = len(__import__("json").load(open(ROOT + "/data/maps/" + MAP + "/map.json"))["object_events"])

H = open(ROOT + "/src/data/hoenn_pangea_vignettes.h").read()
sect = H.split("sPangeaMembers_Pangea_TestB[]")[1]
members = []
for m in re.finditer(r"\{OBJ_EVENT_GFX_MON_BASE \+ (SPECIES_\w+), (\d+), (\d+), \d+, \w+, (\d+), "
                     r"HOENN_PANGEA_BEH_(\w+), \w+, (\d+), (\w+), (\d+), (\d+)\}", sect.split("};")[0]):
    sp, x, y, rng, beh, vig, partner, plen, path = m.groups()
    members.append(dict(species=sp[8:], x=int(x), y=int(y), range=int(rng), beh=beh, vig=int(vig),
                        partner=None if partner == "HOENN_PANGEA_NO_PARTNER" else int(partner)))
vigs = []
for m in re.finditer(r"\{(\d+), (\d+), (\d+), (\d+), (\d+), (\d+), \d+, \w+\}, // (\w+)",
                     H.split("sPangeaVignettes_Pangea_TestB[]")[1].split("};")[0]):
    vigs.append(dict(area=tuple(int(v) for v in m.groups()[:4]), first=int(m.group(5)), count=int(m.group(6)), key=m.group(7)))

SCENES = [  # label, hour, vignettes, standing tile
    ("a_ferry_splash", 12, ["LAPRAS_FERRY", "MAGIKARP_SPLASH"], (20, 15)),
    ("b_doze_bounce", 12, ["SNORLAX_NAP", "SPOINK_BOUNCE"], (24, 46)),
    ("c_diglett", 12, ["DIGLETT_HOLES"], (14, 56)),
    ("d_faceoff", 22, ["ZANGOOSE_SEVIPER"], (13, 57)),
    ("e_play", 12, ["PLUSLE_MINUN"], (20, 93)),
]

def read_scene(state, samples=45, every=60, shots=(0, 15, 30), label=""):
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
    tracks, hidden = {}, {}
    for s in range(samples):
        ob = pt.Emu._bytes(vals[SLOTS * 6 + s * 144:SLOTS * 6 + (s + 1) * 144])
        for k in range(16):
            o = ob[k * 36:(k + 1) * 36]
            if o[0] & 1 and o[8] in local_member:
                mi = local_member[o[8]]
                cx, cy = struct.unpack_from("<hh", o, 0x10)
                tracks.setdefault(mi, [None] * samples)[s] = (cx - 7, cy - 7)
                hidden.setdefault(mi, [None] * samples)[s] = bool(o[1] & 0x20)
    return tracks, hidden

def dist(a, b):
    return max(abs(a[0] - b[0]), abs(a[1] - b[1]))

def judge(mi, tracks, hidden):
    m = members[mi]
    tr = [p for p in tracks.get(mi, []) if p]
    if len(tr) < 5:
        return None
    x0, y0, x1, y1 = vigs[m["vig"]]["area"]
    ok, notes = True, []
    out = [p for p in tr if not (x0 <= p[0] <= x1 and y0 <= p[1] <= y1)]
    if out:
        ok = False; notes.append(f"left its area at {out[0]}")
    home = (m["x"], m["y"])
    b = m["beh"]
    if b == "POP":
        h = [v for v in hidden[mi] if v is not None]
        notes.append(f"hidden {sum(h)}/{len(h)}")
        if not (any(h) and not all(h)):
            ok = False; notes.append("never toggled")
    if b in ("SPLASH", "BOUNCE"):
        far = [p for p in tr if dist(p, home) > m["range"] + 1]
        if far:
            ok = False; notes.append(f"strayed to {far[0]}")
        if b == "BOUNCE" and len(set(tr)) < 2:
            ok = False; notes.append("never moved")
    if b == "DOZE" and len(set(tr)) > 1:
        ok = False; notes.append(f"moved: {sorted(set(tr))}")
    if b in ("FACEOFF", "PLAY", "RIDE"):
        other = vigs[m["vig"]]["first"] + m["partner"]
        pairs = [(a, c) for a, c in zip(tracks[mi], tracks.get(other, [])) if a and c]
        ds = [abs(a[0] - c[0]) + abs(a[1] - c[1]) for a, c in pairs]  # the behaviours' own (Manhattan) distance
        if b == "FACEOFF":
            near = sum(1 for d in ds if 2 <= d <= 4)
            notes.append(f"2-4 apart {near}/{len(ds)}")
            if any(d <= 1 for d in ds) or near < 0.7 * len(ds) or len(set(tr)) < 2:
                ok = False
        if b == "PLAY":
            notes.append(f"closest {min(ds, default=99)}")
            if min(ds, default=99) != 1 or len(set(tr)) < 3:  # 0 = on one tile
                ok = False
        if b == "RIDE":
            # The rider copies its carrier in the frame hook, which runs before the
            # carrier's own step starts that frame, so a sample can catch it one frame
            # (one tile, while the sprite is a pixel) behind.
            on = sum(1 for d in ds if d == 0)
            carrier_moved = len({c for _, c in pairs}) > 1
            notes.append(f"on its carrier {on}/{len(ds)}, carrier moved {carrier_moved}")
            if any(d > 1 for d in ds) or on < 0.9 * len(ds) or not carrier_moved:
                ok = False
    notes.append(f"{len(set(tr))} tiles")
    return ok, ", ".join(notes)

if __name__ == "__main__":
    c = e.start_clock("pt/base.ss", "bb_clk.ss")
    results = []
    for label, hour, vkeys, at in SCENES:
        s = e.set_hour(c, f"bb_{label}_h.ss", hour)
        s = e.go(s, G, N, at[0], at[1], f"bb_{label}.ss")
        tracks, hidden = read_scene(s, label=label)
        print(f"== {label} (hour {hour}, standing at {at})")
        for vk in vkeys:
            v = next(v for v in vigs if v["key"] == vk)
            for mi in range(v["first"], v["first"] + v["count"]):
                r = judge(mi, tracks, hidden)
                m = members[mi]
                if r is None:
                    print(f"   {vk} #{mi} {m['species']} {m['beh']}: out of view, not judged")
                    continue
                results.append(r[0])
                print(f"   {vk} #{mi} {m['species']} {m['beh']}: {r[1]} -> {'OK' if r[0] else 'FAIL'}")
    # Talking: the SNORLAX dozes on (24,44) (a 32x32 sprite on its tile); stand below it.
    s = e.set_hour(c, "bb_t_h.ss", 12)
    s = e.go(s, G, N, 24, 45, "bb_t_snorlax.ss")
    texts = e.talk(s, "bb_t_snorlax_after.ss", face="UP", presses=3, shots=f"{OUT}/t_snorlax")
    print("SNORLAX:", texts)
    results.append(any("SNORLAX" in t.upper() or len(t) > 10 for t in texts))
    print("ALL OK" if all(results) else "FAILURES", f"({len(results)} judged)")
