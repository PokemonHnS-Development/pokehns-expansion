"""2.3 P11c: play HOENN's OFFICER JENNY (the youngest sister) end to end in the emulator.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build; ROM=name
overrides, e.g. ROM=h11 for h11.gba/h11.elf and h11/base.ss).
    python3 .../playtest23/jenny_hoenn_run.py
Writes screenshots and a log (jenny_hoenn_log.json) to ~/emu/p23h/."""
import json, os, sys, re, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "playtest21"))
import pt
from pt import Emu, map_of, resolve, spots_next_to
from p21lib import script_status

ROM = os.environ.get("ROM", "pt")
OUT = "p23h"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu(f"{ROM}.gba", f"{ROM}.elf")
C = resolve("VAR_HOENN_JENNY_HOENN", "VAR_HOENN_JENNY_CALLS", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_JENNY_GOT_DOLL",
            "FLAG_HOENN_ABSOL_WOKEN", "FLAG_HOENN_WAILORD_MOVED", "FLAG_HOENN_JENNY_TOLD_ZIGZAGOON",
            "FLAG_HOENN_JENNY_TOLD_SNORING", "FLAG_HOENN_JENNY_HIDE_HOENN", "FLAG_HOENN_RECEIVED_MUDKIP",
            *["FLAG_HOENN_STAMP_GYM_%d" % i for i in range(1, 9)])
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF = resolve(*CALL_FLAGS)
CALL_ON = [v for k, v in CF.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
CALL_ON += list(range(CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
CASES = {c["key"]: c for c in json.load(open(os.path.join(pt.ROOT, "data/hoenn/jenny_cases.json")))["cases"]}
LOG = []


def tracker(s):
    return E.getvar(s, C["VAR_HOENN_JENNY_HOENN"])


def stamps(s, n, name):
    return E.poke(s, f"{OUT}/{name}.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_%d" % i] for i in range(1, n + 1)])


def talk_at(s, m, x, y, name, keys=None, wait=100, spot=None):
    """spot: (x, y, facing) to talk from (spots_next_to also offers water tiles, which don't work next to a raft)."""
    g, n = map_of(m)
    for px, py, key in ([spot] if spot else spots_next_to(m, x, y)):
        w = E.go(s, g, n, px, py, f"{OUT}/_w.ss")
        if E.where(w)[1:3] != (px, py):
            continue
        out = f"{OUT}/{name}.ss"
        t = E.talk(w, out, face=key, keys=keys or ["A"] * 16, wait=wait, shots=f"{OUT}/{name}")
        E.steps(out, out, [("B", 4), ("wait", 60)] * 3)
        rec = {"step": name, "map": m, "texts": t, "tracker": tracker(out), "status": script_status(out)}
        LOG.append(rec)
        print(f"== {name}: tracker {rec['tracker']} status {rec['status']}")
        for x_ in t:
            print("   ", x_[:170])
        return out
    raise SystemExit(f"{name}: no free tile next to {m} ({x},{y})")


RAFT = {"SNORING": (11, 17, "LEFT")}  # PACIFIDLOG: talk from the raft


def jenny(s, key, name, **kw):
    kw.setdefault("spot", RAFT.get(key))
    c = CASES[key]["city"]
    return talk_at(s, c["map"], c["x"], c["y"], name, **kw)


def lead(s, key, name, **kw):
    l = CASES[key]["lead"]
    return talk_at(s, l["map"], l["x"], l["y"], name, **kw)


def walk_for_call(s, m, x, y, name):
    g, n = map_of(m)
    w = E.go(s, g, n, x, y, f"{OUT}/_c.ss")
    out = f"{OUT}/{name}.ss"
    t = []
    # 6 x 80 steps: a call that rang just before waits 256 steps for the next (EVENT_CALL_GAP).
    for _ in range(6):
        t += E.walk_read(w, out, "LR" * 40, shots=f"{OUT}/{name}", after=10)
        E.steps(out, out, [("A", 4), ("wait", 40)] * 6 + [("B", 4), ("wait", 40)] * 3)
        if any("JENNY" in x for x in t):
            break
        w = out
    LOG.append({"step": name, "texts": t, "calls": E.getvar(out, C["VAR_HOENN_JENNY_CALLS"])})
    print(f"== {name}: calls var {E.getvar(out, C['VAR_HOENN_JENNY_CALLS'])}")
    for x_ in t:
        print("   ", x_[:170])
    return out


def look(s, m, x, y, name):
    g, n = map_of(m)
    E.steps(E.go(s, g, n, x, y, f"{OUT}/_l.ss"), f"{OUT}/{name}.ss", [("wait", 40), ("shot", f"{OUT}/{name}.png")])


s = E.start_clock(E.menu(f"{ROM}/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(s, f"{OUT}/_2.ss", "WED")
s = E.set_hour(s, f"{OUT}/_3.ss", 12)
s = E.poke(s, f"{OUT}/start.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"]] + CALL_ON)

# 1 ZIGZAGOON (OLDALE, no gate): brief, remind, the lead, report, the call from DEWFORD.
look(s, "OldaleTown", 7, 13, "c1_view")
s = jenny(s, "ZIGZAGOON", "c1_brief")
s = jenny(s, "ZIGZAGOON", "c1_remind", keys=["A"] * 4)
s = lead(s, "ZIGZAGOON", "c1_lead", keys=["A"] * 6)
s = jenny(s, "ZIGZAGOON", "c1_report", keys=["A"] * 24)
look(s, "OldaleTown", 7, 13, "c1_gone")
s = walk_for_call(s, "DewfordTown", 8, 13, "c1_call")  # Dec 6: her call rings near her NEW city
b = E.poke(s, f"{OUT}/m1_pre.ss", flags_on=[C["FLAG_HOENN_RECEIVED_MUDKIP"]])  # past BIRCH's MUDKIP gift
m1 = talk_at(b, "LittlerootTown_ProfessorBirchsLab", 6, 4, "m1_birch", keys=["A"] * 6 + ["B"] * 4)
talk_at(m1, "LittlerootTown_ProfessorBirchsLab", 6, 4, "m1_birch_again", keys=["A"] * 4 + ["B"] * 4)
print("BIRCH told:", E.getflag(m1, C["FLAG_HOENN_JENNY_TOLD_ZIGZAGOON"]))

# 2 SANDCASTLES (DEWFORD, 2 badges): wait, brief, the MAKUHITA, report.
s = jenny(s, "SANDCASTLES", "c2_wait", keys=["A"] * 6)
s = stamps(s, 2, "c2_gate")
s = jenny(s, "SANDCASTLES", "c2_brief")
s = lead(s, "SANDCASTLES", "c2_lead", keys=["A"] * 6)
s = jenny(s, "SANDCASTLES", "c2_report", keys=["A"] * 24)

# 3 SHOPLIFTER (MAUVILLE, 3 badges): brief, the wild KECLEON (A through the battle), report.
s = stamps(s, 3, "c3_gate")
s = jenny(s, "SHOPLIFTER", "c3_brief")
s = lead(s, "SHOPLIFTER", "c3_lead", keys=["A"] * 70, wait=120)
s = jenny(s, "SHOPLIFTER", "c3_report", keys=["A"] * 24)

# 4 BAD_LUCK (FORTREE, 5 badges): the ABSOL already seen before she asks ("already", then the report).
s = stamps(s, 5, "c4_gate")
s = E.poke(s, f"{OUT}/c4_absol.ss", flags_on=[C["FLAG_HOENN_ABSOL_WOKEN"]])
s = jenny(s, "BAD_LUCK", "c4_already", keys=["A"] * 30)

five = s
# 5 SNORING (PACIFIDLOG, 7 badges): brief, the WAILORD woken, report + the finale, then the done line.
s = stamps(s, 7, "c5_gate")
s = jenny(s, "SNORING", "c5_brief")
s = E.poke(s, f"{OUT}/c5_wailord.ss", flags_on=[C["FLAG_HOENN_WAILORD_MOVED"]])
s = jenny(s, "SNORING", "c5_report", keys=["A"] * 30)
print("finale (DOLL, first region):", E.getflag(s, C["FLAG_HOENN_JENNY_GOT_DOLL"]))
s = jenny(s, "SNORING", "c5_done", keys=["A"] * 6)
talk_at(s, "PacifidlogTown", 10, 23, "m5_girl", keys=["A"] * 6, spot=(11, 23, "LEFT"))
print("girl told:", E.getflag(f"{OUT}/m5_girl.ss", C["FLAG_HOENN_JENNY_TOLD_SNORING"]))
json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, "jenny_hoenn_log.json"), "w"), indent=1)
