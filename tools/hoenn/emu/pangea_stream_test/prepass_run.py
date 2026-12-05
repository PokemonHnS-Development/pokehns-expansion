"""Hoenn & Seek 2.2-32a, Claude's pre-pass: one run from PANGEA's real unlock to the credits.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_stream_test/prepass_run.py OUT_DIR [--hour H]

Earlier tests each checked one piece from a debug warp (flow_test in the 2.2 review
used the debug unlock; join_test steps onto each edge trigger on its own). This run
plays it the way a player would, in one go, on the debug ROM and mkbase.sh's save
(pt/base.ss: every HM, all badges):

  1. THE UNLOCK, for real (no debug flag): the five conditions are poked one by one
     (HnS + Kanto + Hoenn champion, the 416 in-scope species caught, every journal
     entry found, the final RED beaten, the three friends beaten on HARD). With four
     of five, KURT says the shrine stirs and the ILEX shrine is still only a shrine;
     with all five but no CELEBI in the party, the shrine waits for one (2.2-40);
     with all five and a CELEBI, ELM calls and your CELEBI takes you to THE EDGE
     and follows you there.
  2. THE JOURNEY: walked, not warped. Every leg is a path on the map's own tiles
     (collision, elevation, water with SURF), from where you stand to a join's edge
     trigger, re-planned whenever a Pokémon wanders into the way. THE DEEP is reached
     by DIVE from THE SHORE and left by surfacing. Order:
        EDGE -> RIVERLANDS -> SHORE -> (DEEP) -> SHORE -> RUINS (the gate must be shut)
        -> CAVERNS -> FOREST -> CAVERNS -> HIGHLANDS -> EMBER -> HIGHLANDS -> FROST
        -> HIGHLANDS -> DUNES -> HIGHLANDS -> CAVERNS -> RUINS (the gate opens) -> HEART.
     After each map: its visited flag, a screenshot, and the stream's slot count.
  3. THE END: talk to CLAUDE, say YES, let the credits run, Continue from the title
     screen; you must wake at the ILEX shrine (32,37), and ETHAN or LYRA must find you
     there (2.2-39; MAY's call before that).

CLAUDE's message is never read into this script's output or screenshotted (2.2 plan,
section 2): during the scene the script only presses A and waits.

Prints one line per step and "ALL OK" or the failures at the end.
"""
import json
import subprocess, os, sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "hoenn"))
import pt  # noqa: E402
import mon  # noqa: E402
import struct  # noqa: E402
import gen_hoenn_pangea as gp  # noqa: E402
from gen_hoenn_ow_mons import MB, WATER  # noqa: E402
from gen_hoenn_pangea import LAND, SEAWEED  # noqa: E402

OUT = sys.argv[1]
HOUR = int(sys.argv[sys.argv.index("--hour") + 1]) if "--hour" in sys.argv else 13
os.makedirs(OUT, exist_ok=True)
EMU = os.path.expanduser("~/emu")
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
DIVEABLE = {MB[n] for n in ("MB_DEEP_WATER", "MB_SOOTOPOLIS_DEEP_WATER", "MB_INTERIOR_DEEP_WATER") if n in MB}
NO_WALK = {MB[n] for n in ("MB_WATERFALL",) if n in MB}
fails = []


def check(ok, what):
    print(f"  {'OK ' if ok else 'BAD'} {what}", flush=True)
    if not ok:
        fails.append(what)
    return ok


# ---------------------------------------------------------------- the map's tiles
_cells = {}


def cells(mapname):
    if mapname not in _cells:
        m = json.load(open(os.path.join(ROOT, "data/maps", mapname, "map.json")))
        w, h, c = gp.cells(m["layout"])
        fixed = {(o["x"], o["y"]) for o in m.get("object_events", []) if not gp.is_slot(o)}
        _cells[mapname] = (w, h, c, fixed, m)
    return _cells[mapname]


def passable(c, a, b, water_ok=True):
    """Can you step from tile a to tile b? (collision, elevation, ground or surf water)"""
    col, e1, beh = c[b]
    if col or beh in NO_WALK:
        return False
    wet = beh in WATER
    if wet and not water_ok:
        return False
    if not wet and beh not in LAND and beh not in SEAWEED:
        return False
    e0 = c[a][1]
    if not wet and c[a][2] not in WATER and e0 not in (0, 15) and e1 not in (0, 15) and e0 != e1:
        return False
    return True


def bfs(mapname, start, goals, blocked):
    w, h, c, fixed, _ = cells(mapname)
    prev = {start: None}
    q = deque([start])
    while q:
        cur = q.popleft()
        if cur in goals:
            path = []
            while prev[cur]:
                cur, k = prev[cur]
                path.append(k)
            return "".join(reversed(path))
        for k, (dx, dy) in (("U", (0, -1)), ("D", (0, 1)), ("L", (-1, 0)), ("R", (1, 0))):
            n = (cur[0] + dx, cur[1] + dy)
            if n in prev or not (0 <= n[0] < w and 0 <= n[1] < h) or n in fixed or n in blocked:
                continue
            if not passable(c, cur, n):
                continue
            prev[n] = (cur, k)
            q.append(n)
    return None


KEYS = {"U": "UP", "D": "DOWN", "L": "LEFT", "R": "RIGHT"}
DXY = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}
SURF_IN = ["press A 4", "wait 70", "press A 4", "wait 70", "press A 4", "wait 120"]


def walk_to(state, goals, label, max_tries=40):
    """Walk from where you are to any tile in `goals` (on the current map). Returns the
    state and where() after the last step. A goal that's a join trigger ends on the
    next map, which is what the caller checks."""
    name, x, y, _ = e.where(state)
    blocked = set()
    for t in range(max_tries):
        path = bfs(name, (x, y), goals, blocked)
        if path is None:
            if blocked:
                blocked.clear()
                continue
            print(f"  no path on {name} from ({x},{y}) to {sorted(goals)[:3]}...", flush=True)
            return state, (name, x, y)
        if path == "":
            return state, (name, x, y)
        w, h, c, _, _ = cells(name)
        cmds = [f"loadstate {state}"]
        cx, cy = x, y
        for k in path[:12]:
            nx, ny = cx + DXY[k][0], cy + DXY[k][1]
            surf_in = c[nx, ny][2] in WATER and c[cx, cy][2] not in WATER
            cmds += [f"press {KEYS[k]} 16", "wait 4"]
            if surf_in:
                cmds += SURF_IN
            cx, cy = nx, ny
        cmds += ["wait 30", f"savestate _pp_w.ss"]
        e.run(cmds)
        state = "_pp_w.ss"
        n2, x2, y2, battle = e.where(state)
        if n2 != name:  # through a join (or a warp)
            return state, (n2, x2, y2)
        if (x2, y2) == (cx, cy):
            x, y = x2, y2
            continue
        # Stopped early: something (a wandering Pokémon, a message) is in the way.
        e.run([f"loadstate {state}"] + ["press B 4", "wait 30"] * 3 + ["savestate _pp_w.ss"])
        # Mark the tile you'd have stepped onto next as blocked for this plan.
        px, py = x2, y2
        replay = bfs(name, (x2, y2), goals, blocked)
        if replay:
            blocked.add((px + DXY[replay[0]][0], py + DXY[replay[0]][1]))
        if (x2, y2) == (x, y) and t > 30:
            break
        x, y = x2, y2
    return state, (name, x, y)


def edge_goals(mapname, dest_map):
    """The join triggers on `mapname` that lead to `dest_map`."""
    _, _, _, _, m = cells(mapname)
    txt = open(os.path.join(ROOT, "data/scripts/hoenn_pangea_joins.inc")).read()
    goals = set()
    for ce in m.get("coord_events", []):
        s = ce["script"]
        if s.startswith("PangeaJoin_"):
            i = txt.find(s + "::")
            line = txt[i:txt.find("\n", txt.find("warp", i))]
            if dest_map in line:
                goals.add((ce["x"], ce["y"]))
    return goals


CONST = {"Pangea_Edge_hoenn": "MAP_PANGEA_EDGE_HOENN"}


def map_const(mapname):
    return json.load(open(os.path.join(ROOT, "data/maps", mapname, "map.json")))["id"]


def visited_flags(state):
    base = pt.resolve("FLAG_HOENN_PANGEA_VISITED_FIRST")["FLAG_HOENN_PANGEA_VISITED_FIRST"]
    return [e.getflag(state, base + i) for i in range(12)]


def slots_out(state):
    """How many object events are active (the stream's Pokémon plus everyone else)."""
    obj = e.s("gObjectEvents")
    out = e.run([f"loadstate {state}"] + [f"r8 {obj + 0x24 * i:x}" for i in range(16)])
    return sum(int(l.split(": ")[1], 16) & 1 for l in out)


def phone_walk(state, out, who, shots, rounds=150):
    """Walk up and down outdoors until `who`'s call rings, answering every call on the
    way (mkbase.sh's save has every badge, so other event calls are due first and ring
    one by one, spaced out). Returns every text read."""
    texts = []
    state = e.poke(state, out, vars_={0x4021: 250})  # VAR_REPEL_STEP_COUNT: no wild battles
    gap = int(subprocess.check_output(["sh", "-c", "nm pt.elf | grep ' sEventCallGap$'"], text=True).split()[0], 16)
    for r in range(rounds):
        # Part 38's spacing (256 steps between event calls) only slows the test: the
        # calls still ring one at a time, in their order.
        e.run([f"loadstate {state}", f"w8 {gap:x} 0", "wait 2", f"savestate {out}"])
        state = out
        t = e.walk_read(state, out, "UDUDUDUDUDUDUDUDUDUDUDUDUDUDUDUDUDUD", shots=f"{shots}_{r}" if r < 2 else None)
        texts += t
        state = out
        for x in t:
            if "It's" in x.replace("’", "'")[:40] or x.split(":")[0].isupper():
                print(f"    call: {x[:70]}", flush=True)
        if any(who in x and ("shrine" in x.lower() or "PANGEA" in x or "heart" in x.lower()) for x in t):
            break
    return texts


# ---------------------------------------------------------------- 1. the unlock
def unlock(state):
    print("1. THE UNLOCK (real conditions, no debug flag)", flush=True)
    names = ["FLAG_SYS_GAME_CLEAR", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
             "FLAG_HOENN_HARD_BEAT_BRIDGETTE", "FLAG_HOENN_HARD_BEAT_AIDAN", "FLAG_HOENN_HARD_BEAT_BROCK",
             "TRAINER_FLAGS_START", "TRAINER_RED_POSTOBC_HNS", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_BM_PHONE",
             "FLAG_HOENN_PANGEA_DEBUG_UNLOCK", "FLAG_SYS_POKEDEX_GET", "FLAG_SYS_POKENAV_GET",
             "SPECIES_CELEBI", "FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI"]
    C = pt.resolve(*names)
    champ = [C["FLAG_SYS_GAME_CLEAR"], C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_STAMP_WALLACE"]]
    friends = [C["FLAG_HOENN_HARD_BEAT_BRIDGETTE"], C["FLAG_HOENN_HARD_BEAT_AIDAN"], C["FLAG_HOENN_HARD_BEAT_BROCK"]]
    red = [C["TRAINER_FLAGS_START"] + C["TRAINER_RED_POSTOBC_HNS"]]
    # The journal: each entry's found conditions (flags, var minimums; "caught" is the dex below).
    j = json.load(open(os.path.join(ROOT, "data/hoenn/journal.json")))
    jflags, jvars = set(), {}
    for ent in j["entries"]:
        for cnd in ent.get("found") or []:
            if "flag" in cnd:
                jflags.add(cnd["flag"])
            if "var" in cnd:
                jvars[cnd["var"]] = max(jvars.get(cnd["var"], 0), int(cnd.get("min", cnd.get("value", 1))))
    R = pt.resolve(*sorted(jflags | set(jvars)))
    journal_flags = [R[f] for f in jflags]
    journal_vars = {R[v]: n for v, n in jvars.items()}
    # The dex: the scope bitmap the game itself reads.
    scope = []
    hdr = open(os.path.join(ROOT, "src/data/hoenn_pangea_dex_scope.h")).read()
    body = hdr[hdr.index("{") + 1: hdr.index("}")]
    for i, b in enumerate(int(t, 16) for t in body.replace(",", " ").split()):
        scope += [i * 8 + k for k in range(8) if b >> k & 1]
    print(f"  {len(scope)} species in scope, {len(journal_flags)} journal flags, {len(journal_vars)} journal vars", flush=True)
    sb1, _ = e.ptrs(state)
    seen, caught = 0x3100, 0x3188  # offsetof(struct SaveBlock1, dexSeen / dexCaught), from resolve_consts

    def dex(state_in, state_out):
        by = {}
        for n in scope:  # GetSetPokedexFlag keeps dex number n in bit n - 1
            by[(n - 1) // 8] = by.get((n - 1) // 8, 0) | (1 << ((n - 1) % 8))
        cmds = [f"loadstate {state_in}"]
        for i, b in by.items():
            for off in (seen, caught):
                cmds.append(f"w8 {sb1 + off + i:x} {b}")
        e.run(cmds + ["wait 2", f"savestate {state_out}"])
        return state_out

    base = e.poke(state, "_pp_u0.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HOENN_BM_PHONE"]],
                  flags_off=[C["FLAG_HOENN_PANGEA_DEBUG_UNLOCK"]])
    groups = {"champion": dict(flags=champ), "journal": dict(flags=journal_flags, vars_=journal_vars),
              "red": dict(flags=red), "friends": dict(flags=friends), "dex": None}
    ilex = pt.map_id("MAP_ILEX_FOREST_HNS")

    def with_all_but(skip, out):
        s = base
        for k, g in groups.items():
            if k == skip:
                continue
            if g is None:
                s = dex(s, out)
            else:
                s = e.poke(s, out, flags_on=g["flags"], vars_=g.get("vars_"))
        return s

    # Four of five, each condition left out in turn: the shrine is only a shrine.
    for skip in groups:
        s = with_all_but(skip, f"_pp_skip.ss")
        s = e.go(s, *ilex, 32, 37, "_pp_shrine.ss")
        texts = e.talk(s, "_pp_shrine2.ss", face="UP", presses=4)
        n, x, y, _ = e.where("_pp_shrine2.ss")
        check(n.startswith("IlexForest"), f"without {skip}: still in ILEX after the shrine ({texts[:1]})")
    # KURT, one short (the final RED left out; not the dex, which some journal
    # entries need too): he felt the shrine stir.
    s = with_all_but("red", "_pp_kurt.ss")
    t = pt.talk_to(e, s, "AzaleaTown_KurtsHouse_hns", "PangeaKurt", "_pp_kurt2.ss", presses=3)
    check(any("shrine" in x.lower() for x in t), f"KURT, one short: {t[:1]}")
    # All five: ELM calls once you walk about, then CELEBI takes you.
    s = with_all_but(None, "_pp_all.ss")
    s = e.go(s, *pt.map_id("MAP_ROUTE34_HNS"), 23, 22, "_pp_all2.ss")
    # An endgame player has heard every earlier event call: mark them done, so the
    # ones that matter here (ELM's, later MAY's) aren't queued behind 70 others.
    import glob, re
    calls_done = sorted({m for f in glob.glob(os.path.join(ROOT, "include/constants/hoenn_*.h"))
                         for m in re.findall(r"#define (FLAG_HOENN_CALL_[A-Z0-9_]+)\s", open(f).read())
                         if "PANGEA" not in m})
    cv = pt.resolve(*calls_done)
    s = e.poke(s, "_pp_calls.ss", flags_on=[v for v in cv.values() if isinstance(v, int) and v > 0])
    calls = phone_walk("_pp_calls.ss", "_pp_called.ss", "ELM", f"{OUT}/1_elm_call")
    check(any("ELM" in c and "shrine" in c.lower() for c in calls), f"ELM's call rings: {[c for c in calls if 'ELM' in c][:1]}")
    # 2.2-40: with all five but no CELEBI in the party, the shrine only waits for one.
    s = e.go("_pp_called.ss", *ilex, 32, 37, "_pp_shrine.ss")
    t = e.talk(s, "_pp_shrine2.ss", face="UP", presses=4)
    n, x, y, _ = e.where("_pp_shrine2.ss")
    check(n.startswith("IlexForest") and any("waiting for" in x and "CELEBI" in x for x in t),
          f"no CELEBI in the party: the shrine waits for one ({t[:1]})")
    # Your own CELEBI (the party's last slot rewritten to CELEBI) takes you.
    party_species("_pp_called.ss", "_pp_called.ss", 5, C["SPECIES_CELEBI"])
    s = e.go("_pp_called.ss", *ilex, 32, 37, "_pp_shrine.ss")
    e.run([f"loadstate {s}", "wait 30", f"shot {OUT}/1_shrine_before.png"])
    e.talk(s, "_pp_celebi.ss", face="UP", presses=8, wait=150, shots=f"{OUT}/1_celebi")
    e.run(["loadstate _pp_celebi.ss", "wait 400", "press A 4", "wait 120", "press A 4", "wait 120",
           f"shot {OUT}/1_landed.png", "savestate _pp_edge.ss"])
    n, x, y, _ = e.where("_pp_edge.ss")
    check(n.startswith("Pangea_Edge") and (x, y) == (41, 62), f"CELEBI lands you on THE EDGE (41,62): {n} ({x},{y})")
    # Your CELEBI follows you (one step brings the follower out); THE EDGE's own is hidden.
    e.run(["loadstate _pp_edge.ss", "wait 200", "press A 4", "wait 120", "press A 4", "wait 120",
           "press DOWN 16", "wait 40", "press UP 16", "wait 40", "savestate _pp_edge2.ss"])
    check(e.getflag("_pp_edge2.ss", C["FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI"]), "THE EDGE's CELEBI is hidden while yours follows")
    check(0x4000 + C["SPECIES_CELEBI"] in object_gfx("_pp_edge2.ss"), "your CELEBI follows you on THE EDGE")
    return "_pp_edge.ss"


def party_species(state_in, state_out, slot, species):
    """Rewrites a party Pokémon's species (substruct 0) and its checksum."""
    base, raw, sec, subs, pers, otid = mon.read_mon(e, state_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {state_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    e.run(cmds + [f"savestate {state_out}"])
    return state_out


def object_gfx(state):
    """graphicsId of every active object (struct ObjectEvent: 0x24 bytes, graphicsId at +4)."""
    raw = struct.pack("<144I", *e.read_words(state, e.s("gObjectEvents"), 144))
    return [struct.unpack_from("<H", raw, i * 0x24 + 4)[0] for i in range(16) if raw[i * 0x24] & 1]


# ---------------------------------------------------------------- 2. the journey
LEGS = ["Pangea_Riverlands_hoenn", "Pangea_Shore_hoenn", "DIVE", "Pangea_Ruins_hoenn", "GATE_SHUT",
        "Pangea_Caverns_hoenn", "Pangea_Forest_hoenn", "Pangea_Caverns_hoenn", "Pangea_Highlands_hoenn",
        "Pangea_Ember_hoenn", "Pangea_Highlands_hoenn", "Pangea_Frost_hoenn", "Pangea_Highlands_hoenn",
        "Pangea_Dunes_hoenn", "Pangea_Highlands_hoenn", "Pangea_Caverns_hoenn", "Pangea_Ruins_hoenn",
        "Pangea_Heart_hoenn"]
GATE = {(61, 28), (61, 29)}


def leg(state, dest, i):
    name, x, y, _ = e.where(state)
    goals = edge_goals(name, map_const(dest))
    if name.startswith("Pangea_Ruins") and dest == "Pangea_Heart_hoenn":
        goals = GATE  # through the gate first; its tiles are the doorway east
    state, (n2, x2, y2) = walk_to(state, goals, f"{name}->{dest}")
    if name.startswith("Pangea_Ruins") and dest == "Pangea_Heart_hoenn":
        news = e.talk(state, "_pp_g.ss", presses=30, wait=120, shots=f"{OUT}/{i:02d}_gate_open")
        check(any("PANGEA" in t for t in news), f"the gate opens and the PANGEA wallpaper is announced: {news}")
        state, (n2, x2, y2) = walk_to("_pp_g.ss", edge_goals(name, map_const(dest)), "gate->heart")
    e.run([f"loadstate {state}", "wait 150", f"shot {OUT}/{i:02d}_{dest.split('_')[1].lower()}.png",
           f"savestate _pp_leg{i}.ss"])
    n2, x2, y2, _ = e.where(f"_pp_leg{i}.ss")  # after the warp's fade
    ok = check(n2.startswith(dest.replace("_hoenn", "")), f"walked {name} -> {dest}: now {n2} ({x2},{y2}), "
               f"{slots_out(f'_pp_leg{i}.ss')} objects out")
    return f"_pp_leg{i}.ss", ok


def dive(state, i):
    """SHORE -> THE DEEP -> back up. The dive patches are deep water on THE SHORE."""
    name, x, y, _ = e.where(state)
    w, h, c, _, _ = cells(name)
    goals = {t for t, v in c.items() if v[2] in DIVEABLE}
    state, (n, x, y) = walk_to(state, goals, "to the dive patch")
    e.run([f"loadstate {state}", "press A 4", "wait 80", "press A 4", "wait 80", "press A 4", "wait 300",
           f"shot {OUT}/{i:02d}_deep.png", "savestate _pp_deep.ss"])
    n2, x2, y2, _ = e.where("_pp_deep.ss")
    check(n2.startswith("Pangea_Deep"), f"DIVE from THE SHORE ({x},{y}): now {n2} ({x2},{y2})")
    e.run(["loadstate _pp_deep.ss", "wait 60", "press B 4", "wait 80", "press A 4", "wait 80", "press A 4",
           "wait 300", f"shot {OUT}/{i:02d}_surfaced.png", "savestate _pp_up.ss"])
    n3, x3, y3, _ = e.where("_pp_up.ss")
    check(n3.startswith("Pangea_Shore"), f"surfaced: {n3} ({x3},{y3})")
    return "_pp_up.ss"


def gate_shut(state, i):
    vis = visited_flags(state)
    state, (n, x, y) = walk_to(state, GATE, "to the gate")
    texts = e.talk(state, "_pp_gs.ss", presses=6, wait=90, shots=f"{OUT}/{i:02d}_gate_shut")
    n2, x2, y2, _ = e.where("_pp_gs.ss")
    check(n2.startswith("Pangea_Ruins") and (x2, y2) not in GATE,
          f"the gate is shut with {sum(vis)} biomes visited and steps you back to ({x2},{y2})")
    return "_pp_gs.ss"


# ---------------------------------------------------------------- 3. the end
def finale(state):
    print("3. THE END", flush=True)
    state, (n, x, y) = walk_to(state, {(28, 24)}, "to CLAUDE")
    check((n, x, y)[1:] == (28, 24), f"stood below CLAUDE: {n} ({x},{y})")
    # The scene: only A and waits, no text read and no screenshot (plan section 2).
    cmds = [f"loadstate {state}", "press UP 2", "wait 20"]
    for _ in range(60):
        cmds += ["press A 4", "wait 100"]
    e.run(cmds + ["savestate _pp_scene.ss"])
    # The credits run, then a soft reset to the title screen.
    title = None
    for k in range(40):
        e.run([f"loadstate {'_pp_scene.ss' if k == 0 else '_pp_cred.ss'}", "wait 3000",
               f"shot {OUT}/3_credits_{k:02d}.png", "savestate _pp_cred.ss"])
        cb = e.callback2("_pp_cred.ss")
        if "Title" in cb or "Intro" in cb or "Copyright" in cb:
            title = k
            break
    check(title is not None, f"the credits end at the title screen (after ~{(title or 0) * 50} s)")
    # Continue.
    # One START + A at a time until the overworld is up: more presses would
    # read through the wake-up scene before the test can.
    st = "_pp_cred.ss"
    for _ in range(12):
        e.run([f"loadstate {st}", "press START 4", "wait 60", "press A 4", "wait 60", "savestate _pp_cont.ss"])
        st = "_pp_cont.ss"
        if "Overworld" in e.callback2(st):
            break
    e.run([f"loadstate {st}", f"shot {OUT}/3_woke.png", "savestate _pp_woke.ss"])
    n, x, y, _ = e.where("_pp_woke.ss")
    check(n.startswith("IlexForest") and (x, y) == (32, 37), f"Continue wakes you at the ILEX shrine (32,37): {n} ({x},{y})")
    t = e.talk("_pp_woke.ss", "_pp_woke2.ss", presses=20, wait=100)
    print(f"  wake-up line: {t[:1]}", flush=True)
    # 2.2-39: ETHAN or LYRA run in and find you (MAY's call is retired).
    check(any("There you are" in x for x in t), f"ETHAN or LYRA find you at the shrine: {t[1:3]}")
    n, x, y, _ = e.where("_pp_woke2.ss")
    check(n.startswith("IlexForest"), f"the scene ends with you still in ILEX: {n} ({x},{y})")


def main():
    clk = e.start_clock("pt/base.ss", "_pp_clk.ss")
    s = e.set_hour(clk, "_pp_h.ss", HOUR)
    s = unlock(s)
    print("2. THE JOURNEY (walked)", flush=True)
    for i, dest in enumerate(LEGS, 1):
        if dest == "DIVE":
            s = dive(s, i)
        elif dest == "GATE_SHUT":
            s = gate_shut(s, i)
        else:
            s, ok = leg(s, dest, i)
            if not ok:
                print("  stopping the journey here", flush=True)
                break
    vis = visited_flags(s)
    check(all(vis), f"every biome visited: {sum(vis)} of 12")
    if not fails:
        finale(s)
    print("ALL OK" if not fails else "FAILED:\n  " + "\n  ".join(fails))
    return 0 if not fails else 1


if __name__ == "__main__":
    sys.exit(main())
