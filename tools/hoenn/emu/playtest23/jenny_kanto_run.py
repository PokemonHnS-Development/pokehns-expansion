"""2.3 P11b: play OFFICER JENNY's KANTO cases end to end in the emulator.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
    python3 .../playtest23/jenny_kanto_run.py
Writes screenshots and a log (jenny_kanto_log.json) to ~/emu/p23k/. Uses the
helpers of jenny_run.py's JOHTO run (same harness)."""
import json, os, sys, re, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "playtest21"))
import pt
from pt import Emu, map_of, resolve, battle_npc, spots_next_to
from p21lib import script_status

OUT = "p23k"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_JENNY_KANTO", "VAR_HOENN_JENNY_CALLS", "FLAG_HAS_MATCH_CALL", "FLAG_RETURNED_MACHINE_PART",
            "FLAG_HOENN_SQUIRTLE_DONE", "FLAG_HOENN_GENGAR_DONE", "FLAG_HOENN_JENNY_GAUNTLET_WON",
            "FLAG_HOENN_JENNY_GOT_DOLL", "FLAG_HOENN_JENNY_HIDE_KANTO", "FLAG_HOENN_JENNY_LEAD_KANTO",
            "FLAG_HOENN_JENNY_TOLD_SQUIRTLE", "FLAG_HOENN_JENNY_TOLD_LOOKOUT", "FLAG_HOENN_JENNY_TOLD_LOOKOUT_2",
            "FLAG_HOENN_JENNY_TOLD_BACK_ROOM", "FLAG_HOENN_JENNY_TOLD_SHADOWS", "FLAG_HOENN_JENNY_TOLD_GAUNTLET",
            "FLAG_SYS_GAME_CLEAR", "FLAG_DISABLE_TRAINERS",
            *["FLAG_BADGE%02d_GET" % i for i in range(9, 17)])
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF = resolve(*CALL_FLAGS)
CALL_ON = [v for k, v in CF.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
CALL_ON += list(range(CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
CASES = {c["key"]: c for c in json.load(open(os.path.join(pt.ROOT, "data/hoenn/jenny_cases.json")))["cases"]}
LOG = []
BADGE = lambda n: C["FLAG_BADGE%02d_GET" % n]


def tracker(s):
    return E.getvar(s, C["VAR_HOENN_JENNY_KANTO"])


def talk_at(s, m, x, y, name, keys=None, wait=100, only=None):
    g, n = map_of(m)
    for px, py, key in spots_next_to(m, x, y):
        if only and key != only:
            continue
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
    if "x" not in c:  # VERMILION: the existing officer at (31,17)
        c = dict(c, x=31, y=17)
    return talk_at(s, c["map"], c["x"], c["y"], name, **kw)


def lead(s, key, name, pre=12):
    l = CASES[key]["lead"]
    t, won = battle_npc(E, s, l["map"], l["x"], l["y"], f"{OUT}/{name}.ss", pre=pre, shots=f"{OUT}/{name}")
    out = f"{OUT}/{name}.ss"
    LOG.append({"step": name, "map": l["map"], "texts": t, "won": won, "tracker": tracker(out)})
    print(f"== {name}: won {won} tracker {tracker(out)}")
    for x_ in t:
        print("   ", x_[:160])
    return out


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
        print("   ", x_[:160])
    return out


def gauntlet(s, name, from_key=None):
    """Talk to VIRIDIAN's JENNY, say YES, and win every fight, reading the scene."""
    c = CASES["GAUNTLET"]["city"]
    g, n = map_of(c["map"])
    px, py, key = {"UP": (45, 18, "UP"), "LEFT": (46, 17, "LEFT"), "DOWN": (45, 16, "DOWN"), "RIGHT": (44, 17, "RIGHT")}[from_key or "RIGHT"]
    w = E.go(E.set_battle_style(E.heal(s, f"{OUT}/_gh.ss"), f"{OUT}/_gs.ss"), g, n, px, py, f"{OUT}/_gw.ss")
    cur = f"{OUT}/{name}.ss"
    texts = E.talk(w, cur, face=key, keys=["A"] * 8, wait=100, shots=f"{OUT}/{name}_talk")
    k = 0
    for i in range(80):
        if E.where(cur)[3]:
            E.unstick_party(cur)
            ft, still = E.fight(cur, cur, rounds=12, shots=f"{OUT}/{name}_b{k}", every=6)
            texts += ft
            k += 1
            continue
        t = E.talk(cur, cur, keys=["A"] * 3, wait=90, shots=f"{OUT}/{name}_s{i}")
        texts += t
        if not E.where(cur)[3] and script_status(cur) == (2, 0):
            break
    E.steps(cur, cur, [("B", 4), ("wait", 60)] * 3)
    LOG.append({"step": name, "texts": texts, "tracker": tracker(cur), "won": E.getflag(cur, C["FLAG_HOENN_JENNY_GAUNTLET_WON"])})
    print(f"== {name}: tracker {tracker(cur)} won {E.getflag(cur, C['FLAG_HOENN_JENNY_GAUNTLET_WON'])}")
    for x_ in texts:
        print("   ", x_[:160])
    return cur


if __name__ == "__main__":
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.set_weekday(s, f"{OUT}/_2.ss", "WED")
    s = E.set_hour(s, f"{OUT}/_3.ss", 12)
    s = E.poke(s, f"{OUT}/start.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_SYS_GAME_CLEAR"]] + CALL_ON,
               flags_off=[BADGE(i) for i in range(9, 17)] + [C["FLAG_RETURNED_MACHINE_PART"], C["FLAG_HOENN_SQUIRTLE_DONE"],
                                                             C["FLAG_HOENN_GENGAR_DONE"]])
    stage = sys.argv[1] if len(sys.argv) > 1 else "all"
    if stage in ("all", "1"):
        s = jenny(s, "SQUAD", "k1_brief")
        s = jenny(s, "SQUAD", "k1_remind", keys=["A"] * 6)
        s = E.poke(s, f"{OUT}/k1_done.ss", flags_on=[C["FLAG_HOENN_SQUIRTLE_DONE"]])
        s = jenny(s, "SQUAD", "k1_report", keys=["A"] * 20)
        s = walk_for_call(s, "CeruleanCity_hns", 20, 23, "k1_call")  # Dec 6: her call rings near her NEW city
        talk_at(s, "VermilionCity_Gym_hns", 5, 2, "m1_surge", keys=["A"] * 4 + ["B"] * 6)
        # 2 LOOKOUT
        s = jenny(s, "LOOKOUT", "k2_wait", keys=["A"] * 5)
        s = E.poke(s, f"{OUT}/k2_gate.ss", flags_on=[C["FLAG_RETURNED_MACHINE_PART"], BADGE(9), BADGE(10)])
        s = jenny(s, "LOOKOUT", "k2_brief")
        s = lead(s, "LOOKOUT", "k2_lead")
        s = jenny(s, "LOOKOUT", "k2_report", keys=["A"] * 20)
        s = walk_for_call(s, "CeladonCity_hns", 35, 27, "k2_call")  # Dec 6: her call rings near her NEW city
        talk_at(s, "CeruleanCity_Gym_hns", 7, 6, "m2_misty", keys=["A"] * 4 + ["B"] * 6)
        E.steps(s, f"{OUT}/k2_saved.ss", [("wait", 2)])
    if stage == "3":
        s = f"{OUT}/k2_saved.ss"
    if stage in ("all", "3"):
        # 3 BACK_ROOM: wait (under 4 KANTO badges), brief by day, no janitor by day, then night
        s = jenny(s, "BACK_ROOM", "k3_wait", keys=["A"] * 5)
        s = E.poke(s, f"{OUT}/k3_gate.ss", flags_on=[BADGE(i) for i in range(9, 13)])
        s = jenny(s, "BACK_ROOM", "k3_brief")
        g, n = map_of("CeladonCity_hns")
        d = E.go(s, g, n, 41, 18, f"{OUT}/_d.ss")
        E.steps(d, f"{OUT}/k3_day.ss", [("wait", 30), ("shot", f"{OUT}/k3_alley_day.png")])
        print("lead flag by day (1 = hidden):", E.getflag(d, C["FLAG_HOENN_JENNY_LEAD_KANTO"]))
        s = E.set_hour(s, f"{OUT}/_n.ss", 22)
        nn = E.go(s, g, n, 41, 18, f"{OUT}/_n2.ss")
        E.steps(nn, f"{OUT}/k3_night.ss", [("wait", 30), ("shot", f"{OUT}/k3_alley_night.png")])
        print("lead flag at night (0 = out):", E.getflag(nn, C["FLAG_HOENN_JENNY_LEAD_KANTO"]))
        s = lead(nn, "BACK_ROOM", "k3_lead")
        s = E.set_hour(s, f"{OUT}/_d2.ss", 12)
        s = jenny(s, "BACK_ROOM", "k3_report", keys=["A"] * 20)
        talk_at(s, "CeladonCity_Gym_hns", 6, 4, "m3_erika", keys=["A"] * 4 + ["B"] * 6)
        # 4 SHADOWS (the GENGAR done before she asks: "already")
        s = E.poke(s, f"{OUT}/k4_gate.ss", flags_on=[BADGE(13), BADGE(14), C["FLAG_HOENN_GENGAR_DONE"]])
        s = jenny(s, "SHADOWS", "k4_already", keys=["A"] * 20)
        talk_at(s, "LavenderTown_SoulHouse_hns", 11, 11, "m4_fuji", keys=["A"] * 4 + ["B"] * 6)
        E.steps(s, f"{OUT}/k4_saved.ss", [("wait", 2)])
    if stage == "5":
        s = f"{OUT}/k4_saved.ss"
    if stage in ("all", "5"):
        s = jenny(s, "GAUNTLET", "k5_wait", keys=["A"] * 5)
        s = E.poke(s, f"{OUT}/k5_gate.ss", flags_on=[BADGE(15)])
        # brief, then NO
        s = jenny(s, "GAUNTLET", "k5_brief_no", keys=["A"] + ["B"] * 12)  # B reads on and answers NO
        s = gauntlet(s, "k5_gauntlet", from_key="LEFT")
        print("DOLL given:", E.getflag(s, C["FLAG_HOENN_JENNY_GOT_DOLL"]))
        s = jenny(s, "GAUNTLET", "k5_done", keys=["A"] * 6)
        talk_at(s, "ViridianCity_Gym_hns", 5, 2, "m5_blue", keys=["A"] * 4 + ["B"] * 6)
    json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, "jenny_kanto_log.json"), "w"), indent=1)
