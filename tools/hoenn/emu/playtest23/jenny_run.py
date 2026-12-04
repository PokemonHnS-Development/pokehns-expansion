"""2.3 P11: play OFFICER JENNY's Johto cases end to end in the emulator.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
    python3 .../playtest23/jenny_run.py
Writes screenshots and a log (jenny_log.json) to ~/emu/p23/. Each step prints the
texts read back, the tracker var and where the player is."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "playtest21"))
import pt
from pt import Emu, map_of, resolve, battle_npc, spots_next_to
from p21lib import script_status
import re, glob

OUT = "p23"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_JENNY_JOHTO", "VAR_HOENN_JENNY_CALLS", "VAR_AZALEA_TOWN_STATE", "VAR_GOLDENROD_CITY_STATE",
            "FLAG_HOENN_SNEASEL_STASH", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_JENNY_GOT_GROWLITHE",
            "FLAG_HOENN_JENNY_HIDE_JOHTO", "FLAG_HOENN_JENNY_LEAD_JOHTO")
# Every other event call's flag, so only JENNY's call can ring in these tests.
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF = resolve(*CALL_FLAGS)
CALL_ON = [v for k, v in CF.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
CALL_ON += list(range(CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
CASES = {c["key"]: c for c in json.load(open(os.path.join(pt.ROOT, "data/hoenn/jenny_cases.json")))["cases"]}
LOG = []


def tracker(s):
    return E.getvar(s, C["VAR_HOENN_JENNY_JOHTO"])


def talk_at(s, m, x, y, name, keys=None, wait=100):
    """Warp next to (x,y) on map m, face it and talk; screenshots name_N.png."""
    g, n = map_of(m)
    for px, py, key in spots_next_to(m, x, y):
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
            print("   ", x_[:160])
        return out
    raise SystemExit(f"{name}: no free tile next to {m} ({x},{y})")


def jenny(s, key, name, **kw):
    c = CASES[key]["city"]
    return talk_at(s, c["map"], c["x"], c["y"], name, **kw)


def lead(s, key, name):
    l = CASES[key]["lead"]
    if l["kind"] == "trainer":
        t, won = battle_npc(E, s, l["map"], l["x"], l["y"], f"{OUT}/{name}.ss", shots=f"{OUT}/{name}")
        out = f"{OUT}/{name}.ss"
        rec = {"step": name, "map": l["map"], "texts": t, "won": won, "tracker": tracker(out)}
        LOG.append(rec)
        print(f"== {name}: won {won} tracker {rec['tracker']}")
        for x_ in t:
            print("   ", x_[:160])
        return out
    return talk_at(s, l["map"], l["x"], l["y"], name)


def walk_for_call(s, m, x, y, name):
    """Walk back and forth outdoors until the event call rings (every 16 steps)."""
    g, n = map_of(m)
    w = E.go(s, g, n, x, y, f"{OUT}/_c.ss")
    out = f"{OUT}/{name}.ss"
    t = []
    for _ in range(3):
        t += E.walk_read(w, out, "LR" * 40, shots=f"{OUT}/{name}", after=10)
        E.steps(out, out, [("A", 4), ("wait", 40)] * 6 + [("B", 4), ("wait", 40)] * 3)
        if any("JENNY" in x for x in t):
            break
        w = out
    LOG.append({"step": name, "texts": t, "calls": E.getvar(out, C["VAR_HOENN_JENNY_CALLS"])})
    print(f"== {name}: calls var {E.getvar(out, C['VAR_HOENN_JENNY_CALLS'])}")
    for x_ in t:
        print("   ", x_[:160])
    return out


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/start.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"]] + CALL_ON,
           vars_={C["VAR_AZALEA_TOWN_STATE"]: 0, C["VAR_GOLDENROD_CITY_STATE"]: 0})

# 1 SENTRET: brief, remind, the lead, report, the call from AZALEA.
s = jenny(s, "SENTRET", "c1_brief")
s = jenny(s, "SENTRET", "c1_remind", keys=["A"] * 4)
s = lead(s, "SENTRET", "c1_lead")
s = jenny(s, "SENTRET", "c1_report", keys=["A"] * 24)
s = walk_for_call(s, "CherrygroveCity_hns", 36, 10, "c1_call")
# She's gone from CHERRYGROVE: a screenshot of her tile.
g, n = map_of("CherrygroveCity_hns")
E.steps(E.go(s, g, n, 30, 18, f"{OUT}/_g.ss"), f"{OUT}/c1_gone.ss", [("wait", 30), ("shot", f"{OUT}/c1_gone.png")])

# 2 TAILS: wait (the WELL), brief once BUGSY's done, the grunt, report.
s = jenny(s, "TAILS", "c2_wait", keys=["A"] * 6)
s = E.poke(s, f"{OUT}/c2_gate.ss", vars_={C["VAR_AZALEA_TOWN_STATE"]: 5})
s = jenny(s, "TAILS", "c2_brief")
s = lead(s, "TAILS", "c2_lead")
s = jenny(s, "TAILS", "c2_report", keys=["A"] * 24)
s = walk_for_call(s, "AzaleaTown_hns", 40, 18, "c2_call")

# 3 MEDICINE (4 badges: the debug save has them all).
s = jenny(s, "MEDICINE", "c3_brief")
s = lead(s, "MEDICINE", "c3_lead")
s = jenny(s, "MEDICINE", "c3_report", keys=["A"] * 24)
s = walk_for_call(s, "OlivineCity_hns", 20, 46, "c3_call")

# 4 UNDERGROUND: both waits (before and during the takeover), then the brief.
s = jenny(s, "UNDERGROUND", "c4_wait_before", keys=["A"] * 6)
s = E.poke(s, f"{OUT}/c4_g6.ss", vars_={C["VAR_GOLDENROD_CITY_STATE"]: 6})
s = jenny(s, "UNDERGROUND", "c4_wait_takeover", keys=["A"] * 6)
s = E.poke(s, f"{OUT}/c4_g10.ss", vars_={C["VAR_GOLDENROD_CITY_STATE"]: 10})
s = jenny(s, "UNDERGROUND", "c4_brief")
s = lead(s, "UNDERGROUND", "c4_lead")
s = jenny(s, "UNDERGROUND", "c4_report", keys=["A"] * 24)
s = walk_for_call(s, "BlackthornCity_hns", 20, 44, "c4_call")
before5 = s

# 5 ICE_THIEF: brief, remind, the SNEASEL found, report + the GROWLITHE, then her done line.
s = jenny(s, "ICE_THIEF", "c5_brief")
s = jenny(s, "ICE_THIEF", "c5_remind", keys=["A"] * 4)
s = E.poke(s, f"{OUT}/c5_found.ss", flags_on=[C["FLAG_HOENN_SNEASEL_STASH"]])
s = jenny(s, "ICE_THIEF", "c5_report", keys=["A"] * 30)
print("GROWLITHE given:", E.getflag(s, C["FLAG_HOENN_JENNY_GOT_GROWLITHE"]))
s = jenny(s, "ICE_THIEF", "c5_done", keys=["A"] * 6)
s = walk_for_call(s, "BlackthornCity_hns", 20, 44, "c5_nocall")

# Edge: the SNEASEL found before she asks (BRIEF_DONE: "already", then the report).
s = E.poke(before5, f"{OUT}/c5b_pre.ss", flags_on=[C["FLAG_HOENN_SNEASEL_STASH"]])
s = jenny(s, "ICE_THIEF", "c5b_already", keys=["A"] * 30 + ["B"] * 4 + ["A"] * 8)
print("GROWLITHE given (already):", E.getflag(s, C["FLAG_HOENN_JENNY_GOT_GROWLITHE"]), "tracker", tracker(s))

json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, "jenny_log.json"), "w"), indent=1)
