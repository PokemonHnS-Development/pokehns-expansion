"""2.2.1 (Brock, Dec 6): OFFICER JENNY's move-on lines and calls know the story, and
her call waits until you're near her new city.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
    python3 .../playtest23/jenny_calls_run.py
Each scenario jumps the tracker to "lead done" for one case, pokes the story
(AZALEA's WELL, GOLDENROD's RADIO TOWER, CERULEAN's part thief), hears her report and
move line, then walks in her OLD city (the call mustn't ring there) and next to her
NEW one (it rings, with the story's text). Screenshots and jenny_calls_log.json go to
~/emu/p23c/."""
import json, os, sys, re, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "playtest21"))
import pt
from pt import Emu, map_of, resolve, spots_next_to, grid
from p21lib import script_status

OUT = "p23c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_JENNY_JOHTO", "VAR_HOENN_JENNY_KANTO", "VAR_HOENN_JENNY_HOENN", "VAR_HOENN_JENNY_CALLS",
            "VAR_NEWBARKTOWN_LABSTATE", "VAR_AZALEA_TOWN_STATE", "VAR_GOLDENROD_CITY_STATE",
            "VAR_KANTO_ROCKET_STORY_STATE", "FLAG_RETURNED_MACHINE_PART", "FLAG_HOENN_SQUIRTLE_DONE",
            "FLAG_HAS_MATCH_CALL", "FLAG_SYS_GAME_CLEAR")
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF = resolve(*CALL_FLAGS)
CALL_ON = [v for k, v in CF.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
CALL_ON += list(range(CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
CASES = {c["key"]: c for c in json.load(open(os.path.join(pt.ROOT, "data/hoenn/jenny_cases.json")))["cases"]}
REGION = {"JOHTO": 0, "KANTO": 1, "HOENN": 2}
LOG, RESULTS = [], []


def free_pair(m, x, y):
    """The walkable tile nearest (x,y) with a walkable tile to its right (room to pace)."""
    g = grid(m)
    best = None
    for py, row in enumerate(g):
        for px in range(len(row) - 1):
            if row[px] == "." and row[px + 1] == ".":
                d = abs(px - x) + abs(py - y)
                if best is None or d < best[0]:
                    best = (d, px, py)
    return best[1], best[2]


def talk_jenny(s, key, name, keys):
    c = CASES[key]["city"]
    m = c["map"]
    x, y = c.get("x"), c.get("y")
    if x is None:  # VERMILION: the 2.0 officer object is her
        o = [o for o in json.load(open(os.path.join(pt.ROOT, "data/maps", m, "map.json")))["object_events"]
             if o.get("local_id") == c["local_id"]][0]
        x, y = o["x"], o["y"]
    g, n = map_of(m)
    for px, py, face in spots_next_to(m, x, y):
        w = E.go(s, g, n, px, py, f"{OUT}/_w.ss")
        if E.where(w)[1:3] != (px, py):
            continue
        out = f"{OUT}/{name}.ss"
        t = E.talk(w, out, face=face, keys=keys, wait=100, shots=f"{OUT}/{name}")
        E.steps(out, out, [("B", 4), ("wait", 60)] * 3)
        LOG.append({"step": name, "texts": t})
        print(f"== {name}")
        for x_ in t:
            print("   ", x_[:170])
        return out, t
    raise SystemExit(f"{name}: no free tile next to JENNY in {m}")


def pace(s, m, name, near=None):
    """Pace back and forth on map m for ~240 steps; returns (state, texts read)."""
    x, y = free_pair(m, *(near or (10, 10)))
    g, n = map_of(m)
    w = E.go(s, g, n, x, y, f"{OUT}/_p.ss")
    out = f"{OUT}/{name}.ss"
    t = []
    for _ in range(3):
        t += E.walk_read(w, out, "RL" * 40, shots=f"{OUT}/{name}", after=10)
        E.steps(out, out, [("A", 4), ("wait", 40)] * 6 + [("B", 4), ("wait", 40)] * 3)
        if any("JENNY" in x_ for x_ in t):
            break
        w = out
    LOG.append({"step": name, "map": m, "texts": t, "calls": E.getvar(out, C["VAR_HOENN_JENNY_CALLS"])})
    print(f"== {name} ({m} {x},{y}): calls var {E.getvar(out, C['VAR_HOENN_JENNY_CALLS']):#x}")
    for x_ in t:
        print("   ", x_[:170])
    return out, t


def check(name, ok):
    RESULTS.append((name, bool(ok)))
    print(("PASS " if ok else "FAIL ") + name)


def has(texts, words):
    """words in the texts read back (box breaks " | " and curly quotes evened out)."""
    norm = lambda t: " ".join(t.replace(" | ", " ").replace("\u2019", "'").split())
    return any(norm(words) in norm(t) for t in texts)


def scenario(base, key, tag, story, old_map, new_map, move_words, call_words, near=None, wait_words=None):
    """Report case `key` with the story poked, then check the move line, no call in the
    old city, and the call (with `call_words`) next to the new city."""
    c = CASES[key]
    region = c["region"]
    rc = [k for k, v in CASES.items() if v["region"] == region]
    n = rc.index(key)
    var = C["VAR_HOENN_JENNY_" + region]
    calls = E.getvar(base, C["VAR_HOENN_JENNY_CALLS"]) & ~(0xF << (4 * REGION[region]))
    calls |= n << (4 * REGION[region])
    s = E.poke(base, f"{OUT}/{tag}_pre.ss", flags_on=story.get("on", []), flags_off=story.get("off", []),
               vars_={var: n * 4 + 2, C["VAR_HOENN_JENNY_CALLS"]: calls, **story.get("vars", {})})
    s, t = talk_jenny(s, key, f"{tag}_report", ["A"] * 24)
    check(f"{tag}: move line says {move_words!r}", has(t, move_words))
    if not call_words:
        return s
    s, t = pace(s, old_map, f"{tag}_oldcity")
    check(f"{tag}: no call in {old_map}", not any("JENNY" in x for x in t))
    s, t = pace(s, new_map, f"{tag}_call", near)
    check(f"{tag}: call near {new_map} says {call_words!r}", has(t, call_words))
    if wait_words:
        nxt = rc[n + 1]
        _, t = talk_jenny(s, nxt, f"{tag}_wait", ["A"] * 6)
        check(f"{tag}: {nxt} wait line says {wait_words!r}", has(t, wait_words))
    return s


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(s, f"{OUT}/_2.ss", "WED")
s = E.set_hour(s, f"{OUT}/_3.ss", 12)
base = E.poke(s, f"{OUT}/start.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_SYS_GAME_CLEAR"]] + CALL_ON,
              vars_={C["VAR_NEWBARKTOWN_LABSTATE"]: 5, C["VAR_AZALEA_TOWN_STATE"]: 0,
                     C["VAR_GOLDENROD_CITY_STATE"]: 0, C["VAR_KANTO_ROCKET_STORY_STATE"]: 0},
              flags_off=[C["FLAG_RETURNED_MACHINE_PART"]])
AZ, GR, KR = C["VAR_AZALEA_TOWN_STATE"], C["VAR_GOLDENROD_CITY_STATE"], C["VAR_KANTO_ROCKET_STORY_STATE"]

# JOHTO 1 -> AZALEA: the WELL not cleared yet (the old lines), then already cleared.
scenario(base, "SENTRET", "j1_plain", {}, "CherrygroveCity_hns", "Route33_hns",
         "Something's going on at the SLOWPOKE WELL", "The WELL is full of TEAM ROCKET")
scenario(base, "SENTRET", "j1_well", {"vars": {AZ: 3}}, "CherrygroveCity_hns", "AzaleaTown_hns",
         "a TRAINER already chased them out", "who cleared ROCKET out of the WELL", near=(40, 18),
         wait_words="before I even got here")
# JOHTO 3 -> GOLDENROD: the RADIO TOWER untouched, held (6-9) and freed (10+).
scenario(base, "MEDICINE", "j3_plain", {}, "OlivineCity_hns", "Route35_hns",
         "to watch the RADIO TOWER", "Something's about to happen")
# The takeover: she can't report in OLIVINE during it (she's at GOLDENROD's standoff), but it can
# start after her report and before her call.
s = scenario(base, "MEDICINE", "j3_report", {}, "OlivineCity_hns", "OlivineCity_hns", "to watch the RADIO TOWER", "")
s = E.poke(s, f"{OUT}/j3_takeover_pre.ss", vars_={GR: 6, C["VAR_HOENN_JENNY_CALLS"]: 2})
s, t = pace(s, "Route34_hns", "j3_takeover_call")
check("j3_takeover: call near Route34_hns says 'my ARCANINE is holding one of them'", has(t, "my ARCANINE is holding one of them"))
scenario(base, "MEDICINE", "j3_freed", {"vars": {GR: 10}}, "OlivineCity_hns", "GoldenrodCity_hns",
         "you already ran ROCKET out of the RADIO TOWER", "The RADIO TOWER is free", near=(22, 24))
# KANTO 1 -> CERULEAN: the thief not met, beaten on ROUTE 24, and the part returned.
k = E.poke(base, f"{OUT}/k_pre.ss", flags_on=[C["FLAG_HOENN_SQUIRTLE_DONE"]])
scenario(k, "SQUAD", "k1_plain", {}, "VermilionCity_hns", "Route5_hns",
         "people in black on the cape", "Someone stole a part from the POWER PLANT")
scenario(k, "SQUAD", "k1_beaten", {"vars": {KR: 5}}, "VermilionCity_hns", "CeruleanCity_hns",
         "You already beat him on ROUTE 24", "You beat the part thief already", near=(20, 23),
         wait_words="You beat the ROCKET who stole the part")
scenario(k, "SQUAD", "k1_returned", {"vars": {KR: 7}, "on": [C["FLAG_RETURNED_MACHINE_PART"]]},
         "VermilionCity_hns", "Route9_hns", "a TRAINER beat him and brought it back", "the thief had a friend")
# HOENN 1 -> DEWFORD (no ROCKET): the call waits for DEWFORD's waters too.
scenario(base, "ZIGZAGOON", "h1", {}, "OldaleTown", "DewfordTown",
         "They're sending me to DEWFORD", "I'm in DEWFORD now", near=(8, 14))

json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, "jenny_calls_log.json"), "w"), indent=1)
print("\n%d/%d passed" % (sum(ok for _, ok in RESULTS), len(RESULTS)))
for name, ok in RESULTS:
    if not ok:
        print("FAIL", name)
