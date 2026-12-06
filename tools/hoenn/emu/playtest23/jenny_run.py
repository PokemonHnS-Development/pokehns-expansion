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
C = resolve("VAR_HOENN_JENNY_JOHTO", "VAR_NEWBARKTOWN_LABSTATE", "VAR_HOENN_JENNY_CALLS", "VAR_AZALEA_TOWN_STATE", "VAR_GOLDENROD_CITY_STATE",
            "FLAG_HOENN_SNEASEL_STASH", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_JENNY_GOT_DOLL",
            "FLAG_HOENN_JENNY_HIDE_JOHTO", "FLAG_HOENN_JENNY_LEAD_JOHTO", "FLAG_HIDE_KURT_1", "FLAG_HIDE_KURT_2",
            "FLAG_HIDE_GOLDENROD_ROCKETS", "FLAG_HIDE_GOLDENROD_NPCS", "FLAG_HIDE_GOLDENROD_RADIOTOWER_DIRECTOR",
            "FLAG_HOENN_JENNY_HIDE_STANDOFF", "FLAG_HOENN_JENNY_TOLD_SENTRET", "FLAG_HOENN_JENNY_TOLD_ICE_THIEF")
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
        print("   ", x_[:160])
    return out


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(s, f"{OUT}/_2.ss", "WED")  # no leader away on a weekend (CLAIR's mention)
s = E.poke(s, f"{OUT}/start.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"]] + CALL_ON,
           vars_={C["VAR_AZALEA_TOWN_STATE"]: 0, C["VAR_GOLDENROD_CITY_STATE"]: 0,
                  C["VAR_NEWBARKTOWN_LABSTATE"]: 5})  # past ELM's lab scene, where she asks SILVER's name

# 1 SENTRET: brief, remind, the lead, report, the call from AZALEA.
s = jenny(s, "SENTRET", "c1_brief")
s = jenny(s, "SENTRET", "c1_remind", keys=["A"] * 4)
s = lead(s, "SENTRET", "c1_lead")
s = jenny(s, "SENTRET", "c1_report", keys=["A"] * 24)
s = walk_for_call(s, "AzaleaTown_hns", 40, 18, "c1_call")  # Dec 6: her call rings near her NEW city
# PROF. ELM mentions her once (then his own talk), and only once.
m1 = talk_at(s, "NewBarkTown_Lab_hns", 6, 3, "m1_elm", keys=["A"] * 6 + ["B"] * 4)
talk_at(m1, "NewBarkTown_Lab_hns", 6, 3, "m1_elm_again", keys=["A"] * 4)
print("ELM told:", E.getflag(m1, C["FLAG_HOENN_JENNY_TOLD_SENTRET"]))
# She's gone from CHERRYGROVE: a screenshot of her tile.
g, n = map_of("CherrygroveCity_hns")
E.steps(E.go(s, g, n, 30, 18, f"{OUT}/_g.ss"), f"{OUT}/c1_gone.ss", [("wait", 30), ("shot", f"{OUT}/c1_gone.png")])

# 2 TAILS: wait (the WELL), brief once BUGSY's done, the grunt, report.
s = jenny(s, "TAILS", "c2_wait", keys=["A"] * 6)
s = E.poke(s, f"{OUT}/c2_gate.ss", vars_={C["VAR_AZALEA_TOWN_STATE"]: 5})
s = jenny(s, "TAILS", "c2_brief")
s = lead(s, "TAILS", "c2_lead")
s = jenny(s, "TAILS", "c2_report", keys=["A"] * 24)
s = walk_for_call(s, "OlivineCity_hns", 20, 46, "c2_call")  # Dec 6: her call rings near her NEW city
k = E.poke(s, f"{OUT}/m2_pre.ss", flags_on=[C["FLAG_HIDE_KURT_1"]], flags_off=[C["FLAG_HIDE_KURT_2"]])
talk_at(k, "AzaleaTown_KurtsHouse_hns", 15, 3, "m2_kurt", keys=["A"] * 4 + ["B"] * 6)

# 3 MEDICINE (4 badges: the debug save has them all).
s = jenny(s, "MEDICINE", "c3_brief")
s = lead(s, "MEDICINE", "c3_lead")
s = jenny(s, "MEDICINE", "c3_report", keys=["A"] * 24)
s = walk_for_call(s, "GoldenrodCity_hns", 22, 24, "c3_call")  # Dec 6: her call rings near her NEW city
talk_at(s, "CianwoodShop_hns", 8, 7, "m3_pharmacist", keys=["A"] * 8 + ["B"] * 4)

# 4 UNDERGROUND: both waits (before and during the takeover), then the brief.
s = jenny(s, "UNDERGROUND", "c4_wait_before", keys=["A"] * 6)
# The takeover (MAHOGANY's state): she's in GOLDENROD's street with ARCANINE, not at the entrance.
t6 = E.poke(s, f"{OUT}/c4_g6.ss", vars_={C["VAR_GOLDENROD_CITY_STATE"]: 6},
            flags_on=[C["FLAG_HIDE_GOLDENROD_NPCS"]], flags_off=[C["FLAG_HIDE_GOLDENROD_ROCKETS"]])
g, n = map_of("GoldenrodCity_hns")
w = E.go(t6, g, n, 22, 24, f"{OUT}/_t.ss")
E.steps(w, f"{OUT}/t_view.ss", [("wait", 60), ("shot", f"{OUT}/t_standoff.png")])
print("standoff hide flag (0 = shown):", E.getflag(w, C["FLAG_HOENN_JENNY_HIDE_STANDOFF"]),
      "JOHTO hide flag:", E.getflag(w, C["FLAG_HOENN_JENNY_HIDE_JOHTO"]))
talk_at(t6, "GoldenrodCity_hns", 21, 22, "t_jenny", keys=["A"] * 12)
talk_at(t6, "GoldenrodCity_hns", 22, 22, "t_arcanine", keys=["A"] * 4)
talk_at(t6, "GoldenrodCity_hns", 23, 22, "t_koffing", keys=["A"] * 4)
talk_at(t6, "GoldenrodCity_hns", 24, 22, "t_grunt", keys=["A"] * 6)
c = CASES["UNDERGROUND"]["city"]
g, n = map_of(c["map"])
E.steps(E.go(t6, g, n, c["x"], c["y"] + 2, f"{OUT}/_te.ss"), f"{OUT}/t_entrance.ss",
        [("wait", 60), ("shot", f"{OUT}/t_entrance_empty.png")])
s = E.poke(s, f"{OUT}/c4_g10.ss", vars_={C["VAR_GOLDENROD_CITY_STATE"]: 10})
s = jenny(s, "UNDERGROUND", "c4_brief")
s = lead(s, "UNDERGROUND", "c4_lead")
s = jenny(s, "UNDERGROUND", "c4_report", keys=["A"] * 24)
s = walk_for_call(s, "BlackthornCity_hns", 20, 44, "c4_call")
d = E.poke(s, f"{OUT}/m4_pre.ss", flags_off=[C["FLAG_HIDE_GOLDENROD_RADIOTOWER_DIRECTOR"]])
talk_at(d, "GoldenrodCity_RadioTower_5F_hns", 11, 9, "m4_director", keys=["A"] * 6 + ["B"] * 4)
before5 = s

# 5 ICE_THIEF: brief, remind, the SNEASEL found, report + the GROWLITHE DOLL, then her done line.
s = jenny(s, "ICE_THIEF", "c5_brief")
s = jenny(s, "ICE_THIEF", "c5_remind", keys=["A"] * 4)
s = E.poke(s, f"{OUT}/c5_found.ss", flags_on=[C["FLAG_HOENN_SNEASEL_STASH"]])
s = jenny(s, "ICE_THIEF", "c5_report", keys=["A"] * 30)
print("DOLL given:", E.getflag(s, C["FLAG_HOENN_JENNY_GOT_DOLL"]))
s = jenny(s, "ICE_THIEF", "c5_done", keys=["A"] * 6)
talk_at(s, "BlackthornCity_Gym_hns", 20, 5, "m5_clair", keys=["A"] * 6 + ["B"] * 6)
print("CLAIR told:", E.getflag(f"{OUT}/m5_clair.ss", C["FLAG_HOENN_JENNY_TOLD_ICE_THIEF"]))
s = walk_for_call(s, "BlackthornCity_hns", 20, 44, "c5_nocall")

# Edge: the SNEASEL found before she asks (BRIEF_DONE: "already", then the report).
s = E.poke(before5, f"{OUT}/c5b_pre.ss", flags_on=[C["FLAG_HOENN_SNEASEL_STASH"]])
s = jenny(s, "ICE_THIEF", "c5b_already", keys=["A"] * 30 + ["B"] * 4 + ["A"] * 8)
print("DOLL given (already):", E.getflag(s, C["FLAG_HOENN_JENNY_GOT_DOLL"]), "tracker", tracker(s))

json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, "jenny_log.json"), "w"), indent=1)
