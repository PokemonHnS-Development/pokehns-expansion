#!/usr/bin/env python3
"""Hoenn & Seek 2.1-36 (pre-pass): can the player reach what a branch added?

    tools/hoenn/check_reach.py [--since REF] [--map NAME ...]

For every object, sign (bg event) and trigger (coord event) that is new or moved since REF
(default origin/hoenn-2.1) in a map.json, checks that the player can reach it from the
map's real ways in: its warps and the edges it has map connections on. An object or sign
counts as reachable when a tile next to it is (or the tile two away across a counter); a
trigger when its own tile is. Scenery is skipped (people's pets, trainer and house
followers, overworld Pokémon) and so are templates parked off the map for scripts.

The walk follows the engine's rules more closely than the generators' own checks
(gen_hoenn_followers.reachable looks at collision only):
  - collision bit set = wall;
  - elevation: a step between two tiles is blocked when both elevations are set
    (not 0 or 15) and differ, except onto or off surfable water (Surf);
  - ledges (MB_JUMP_*) are crossed one way, landing two tiles on;
  - objects are stops: you can stand next to them but not walk through them.
It doesn't know about script changes (bridges, barriers, cut trees, boulders), dive spots
or script warps into a map, so a hit can be a false alarm. Check every hit in the
emulator, walking in from a real entrance.

Why it exists: 2.1-18 put CHUCK's weekend spot on Mt. Mortar's lower floor, and 2.1-21
put BROCK's Mt. Moon chain step inside the fenced fossil dig. Both passed the collision-
only checks; neither could be reached in the game.

Exit status 1 if anything is unreachable.
"""
import argparse, json, os, subprocess, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_hoenn_followers as F  # noqa: E402  (tilesets, layouts, metatile behaviors)

MB = F.MB
SURF = {MB[n] for n in (
    "MB_POND_WATER", "MB_INTERIOR_DEEP_WATER", "MB_DEEP_WATER", "MB_WATERFALL", "MB_SOOTOPOLIS_DEEP_WATER",
    "MB_OCEAN_WATER", "MB_NO_SURFACING", "MB_SEAWEED", "MB_SEAWEED_NO_SURFACING", "MB_EASTWARD_CURRENT",
    "MB_WESTWARD_CURRENT", "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT", "MB_WATER_DOOR",
    "MB_WATER_SOUTH_ARROW_WARP", "MB_FAST_WATER", "MB_CYCLING_ROAD_WATER", "MB_WATER_NORTH_ARROW_WARP") if n in MB}
JUMP = {MB["MB_JUMP_EAST"]: (1, 0), MB["MB_JUMP_WEST"]: (-1, 0), MB["MB_JUMP_NORTH"]: (0, -1), MB["MB_JUMP_SOUTH"]: (0, 1)}
COUNTER = MB.get("MB_COUNTER")
SCENERY = ("HoennSeek_EventScript_PeoplesPet", "HoennSeek_EventScript_TrainerFollower",
           "HoennSeek_EventScript_OWMon", "HoennSeek_EventScript_HousePet")
STEPS = ((1, 0), (-1, 0), (0, 1), (0, -1))
KINDS = ("object_events", "bg_events", "coord_events")


def key(kind, e):
    return (kind, int(e["x"]), int(e["y"]), str(e.get("script", "")), str(e.get("graphics_id", "")))


def can_step(a, b):
    if a[2] in SURF or b[2] in SURF:
        return True
    return a[1] in (0, 15) or b[1] in (0, 15) or a[1] == b[1]


def reachable(cells, m):
    stops = {(int(o["x"]), int(o["y"])) for o in m.get("object_events", [])
             if not str(o.get("script", "")).startswith(SCENERY)}
    todo = [(w["x"], w["y"]) for w in m.get("warp_events", [])]
    w = max(x for x, _ in cells) + 1
    h = max(y for _, y in cells) + 1
    for c in m.get("connections") or []:
        d = c["direction"]
        todo += [(x, y) for (x, y), v in cells.items() if not v[0] and
                 ((d == "up" and y == 0) or (d == "down" and y == h - 1) or
                  (d == "left" and x == 0) or (d == "right" and x == w - 1))]
    seen = set()
    while todo:
        p = todo.pop()
        if p in seen or p not in cells:
            continue
        seen.add(p)
        if p in stops:
            continue
        for dx, dy in STEPS:
            n = (p[0] + dx, p[1] + dy)
            c = cells.get(n)
            if c is None or n in seen:
                continue
            if c[2] in JUMP and JUMP[c[2]] == (dx, dy):
                land = (n[0] + dx, n[1] + dy)
                if land in cells and not cells[land][0]:
                    todo.append(land)
                continue
            if not c[0] and can_step(cells[p], c):
                todo.append(n)
    return seen


def is_reached(kind, e, cells, seen):
    x, y = int(e["x"]), int(e["y"])
    if kind == "coord_events":
        return (x, y) in seen
    if kind == "bg_events" and (x, y) in seen:
        return True
    if any((x + a, y + b) in seen for a, b in STEPS):
        return True
    return COUNTER is not None and any(
        cells.get((x + a, y + b), (1, 0, 0))[2] == COUNTER and (x + 2 * a, y + 2 * b) in seen for a, b in STEPS)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--since", default="origin/hoenn-2.1")
    ap.add_argument("--map", nargs="*")
    args = ap.parse_args()
    os.chdir(ROOT)
    files = subprocess.run(["git", "diff", "--name-only", args.since, "--", "data/maps/*/map.json"],
                           capture_output=True, text=True, check=True).stdout.split()
    files += subprocess.run(["git", "ls-files", "--others", "--exclude-standard", "data/maps/*/map.json"],
                            capture_output=True, text=True).stdout.split()
    if args.map:
        files = [f for f in files if f.split("/")[2] in args.map]
    bad, checked = [], 0
    for f in sorted(set(files)):
        if not os.path.exists(f):
            continue
        new = json.load(open(f))
        r = subprocess.run(["git", "show", "%s:%s" % (args.since, f)], capture_output=True, text=True)
        old = json.loads(r.stdout) if r.returncode == 0 else {}
        before = {key(k, e) for k in KINDS for e in old.get(k) or []}
        added = [(k, e) for k in KINDS for e in new.get(k) or []
                 if key(k, e) not in before and not str(e.get("script", "")).startswith(SCENERY)
                 and int(e["x"]) >= 0 and int(e["y"]) >= 0]
        if not added or new.get("layout") not in F.LAYOUTS:
            continue
        cells = F.grid(new["layout"])
        seen = reachable(cells, new)
        for k, e in added:
            checked += 1
            if not is_reached(k, e, cells, seen):
                bad.append("%s: %s (%s,%s) %s" % (f.split("/")[2], k[:-7], e["x"], e["y"],
                                                  e.get("script") or e.get("graphics_id")))
    print("check_reach: %d new or moved events since %s, %d not reachable" % (checked, args.since, len(bad)))
    for b in bad:
        print("  " + b)
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
