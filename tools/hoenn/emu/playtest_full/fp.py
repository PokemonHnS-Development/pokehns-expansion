"""Full playtest helpers (Nov 29). Import from ~/emu: sys.path has tools/hoenn/emu.

run(state_in, cmds, state_out=None, tag=None): run harness commands from a state; if tag,
'shot' commands without a name get numbered names full/<tag>_NN.png.
A(n, gap, tag): n A presses with a screenshot after each.
"""
import os, re, subprocess, sys
EMU_TOOLS = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, EMU_TOOLS)
from pt import Emu, decode  # noqa
ROM = "pt.gba"
E = Emu(ROM, "pt.elf")
SH = []

CNT = {}
def run(state_in, cmds, state_out=None, tag=None):
    out = []
    k = CNT.get(tag, 0)
    if state_in: out.append(f"loadstate {state_in}")
    for c in cmds:
        if c == "shot":
            k += 1; CNT[tag] = k; f = f"full/{tag}_{k:03d}.png"; SH.append(f); out.append(f"shot {f}")
        else: out.append(c)
    if state_out: out.append(f"savestate {state_out}")
    r = subprocess.run(["./harness", ROM], input="\n".join(out) + "\n", capture_output=True, text=True, timeout=1200)
    return r.stdout

def presses(keys, gap=40, shot=True):
    c = []
    for k in keys:
        if k.startswith("w"): c.append(f"wait {k[1:]}"); continue
        hold = 16 if k in ("UP", "DOWN", "LEFT", "RIGHT") else 4
        c += [f"press {k} {hold}", f"wait {gap}"] + (["shot"] if shot else [])
    return c

def montage(out, files, cols=5):
    subprocess.run(["python3", os.path.join(os.path.dirname(os.path.abspath(__file__)), "montage.py"), out, str(cols)] + files)

M = {"U": "UP", "D": "DOWN", "L": "LEFT", "R": "RIGHT"}
def walk(path, every=1):
    """'UURR' -> commands, a numbered shot every `every` steps."""
    c, prev = [], None
    for i, ch in enumerate(path):
        c += [f"press {M[ch]} 16", "wait 4"]
        if every and (i + 1) % every == 0: c.append("shot")
    return c

def amash(n, gap=60, every=1, key="A"):
    c = []
    for i in range(n):
        c += [f"press {key} 4", f"wait {gap}"]
        if every and (i + 1) % every == 0: c.append("shot")
    return c

def step(tag, state_in, cmds, state_out, cols=6, show=True):
    SH.clear()
    run(state_in, cmds, state_out, tag)
    if show: montage(f"/tmp/{tag}.png", list(SH), cols)
    return E.where(state_out)

def _num(n):
    o = []
    for i, k in enumerate([n % 10, (n // 10) % 10, (n // 100) % 10]):
        if i: o.append("press RIGHT")
        o += ["press UP"] * k
    return o

def warp_cmds(g, n, x, y, shot_name=None, settle=200):
    """Open the debug menu from the overworld and warp to (g, n) at (x, y); then a shot."""
    dest = E.s("sWarpDestination")
    c = ["press B 4", "wait 20", "press B 4", "wait 20", "press R+START 6", "wait 60",
         "press A", "wait 20", "press DOWN", "wait 10", "press A", "wait 30"] + _num(g) + \
        ["press A", "wait 20"] + _num(n) + ["press A", "wait 20"] + _num(0) + ["press A", "wait 2",
         f"w8 {dest + 2:x} 255", f"w16 {dest + 4:x} {x}", f"w16 {dest + 6:x} {y}", f"wait {settle}"]
    if shot_name: c.append(f"shot {shot_name}")
    return c

def tour_points(map_name, step_x=15, step_y=10):
    """Viewpoints covering a map with little overlap: screen-sized steps (15x10 tiles)."""
    import json as _j
    from pt import ROOT
    md = _j.load(open(os.path.join(ROOT, f"data/maps/{map_name}/map.json")))
    lay = next(l for l in _j.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l.get("id") == md["layout"])
    w, h = lay["width"], lay["height"]
    def axis(n, half, step):
        if n <= 2 * half + 1: return [n // 2]
        v = list(range(half, n - half, step))
        if v[-1] < n - half - 1: v.append(n - half - 1)
        return v
    return [(x, y) for y in axis(h, 5, step_y) for x in axis(w, 7, step_x)]

def goto(state_in, state_out, tx, ty, every=0, tag="g", extra=None, tries=3):
    """Walk (BFS over mapinfo's grid) from where the player is to (tx, ty) on this map.
    Re-plans up to `tries` times if a step is lost (NPCs in the way, popups)."""
    from pt import bfs_path, _grids
    s = state_in
    for t in range(tries):
        name, x, y, _ = E.where(s)
        if (x, y) == (tx, ty): break
        p = bfs_path(name, (x, y), (tx, ty))
        if p is None: raise RuntimeError(f"no path {name} {(x, y)} -> {(tx, ty)}")
        run(s, walk(p, every), state_out, tag)
        s = state_out
    if extra: run(s, extra, state_out, tag)
    elif s != state_out: run(s, [], state_out)
    return E.where(state_out)

def in_battle(state):
    return E.where(state)[3]

def party(state):
    """[(level, hp, maxhp)] for the player's party."""
    p = E.s("gPlayerParty")
    out = E.run([f"loadstate {state}"] + sum([[f"r8 {p + 100 * i + 84:x}", f"r16 {p + 100 * i + 86:x}", f"r16 {p + 100 * i + 88:x}"] for i in range(6)], []))
    v = [int(l.split(": ")[1], 16) for l in out]
    return [(v[i], v[i + 1], v[i + 2]) for i in range(0, 18, 3) if v[i]]

def battlers(state):
    """[(species, level, hp, maxhp)] for battlers 0-3."""
    bm = E.s("gBattleMons")
    out = E.run([f"loadstate {state}"] + sum([[f"r16 {bm + 136 * b:x}", f"r8 {bm + 136 * b + 44:x}", f"r16 {bm + 136 * b + 42:x}", f"r16 {bm + 136 * b + 46:x}"] for b in range(4)], []))
    v = [int(l.split(": ")[1], 16) for l in out]
    return [tuple(v[i:i + 4]) for i in range(0, 16, 4)]

def battle_real(state_in, state_out, tag="bt", max_chunks=30, move_keys=(), flee=False):
    """Fight for real (no stat pokes): each turn FIGHT, then the move picked by move_keys
    (e.g. ["RIGHT"] = move 2; default the cursor's move), then text advanced with A.
    flee=True picks RUN instead. Returns (won_or_ended, log of battler snapshots, texts)."""
    s, log, texts = state_in, [], []
    for k in range(max_chunks):
        if not in_battle(s): return True, log, texts
        log.append(battlers(s))
        if flee:
            c = ["press DOWN 2", "wait 4", "press RIGHT 2", "wait 4", "press A 4", "wait 90"] + ["press A 4", "wait 40"] * 4
        else:
            c = ["press UP 2", "wait 3", "press LEFT 2", "wait 3", "press A 4", "wait 25", "press UP 2", "wait 3", "press LEFT 2", "wait 3"]
            c += sum([[f"press {m} 2", "wait 3"] for m in move_keys], []) + ["press A 4", "wait 60"]
            c += sum([["press A 4", "wait 45"] + E.text_cmds(48) for _ in range(6)], [])
        c += ["shot"]
        out = run(s, c, state_out, f"{tag}{k:02d}")
        vals = [int(l.split(": ")[1], 16) for l in out.splitlines() if re.match(r"^[0-9a-f]{8}: ", l)]
        for j in range(len(vals) // 96):
            t, bt = E.parse_text(vals[j * 96:(j + 1) * 96], 48)
            for x in (bt,):
                if x and (not texts or texts[-1] != x): texts.append(x)
        s = state_out
        E.unstick_party(s)
    return not in_battle(s), log, texts

BATTLES = []  # (map, where, result, log, texts) for the log

def handle_interrupt(s, tag):
    """A trainer saw us, a wild battle, or a scene: mash A until a battle starts or the
    text ends, fight any battle for real, then clear the after-battle text."""
    for _ in range(3):
        if in_battle(s):
            won, log, texts = battle_real(s, s, tag=tag)
            BATTLES.append((E.where(s)[0], won, log, texts))
            run(s, ["press B 4", "wait 40"] * 3 + ["press A 4", "wait 60"] * 6 + ["press B 4", "wait 40"] * 4, s)
            return True
        run(s, ["press B 4", "wait 60"] * 6, s)  # B advances text without talking to anyone again
    return in_battle(s)

def travel(state_in, state_out, tx, ty, tag="tv", chunk=4, shots_every=0):
    """BFS-walk to (tx, ty) on the current map in chunks, handling battles/scenes on the way."""
    from pt import bfs_path
    run(state_in, [], state_out)
    s = state_out
    for attempt in range(40):
        name, x, y, b = E.where(s)
        if b: handle_interrupt(s, f"{tag}b{attempt}"); continue
        if (x, y) == (tx, ty): return E.where(s)
        p = path_to(name, (x, y), (tx, ty)) or path_to(name, (x, y), (tx, ty), avoid_objects=False)
        if p is None: raise RuntimeError(f"no path {name} {(x, y)} -> {(tx, ty)}")
        part = p[:chunk + 2]
        run(s, walk(part, shots_every), s, tag)
        n2, x2, y2, b2 = E.where(s)
        exp = (x, y)
        for ch in part:
            exp = (exp[0] + {"U": 0, "D": 0, "L": -1, "R": 1}[ch], exp[1] + {"U": -1, "D": 1, "L": 0, "R": 0}[ch])
            if tile_grid(name)[2].get(exp, (0, ""))[1] in LEDGE:
                exp = (exp[0] + {"U": 0, "D": 0, "L": -1, "R": 1}[ch], exp[1] + {"U": -1, "D": 1, "L": 0, "R": 0}[ch])
        if n2 != name: return E.where(s)
        if b2 or ((x2, y2) != exp and script_busy(s)): handle_interrupt(s, f"{tag}i{attempt}")
    return E.where(s)

def step_off(state, out, direction, n=2):
    run(state, [f"press {direction} 16", "wait 4"] * n + ["wait 60"], out)
    return E.where(out)

def cross(state_in, state_out, direction, tag="cx", prefer=None):
    """Walk to this map's edge on `direction` (W/E/N/S), at the reachable tile nearest
    `prefer` (or the player), and step into the next map."""
    from pt import grid, bfs_path
    name, x, y, _ = E.where(state_in)
    g = grid(name); h, w = len(g), len(g[0])
    if direction == "W": cands = [(0, yy) for yy in range(h)]
    elif direction == "E": cands = [(w - 1, yy) for yy in range(h)]
    elif direction == "N": cands = [(xx, 0) for xx in range(w)]
    else: cands = [(xx, h - 1) for xx in range(w)]
    cands = [c for c in cands if not tile_grid(name)[2][c][0]]
    px, py = prefer or (x, y)
    cands.sort(key=lambda c: abs(c[0] - px) + abs(c[1] - py))
    for c in cands:
        if path_to(name, (x, y), c) is not None:
            r = travel(state_in, state_out, *c, tag=tag)
            if r[0] != name: return r
            key = {"W": "LEFT", "E": "RIGHT", "N": "UP", "S": "DOWN"}[direction]
            return step_off(state_out, state_out, key, 2)
    raise RuntimeError(f"no {direction} exit from {name} at {(x, y)}")

def enter(state_in, state_out, wx, wy, key="UP"):
    """Walk to the tile in front of a door at (wx, wy) and step in."""
    off = {"UP": (0, 1), "DOWN": (0, -1), "LEFT": (1, 0), "RIGHT": (-1, 0)}[key]
    travel(state_in, state_out, wx + off[0], wy + off[1])
    run(state_out, [f"press {key} 20", "wait 150"], state_out)
    return E.where(state_out)

def center_heal(state_in, state_out, tag="pc"):
    """In a Pokémon Center: walk to the counter in front of the nurse and heal."""
    from pt import objects
    name = E.where(state_in)[0]
    nurse = next(o for o in objects(name) if "NURSE" in o[1])
    travel(state_in, state_out, nurse[2], nurse[3] + 2)
    run(state_out, ["press UP 4", "wait 20"] + ["press A 4", "wait 80"] * 10 + ["press B 4", "wait 40"] * 3 + ["shot"], state_out, tag)
    return party(state_out)

def leave(state_in, state_out):
    """Walk to this indoor map's first warp and out."""
    import json as _j
    from pt import ROOT
    name = E.where(state_in)[0]
    w = _j.load(open(os.path.join(ROOT, f"data/maps/{name}/map.json")))["warp_events"][0]
    travel(state_in, state_out, w["x"], w["y"] - 1)
    run(state_out, ["press DOWN 20", "wait 30", "press DOWN 20", "wait 150"], state_out)
    return E.where(state_out)

# ---- ledge-aware path finding (mapinfo's grid treats ledges as floor) ----
_TG = {}
def tile_grid(name):
    """{(x, y): (collision, behavior name)} plus object tiles, via placement_audit's reader."""
    if name in _TG: return _TG[name]
    import json as _j, struct as _s
    import placement_audit as PA
    from pt import ROOT
    md = _j.load(open(os.path.join(ROOT, f"data/maps/{name}/map.json")))
    lay = PA.layouts()[md["layout"]]
    w, h = lay["width"], lay["height"]
    ver = lay.get("layout_version", "emerald")
    nprim = {"emerald": 512, "hns": 640, "frlg": 640}.get(ver, 512)
    mask = 0x1FF if ver == "frlg" else 0xFF
    blk = _s.unpack(f"<{w*h}H", PA.rd(lay["blockdata_filepath"]))
    pa = PA.attrs(lay["primary_tileset"].replace("gTileset_", "")); sa = PA.attrs(lay["secondary_tileset"].replace("gTileset_", ""))
    cells = {}
    for y in range(h):
        for x in range(w):
            b = blk[y * w + x]; mid = b & 0x3FF
            a, i = (pa, mid) if mid < nprim else (sa, mid - nprim)
            bh = PA.NAMES.get(a[1][i] & mask, "?") if i < len(a[1]) else "?"
            cells[x, y] = ((b >> 10) & 3, bh, b >> 12)
    # objects with a hide flag are often gone (story NPCs); count only always-there ones
    objs = {(o["x"], o["y"]) for o in md.get("object_events") or []
            if "INVISIBLE" not in str(o.get("graphics_id")) and (str(o.get("flag", "0")) in ("0", "")
            or any(k in str(o.get("graphics_id")) for k in ("CUTTABLE", "BREAKABLE", "BOULDER")))
            and "WANDER" not in str(o.get("movement_type"))}
    _TG[name] = (w, h, cells, objs)
    return _TG[name]

LEDGE = {"MB_JUMP_SOUTH": "D", "MB_JUMP_NORTH": "U", "MB_JUMP_EAST": "R", "MB_JUMP_WEST": "L"}
def path_to(name, start, goal, avoid_objects=True):
    """BFS over (tile, elevation): ledges are one-way 2-tile jumps, and like the engine a
    step between two different elevations is blocked unless one of them is 0 (stairs,
    slopes) or the target is 15 (bridges keep your elevation)."""
    from collections import deque
    w, h, cells, objs = tile_grid(name)
    D = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}
    def free(p):
        c = cells.get(p)
        return c and not c[0] and not c[1] in WATER_B and (p == goal or not (avoid_objects and p in objs))
    def nxt_e(e, t): return e if t == 15 else t
    def ok_e(e, t): return e == 0 or t in (0, 15) or e == t
    s0 = (start, cells[start][2] if start in cells else 0)
    prev = {s0: None}; q = deque([s0]); end = None
    while q:
        c = q.popleft()
        if c[0] == goal: end = c; break
        (cx, cy), e = c
        for k, (dx, dy) in D.items():
            n = (cx + dx, cy + dy)
            if n not in cells: continue
            bh = cells[n][1]
            if bh in LEDGE:
                if LEDGE[bh] != k: continue
                n2 = (n[0] + dx, n[1] + dy)
                if not free(n2): continue
                st = (n2, nxt_e(e, cells[n2][2]))
            else:
                if not free(n) or not ok_e(e, cells[n][2]): continue
                st = (n, nxt_e(e, cells[n][2]))
            if st in prev: continue
            prev[st] = (c, k); q.append(st)
    if end is None: return None
    p, c = [], end
    while prev[c]: c, k = prev[c]; p.append(k)
    return "".join(reversed(p))
WATER_B = {"MB_OCEAN_WATER", "MB_POND_WATER", "MB_SEMI_DEEP_WATER", "MB_DEEP_WATER", "MB_INTERIOR_DEEP_WATER",
           "MB_SOOTOPOLIS_DEEP_WATER", "MB_FAST_WATER", "MB_WATERFALL", "MB_EASTWARD_CURRENT", "MB_WESTWARD_CURRENT",
           "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT", "MB_NO_SURFACING"}


def script_busy(state):
    """True while a script runs or field controls are locked (a trainer saw us, a scene)."""
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    st, locked = (w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF
    return not (st == 2 and locked == 0)

def goto_warp(state_in, state_out, dest_map, tag="gw"):
    """Walk onto the warp of this map that leads to dest_map (MAP_* name or folder-ish),
    stepping onto it from a free neighbouring tile."""
    import json as _j
    from pt import ROOT
    name, x, y, _ = E.where(state_in)
    md = _j.load(open(os.path.join(ROOT, f"data/maps/{name}/map.json")))
    ws = [wp for wp in md["warp_events"] if dest_map in wp["dest_map"]]
    w_, h_, cells, objs = tile_grid(name)
    for wp in ws:
        for dx, dy, key in ((0, 1, "UP"), (0, -1, "DOWN"), (1, 0, "LEFT"), (-1, 0, "RIGHT")):
            nx, ny = wp["x"] + dx, wp["y"] + dy
            if (nx, ny) in cells and not cells[nx, ny][0] and path_to(name, (x, y), (nx, ny)) is not None:
                travel(state_in, state_out, nx, ny, tag=tag)
                run(state_out, [f"press {key} 20", "wait 30", f"press {key} 20", "wait 150"], state_out)
                r = E.where(state_out)
                if r[0] != name: return r
    raise RuntimeError(f"no way onto a warp to {dest_map} from {name}")

def tour(state, maps, outdir, settle=150, per_run=12):
    """Warp to every viewpoint of each map (tour_points) and screenshot it into outdir.
    Several warps share one harness run. Returns {map: [png, ...]}."""
    from pt import map_of
    os.makedirs(outdir, exist_ok=True)
    jobs = []
    for m in maps:
        try: g, n = map_of(m)
        except Exception: continue
        for i, (x, y) in enumerate(tour_points(m)):
            jobs.append((m, g, n, x, y, os.path.join(outdir, f"{m}__{i:02d}_{x}_{y}.png")))
    res = {}
    for k in range(0, len(jobs), per_run):
        c = []
        for m, g, n, x, y, f in jobs[k:k + per_run]:
            c += warp_cmds(g, n, x, y, f, settle)
            res.setdefault(m, []).append(f)
        run(state, c)
    return res
