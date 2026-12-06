#!/usr/bin/env python3
"""Hoenn & Seek 2.2-07/08: Pangea's vignettes, scene streaming and behaviours, from data to the ROM.

    tools/hoenn/gen_hoenn_pangea.py [--check]

Pangea puts every Pokémon in the overworld (hoenn-docs/2.2-plan.md, section 5).
A map holds at most 64 object templates (OBJECT_EVENT_TEMPLATES_COUNT), far
fewer than a biome's Pokémon, so each streamed map is cut into ZONES and only
the Pokémon of your zone and its neighbours are templates at any moment
(src/hoenn_pangea_stream.c explains the runtime half).

Input: data/hoenn/pangea/vignettes/<file>.json, one per biome (each lane owns
its biomes' files). A file names its map, its zones and its vignettes:

  {
    "map": "Pangea_Test_hoenn",
    "pool": 36,                          optional: at most this many slots (tests only)
    "zones": [{"key": "SOUTH", "rect": [x0, y0, x1, y1]}, ...],
    "vignettes": [
      {"key": "ODDISH_PATCH",            stable: lines and reactions refer to it
       "zone": "SOUTH",                  the zone it belongs to
       "time": "always" | "day" | "night",
       "anchor": [x, y],                 members are placed nearest to it first
       "area": [x0, y0, x1, y1],         ...on free tiles inside it
       "members": [{"species": "SPECIES_GLOOM", "count": 1,
                    "behaviour": "patrol", "role": "leader",
                    "range": 2,          optional: wander / graze range
                    "path": [[x, y], ...],  patrol, swim_laps
                    "water": false}],    true: placed on surf water, not land
       "path": [[x, y], ...],            optional: a path shared by its members
       "perches": [[x, y], ...],         fly: two or more
       "line": "..."}                    what talking to one of them says (2.2-09); a
                                         string, or a list of strings (one box each)
    ]
  }

Behaviours (2.2-08; src/hoenn_pangea_behaviour.c explains them). The engine runs
idle (look around), sleep (face down), wander and swim (wander on water). The
rest are driven every frame:
  graze      stays within "range" (2) of its tile: looks about, nibbles, steps;
  follow     single file behind the vignette's "role": "leader" (the first
             follower trails the leader, each next one the follower before it);
  patrol     walks "path" (each point in line with the next, every tile between
             free), pausing at each; starts on one of its points;
  swim_laps  the same on water, without pausing; with no "path" it gets a 2x2 to
             4x3 ring of free water near the anchor. Walkers of one path start on
             different points and all go the same way round; two on a
             two-point path would meet head on, so that's refused;
  fly        sits on one of the vignette's "perches" and flies to another (over
             anything but objects); a perch on a tree or rock is drawn at
             elevation 3;
  chase      runs after the vignette's "role": "target" (or its first member
             that doesn't chase), which scampers off when caught.
2.2-09 adds (src/hoenn_pangea_behaviour_b.c explains them):
  pop        underground a while, then up for a look (Diglett), within "range" (1);
  splash     hops on the water, now and then swims a tile (Magikarp; "water"
             by default), within "range" (1);
  doze       asleep, breathing; wakes now and then (Snorlax); doesn't turn to
             you or cry when you talk to it;
  bounce     hops without stopping, jumping a tile now and then (Spoink),
             within "range" (2);
  faceoff    a pair that keeps two or three tiles apart and bristles: two
             members, each faceoff, each the other's partner;
  play       the same pair skipping round each other (Plusle and Minun);
  ride       sits on the back of the vignette's "role": "carrier" (which
             should swim_laps), on its tile: Lotad on Lapras.
A vignette's area may reach at most AREA_SLACK tiles past its zone, so a walker
never leaves the tiles the neighbour rule keeps loaded.

Zones must cover the whole map, one zone per tile (the zone you're in is
looked up from your tile). Two zones are NEIGHBOURS when an object in one can
come into view (the engine's spawn window, plus two tiles of wandering) while
you stand in the other; the runtime keeps your zone's and its neighbours'
Pokémon loaded, so nothing pops in on screen.

Placement: a member goes on a free tile inside its vignette's area, nearest the
anchor first: no collision, a land metatile (or surf water for "water"), not a
warp, not a fixed object's tile, and two tiles from every other member (so
wanderers don't block each other). Deterministic.
Joins (2.2 review): no member starts on, or ranges over, a join trigger, a
tile a join lands you on, or a tile next to either. A vignette's area is cut
back to leave them out, and a wanderer's range shrinks until its box does too
(see join_keep_clear).

Checks (the run stops on any):
  - every zone + its neighbours fits the map's pool (64 minus its fixed objects),
    day and night together (day-only and night-only members both hold a slot;
    the engine hides the other half with FLAG_DAY/NIGHT_POKEMON, as HnS's own
    day/night Pokémon do);
  - the screen budget (check_screens.count_map: objects, palettes and 2.2-03's
    sprite tiles), counting the map's fixed objects and every member;
  - every member found a tile;
  - every behaviour has what it needs (leader, target, path, perches), and every
    path point is on its ground, in its area and in line with the next.

Writes:
  - src/data/hoenn_pangea_vignettes.h: members (with behaviour, partner and
    path), vignettes (areas), waypoints (paths and perches; one copy of each),
    zones and the map table;
  - each streamed map's map.json: its pool, the objects running
    HoennSeek_EventScript_PangeaSlot, filling the map up to 64 templates (the
    engine reads the count from the ROM header, so the slots must be there). Fixed objects are kept first, in
    order; re-runs replace the pool, so they give the same file.
"""
import glob, json, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)

import check_screens  # noqa: E402
from gen_hoenn_ow_mons import TS, MB, LAND, WATER  # noqa: E402

# THE DEEP's seabed: open floor underwater counts as ground for its Pokémon
# (only underwater maps use these behaviours). Seaweed is passable but not a
# place to stand one: it draws over a sprite like long grass.
SEABED = {MB["MB_NO_SURFACING"]}
SEAWEED = {MB["MB_SEAWEED"], MB["MB_SEAWEED_NO_SURFACING"]}
LAND = LAND | SEABED

SLOT_SCRIPT = "HoennSeek_EventScript_PangeaSlot"
POOL_FLAG = "FLAG_HOENN_PANGEA_POOL_EMPTY"
TEMPLATES = 64
# The engine's spawn window around the player (TrySpawnObjectEvents): x - 9 .. x + 10,
# y - 7 .. y + 9; plus two tiles for a wanderer and one for the step being taken.
NEAR_X, NEAR_Y = 10 + 3, 9 + 3
# behaviour -> (C enum, movement type, default range). ENGINE behaviours use the
# engine's own movement types; the rest are driven by src/hoenn_pangea_behaviour.c
# (2.2-08), which explains them, and spawn with MOVEMENT_TYPE_NONE.
BEHAVIOURS = {
    "idle":      ("HOENN_PANGEA_BEH_ENGINE", "MOVEMENT_TYPE_LOOK_AROUND", 0),
    "sleep":     ("HOENN_PANGEA_BEH_ENGINE", "MOVEMENT_TYPE_FACE_DOWN", 0),
    "wander":    ("HOENN_PANGEA_BEH_ENGINE", "MOVEMENT_TYPE_WANDER_AROUND", 1),
    "swim":      ("HOENN_PANGEA_BEH_ENGINE", "MOVEMENT_TYPE_WANDER_AROUND", 1),
    "graze":     ("HOENN_PANGEA_BEH_GRAZE", "MOVEMENT_TYPE_NONE", 2),
    "follow":    ("HOENN_PANGEA_BEH_FOLLOW", "MOVEMENT_TYPE_NONE", 0),
    "patrol":    ("HOENN_PANGEA_BEH_PATROL", "MOVEMENT_TYPE_NONE", 0),
    "swim_laps": ("HOENN_PANGEA_BEH_SWIM_LAPS", "MOVEMENT_TYPE_NONE", 0),
    "fly":       ("HOENN_PANGEA_BEH_FLY", "MOVEMENT_TYPE_NONE", 0),
    "chase":     ("HOENN_PANGEA_BEH_CHASE", "MOVEMENT_TYPE_NONE", 0),
    # 2.2-09
    "pop":       ("HOENN_PANGEA_BEH_POP", "MOVEMENT_TYPE_NONE", 1),
    "splash":    ("HOENN_PANGEA_BEH_SPLASH", "MOVEMENT_TYPE_NONE", 1),
    "doze":      ("HOENN_PANGEA_BEH_DOZE", "MOVEMENT_TYPE_NONE", 0),
    "bounce":    ("HOENN_PANGEA_BEH_BOUNCE", "MOVEMENT_TYPE_NONE", 2),
    "faceoff":   ("HOENN_PANGEA_BEH_FACEOFF", "MOVEMENT_TYPE_NONE", 0),
    "play":      ("HOENN_PANGEA_BEH_PLAY", "MOVEMENT_TYPE_NONE", 0),
    "ride":      ("HOENN_PANGEA_BEH_RIDE", "MOVEMENT_TYPE_NONE", 0),
}
PAIRED = ("faceoff", "play")
# Behaviours that stay within `range` of their own tile (the rest roam their path or area).
RANGED = ("HOENN_PANGEA_BEH_ENGINE", "HOENN_PANGEA_BEH_GRAZE", "HOENN_PANGEA_BEH_POP", "HOENN_PANGEA_BEH_SPLASH",
          "HOENN_PANGEA_BEH_BOUNCE", "HOENN_PANGEA_BEH_DOZE")
# How far past its zone a vignette's area may reach: driven members roam their
# whole area, and NEAR_X/NEAR_Y's slack is three tiles.
AREA_SLACK = 2
# An object is hidden while its flag is set. HnS sets FLAG_DAY_POKEMON at night and
# FLAG_NIGHT_POKEMON by day (UpdateTimeOfDay, src/overworld.c), so a day-only member
# takes FLAG_DAY_POKEMON and a night-only one FLAG_NIGHT_POKEMON.
TIME_FLAG = {"always": "0", "day": "FLAG_DAY_POKEMON", "night": "FLAG_NIGHT_POKEMON"}
LAYOUTS = {l["id"]: l for l in json.load(open(P("data/layouts/layouts.json")))["layouts"] if "id" in l}


def die(msg):
    sys.exit("gen_hoenn_pangea: " + msg)


def cells(layout_id):
    """(w, h, {(x, y): (collision, elevation, behaviour)})"""
    l = LAYOUTS[layout_id]
    w, h = l["width"], l["height"]
    d = struct.unpack("<%dH" % (w * h), open(P(l["blockdata_filepath"]), "rb").read()[: w * h * 2])
    npri = 512 if l.get("layout_version", "emerald") == "emerald" else 640
    (pri, _), (sec, _) = TS[l["primary_tileset"]], TS[l["secondary_tileset"]]
    out = {}
    for y in range(h):
        for x in range(w):
            v = d[y * w + x]
            mt = v & 0x3FF
            a = pri[mt] if mt < npri else (sec[mt - npri] if mt - npri < len(sec) else 0)
            out[x, y] = ((v >> 10) & 3, v >> 12, a & 0xFF)
    return w, h, out


def is_slot(o):
    return o.get("script") == SLOT_SCRIPT


def free_tile(c, x, y, water, taken):
    col, elev, beh = c.get((x, y), (1, 0, 0))
    if col or (x, y) in taken["fixed"]:
        return False
    return beh in WATER if water else beh in LAND


def straight(m, spec, path, c, water, taken):
    """Waypoints in the area, on the right ground, each in line with the next
    (same row or column, every tile between free), so a greedy step reaches it."""
    x0, y0, x1, y1 = spec["area"]
    for i, (x, y) in enumerate(path):
        if not (x0 <= x <= x1 and y0 <= y <= y1) or not free_tile(c, x, y, water, taken):
            die(f"{m}: vignette {spec['key']}: waypoint ({x},{y}) is outside the area or not free {'water' if water else 'land'}")
        nx, ny = path[(i + 1) % len(path)]
        if nx != x and ny != y:
            die(f"{m}: vignette {spec['key']}: waypoints ({x},{y}) and ({nx},{ny}) aren't in a line")
        for k in range(1, max(abs(nx - x), abs(ny - y))):
            tx, ty = x + k * ((nx > x) - (nx < x)), y + k * ((ny > y) - (ny < y))
            if not free_tile(c, tx, ty, water, taken):
                die(f"{m}: vignette {spec['key']}: ({tx},{ty}) between waypoints isn't free")


def auto_lap(m, spec, c, taken):
    """The biggest rectangle of free water around the anchor (4x3 down to 2x2)."""
    x0, y0, x1, y1 = spec["area"]
    ax, ay = spec["anchor"]
    best = None
    for w, h in ((4, 3), (3, 3), (4, 2), (3, 2), (2, 2)):
        for ly in range(y0, y1 - h + 2):
            for lx in range(x0, x1 - w + 2):
                ring = [(x, ly) for x in range(lx, lx + w)] + [(lx + w - 1, y) for y in range(ly + 1, ly + h)] + \
                       [(x, ly + h - 1) for x in range(lx + w - 2, lx - 1, -1)] + [(lx, y) for y in range(ly + h - 2, ly, -1)]
                if all(free_tile(c, x, y, True, taken) for x, y in ring):
                    d = (lx + w / 2 - ax) ** 2 + (ly + h / 2 - ay) ** 2
                    if best is None or d < best[0]:
                        best = (d, [(lx, ly), (lx + w - 1, ly), (lx + w - 1, ly + h - 1), (lx, ly + h - 1)])
        if best:
            return best[1]
    die(f"{m}: vignette {spec['key']}: no 2x2 ring of free water for its laps; give it a \"path\"")


# Day-only and night-only Pokémon are never out together (the other half's
# objects are hidden), so they only keep clear of their own half and of the
# "always" ones (2.2-24: a spot can then hold a day group and a night group).
CLASH = {"always": ("always", "day", "night"), "day": ("always", "day"), "night": ("always", "night")}

def place(spec, m, c, all_taken):
    """Members of one vignette, each a dict ready for the header."""
    time = spec.get("time", "always")
    taken = {"fixed": all_taken["fixed"],
             "members": set().union(*(all_taken["members"][t] for t in CLASH[time]))}
    x0, y0, x1, y1 = spec["area"]
    ax, ay = spec["anchor"]
    out = []
    flat = [mem for mem in spec["members"] for _ in range(mem.get("count", 1))]
    roles = [mem.get("role") for mem in flat]
    last_in_line = None  # followers walk in single file: each trails the one before
    for idx, mem in enumerate(flat):
        beh = mem.get("behaviour", "idle")
        if beh not in BEHAVIOURS:
            die(f"{m}: vignette {spec['key']}: unknown behaviour {beh}")
        enum, mv, rng = BEHAVIOURS[beh]
        rng = mem.get("range", rng)
        want_water = mem.get("water", beh in ("swim", "swim_laps", "splash"))
        partner, path = 0xFF, []
        if beh == "follow":
            if "leader" not in roles:
                die(f"{m}: vignette {spec['key']}: a follower needs a member with \"role\": \"leader\"")
            partner = roles.index("leader") if last_in_line is None else last_in_line
            last_in_line = idx
        elif beh == "chase":
            partner = roles.index("target") if "target" in roles else \
                next((i for i, o in enumerate(flat) if o.get("behaviour") != "chase"), None)
            if partner is None:
                die(f"{m}: vignette {spec['key']}: a chaser needs someone to chase (\"role\": \"target\")")
        elif beh in PAIRED:
            pair = [i for i, o in enumerate(flat) if o.get("behaviour") == beh]
            if len(pair) != 2:
                die(f"{m}: vignette {spec['key']}: {beh} needs exactly two members with it, found {len(pair)}")
            partner = pair[1] if idx == pair[0] else pair[0]
        elif beh == "ride":
            if "carrier" not in roles:
                die(f"{m}: vignette {spec['key']}: a rider needs a member with \"role\": \"carrier\"")
            partner = roles.index("carrier")
            if partner > idx:
                die(f"{m}: vignette {spec['key']}: list the carrier before its rider")
            if flat[partner].get("behaviour") not in ("swim_laps", "patrol"):
                die(f"{m}: vignette {spec['key']}: a carrier swims laps or patrols")
        elif beh in ("patrol", "swim_laps"):
            path = [tuple(p) for p in mem.get("path", spec.get("path", []))]
            if not path:
                if beh == "patrol":
                    die(f"{m}: vignette {spec['key']}: a patrol needs a \"path\"")
                path = auto_lap(m, spec, c, taken)
            straight(m, spec, path, c, want_water, taken)
            if len(path) == 2 and sum(1 for o in flat if o.get("behaviour") == beh
                                      and [tuple(p) for p in o.get("path", spec.get("path", []))] == path) > 1:
                die(f"{m}: vignette {spec['key']}: two {beh} members on a two-point path would meet head on; "
                    "give them a loop of three or more points")
        elif beh == "fly":
            path = [tuple(p) for p in spec.get("perches", [])]
            if len(path) < 2:
                die(f"{m}: vignette {spec['key']}: a flier needs two or more \"perches\"")
            zx = spec["_zone_rect"]
            for x, y in path:
                if not (zx[0] - AREA_SLACK <= x <= zx[2] + AREA_SLACK and zx[1] - AREA_SLACK <= y <= zx[3] + AREA_SLACK):
                    die(f"{m}: vignette {spec['key']}: perch ({x},{y}) is too far outside its zone")
                if (x, y) in spec["_keep"]:
                    die(f"{m}: vignette {spec['key']}: perch ({x},{y}) is on or next to a join")
        # Patrollers, swimmers and fliers start on one of their own points (the
        # k-th member of that behaviour on the k-th point); the rest go nearest the anchor.
        if beh == "ride":
            # On its carrier's back: the same tile, never anyone else's.
            x, y, elev = out[partner]["x"], out[partner]["y"], out[partner]["elevation"]
        elif path:
            k = sum(1 for o in out if o["behaviour"] == enum)
            cands = path[k % len(path):] + path[:k % len(path)]
            spot = next(((x, y) for x, y in cands if (x, y) not in taken["members"] and (x, y) not in taken["fixed"]), None)
            if spot is None:
                die(f"{m}: vignette {spec['key']}: more {beh} members than free points")
            x, y = spot
            elev = c.get((x, y), (0, 3, 0))[1]
            if beh in ("patrol", "swim_laps"):
                # Its own start first, so every walker of a shared path goes the
                # same way round instead of heading for each other's points.
                i = path.index(spot)
                path = path[i:] + path[:i]
        else:
            spots = []
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    if not free_tile(c, x, y, want_water, taken):
                        continue
                    if any(max(abs(x - px), abs(y - py)) < 2 for px, py in taken["members"]):
                        continue
                    spots.append(((x - ax) ** 2 + (y - ay) ** 2, y, x, c[x, y][1]))
            if not spots:
                die(f"{m}: vignette {spec['key']}: no free tile left for {mem['species']}")
            _, y, x, elev = min(spots)
        if beh == "fly" and elev == 0:
            elev = 3  # a perch on a tree or rock: drawn as on the ground around it
        taken["members"].add((x, y))
        all_taken["members"][time].add((x, y))
        if enum in RANGED:
            rng = clear_range(x, y, rng, spec["_keep"])
        out.append({"species": mem["species"], "x": x, "y": y, "elevation": elev, "movement": mv,
                    "range": rng, "flag": TIME_FLAG[spec.get("time", "always")], "vignette": spec["key"],
                    "behaviour": enum, "partner": partner, "path": path, "area": spec["area"],
                    "line": spec.get("line")})
    return out


def roam(mem):
    """The box a member can be anywhere in, for the screen check: (x0, y0, x1, y1)."""
    x, y = mem["x"], mem["y"]
    if mem["behaviour"] in RANGED:
        r = mem["range"]
        return x - r, y - r, x + r, y + r
    pts = mem["path"] or []
    if pts:
        return (min(p[0] for p in pts), min(p[1] for p in pts), max(p[0] for p in pts), max(p[1] for p in pts))
    return tuple(mem["area"])


def roam_object(mem):
    """check_screens counts a wanderer as its tile +- its range: a box around its
    roam box's middle covers that box exactly (a tile over when it's even)."""
    x0, y0, x1, y1 = roam(mem)
    return {"x": (x0 + x1) // 2, "y": (y0 + y1) // 2,
            "movement_range_x": (x1 - x0 + 1) // 2, "movement_range_y": (y1 - y0 + 1) // 2}


def near(a, b):
    """Can an object in rect b come into view from a tile of rect a?"""
    dx = max(b[0] - a[2], a[0] - b[2], 0)
    dy = max(b[1] - a[3], a[1] - b[3], 0)
    return dx <= NEAR_X and dy <= NEAR_Y


def join_keep_clear(m):
    """Review fix (2.2 review): the tiles of a map's joins that Pokémon must keep
    off, so a member never stands on, or wanders over, a gap you walk through:
    every join trigger (gen_pangea_joins.py), every tile a join from another map
    lands you on, and one tile around each. Without it FROSTREACH's SEEL family
    blocked its south gap and WYNAUT, MUNCHLAX and SNORLAX sat on landing tiles."""
    keep = {(int(e["x"]), int(e["y"])) for e in m.get("coord_events", [])
            if str(e.get("script", "")).startswith("PangeaJoin_")}
    inc = P("data/scripts/hoenn_pangea_joins.inc")
    if os.path.exists(inc):
        for mp, x, y in re.findall(r"\twarp (MAP_\w+), (\d+), (\d+)", open(inc).read()):
            if mp == m["id"]:
                keep.add((int(x), int(y)))
    return {(x + dx, y + dy) for x, y in keep for dx in (-1, 0, 1) for dy in (-1, 0, 1)}


def clip_area(m, spec, keep):
    """Shrink a vignette's area, one side at a time, until no keep-clear tile is
    in it (each time the side that loses the fewest tiles)."""
    x0, y0, x1, y1 = spec["area"]
    while True:
        inside = [(x, y) for x, y in keep if x0 <= x <= x1 and y0 <= y <= y1]
        if not inside:
            break
        x, y = inside[0]
        cuts = [((x - x0 + 1) * (y1 - y0 + 1), (x + 1, y0, x1, y1)),
                ((x1 - x + 1) * (y1 - y0 + 1), (x0, y0, x - 1, y1)),
                ((y - y0 + 1) * (x1 - x0 + 1), (x0, y + 1, x1, y1)),
                ((y1 - y + 1) * (x1 - x0 + 1), (x0, y0, x1, y - 1))]
        x0, y0, x1, y1 = min(cuts)[1]
        if x0 > x1 or y0 > y1:
            die(f"{m}: vignette {spec['key']}: nothing of its area is left clear of the joins")
    spec["area"] = [x0, y0, x1, y1]


def clear_range(x, y, rng, keep):
    """The largest range <= rng whose box around (x, y) holds no keep-clear tile."""
    while rng > 0 and any(abs(kx - x) <= rng and abs(ky - y) <= rng for kx, ky in keep):
        rng -= 1
    return rng


def build(path):
    v = json.load(open(path))
    name = v["map"]
    mpath = P("data/maps", name, "map.json")
    m = json.load(open(mpath))
    w, h, c = cells(m["layout"])
    fixed = [o for o in m["object_events"] if not is_slot(o)]
    pool = TEMPLATES - len(fixed)
    if "pool" in v:  # a smaller pool makes a test map stream harder
        pool = min(pool, v["pool"])
    zones = v["zones"]
    if len(zones) > 32:
        die(f"{name}: more than 32 zones (the neighbour mask is a u32)")
    owner = {}
    for i, z in enumerate(zones):
        x0, y0, x1, y1 = z["rect"]
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if (x, y) in owner:
                    die(f"{name}: tile ({x},{y}) is in zones {zones[owner[x, y]]['key']} and {z['key']}")
                owner[x, y] = i
    missing = [(x, y) for y in range(h) for x in range(w) if (x, y) not in owner]
    if missing:
        die(f"{name}: {len(missing)} tiles in no zone, first {missing[0]}")
    zi = {z["key"]: i for i, z in enumerate(zones)}
    taken = {"fixed": {(int(o["x"]), int(o["y"])) for o in fixed} |
                      {(int(wp["x"]), int(wp["y"])) for wp in m.get("warp_events", [])},
             "members": {t: set() for t in CLASH}}
    keep = join_keep_clear(m)
    taken["fixed"] |= keep
    keys = set()
    by_zone = [[] for _ in zones]
    for spec in v["vignettes"]:
        if spec["key"] in keys:
            die(f"{name}: vignette key {spec['key']} twice")
        keys.add(spec["key"])
        if spec["zone"] not in zi:
            die(f"{name}: vignette {spec['key']}: no zone {spec['zone']}")
        zr = zones[zi[spec["zone"]]]["rect"]
        ax0, ay0, ax1, ay1 = spec["area"]
        if ax0 < zr[0] - AREA_SLACK or ay0 < zr[1] - AREA_SLACK or ax1 > zr[2] + AREA_SLACK or ay1 > zr[3] + AREA_SLACK:
            die(f"{name}: vignette {spec['key']}: its area reaches more than {AREA_SLACK} tiles past zone {spec['zone']} "
                "(streaming only loads a zone's neighbours, and its members roam the whole area)")
        spec["_zone_rect"] = zr
        clip_area(name, spec, keep)
        spec["_keep"] = keep
        by_zone[zi[spec["zone"]]] += place(spec, name, c, taken)
    if sum(len(z) for z in by_zone) > 512:
        die(f"{name}: more than 512 Pokémon (the runtime's member bitmap)")
    nbr = [[j for j, b in enumerate(zones) if j != i and near(a["rect"], b["rect"])] for i, a in enumerate(zones)]
    for i, z in enumerate(zones):
        n = len(by_zone[i]) + sum(len(by_zone[j]) for j in nbr[i])
        if n > pool:
            die(f"{name}: zone {z['key']} and its neighbours need {n} templates, the pool has {pool}")
    # Screen budget: everything a tile can see is loaded, so count it all at once.
    synth = dict(m)
    synth["object_events"] = fixed + [
        {"graphics_id": f"OBJ_EVENT_GFX_MON_BASE+{mem['species']}", **roam_object(mem),
         "movement_type": "MOVEMENT_TYPE_WANDER_AROUND",
         # check_screens.count_map(m, "night") leaves out objects flagged NIGHT_FLAG
         # (its "day" DAY_FLAG), so hand it the flag of the half each member is hidden
         # in, to have its labels match ours.
         "flag": {"FLAG_DAY_POKEMON": check_screens.NIGHT_FLAG,
                  "FLAG_NIGHT_POKEMON": check_screens.DAY_FLAG}.get(mem["flag"], "0")}
        for zm in by_zone for mem in zm]
    worst = []
    for scen in ("day", "night"):
        o, pal, t, at, at_t = check_screens.count_map(synth, scen)
        worst.append((scen, o, pal, t, at, at_t))
        if o > check_screens.OBJECT_BUDGET or pal > check_screens.PALETTE_BUDGET or t > check_screens.TILE_BUDGET:
            hide = check_screens.NIGHT_FLAG if scen == "night" else check_screens.DAY_FLAG
            seen = sorted({ob["graphics_id"].split("+")[-1] for ob in synth["object_events"]
                           if ob["flag"] != hide and abs(int(ob["x"]) - at[0]) <= 12 + int(ob.get("movement_range_x", 0))
                           and abs(int(ob["y"]) - at[1]) <= 11 + int(ob.get("movement_range_y", 0))})
            die(f"{name} ({scen}): a screen needs {o} objects / {pal} palettes / {t} tiles at {at} "
                f"(budget {check_screens.OBJECT_BUDGET} / {check_screens.PALETTE_BUDGET} / {check_screens.TILE_BUDGET}); "
                f"near it: {', '.join(seen)}")
    # The pool in map.json: fixed objects first, then the slots.
    m["object_events"] = fixed + [{
        "graphics_id": "OBJ_EVENT_GFX_MON_BASE+SPECIES_NONE", "x": 0, "y": 0, "elevation": 0,
        "movement_type": "MOVEMENT_TYPE_NONE", "movement_range_x": 0, "movement_range_y": 0,
        "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
        "script": SLOT_SCRIPT, "flag": POOL_FLAG} for _ in range(pool)]
    return {"name": name, "id": m["id"], "zones": zones, "nbr": nbr, "by_zone": by_zone, "first_slot": len(fixed),
            "map": m, "mpath": mpath, "worst": worst, "pool": pool}


def line_label(mapname, key):
    return f"HoennSeek_Text_Pangea_{mapname.replace('_hoenn', '').replace('Pangea_', '')}_{key}"


def lines_inc(maps):
    """data/scripts/hoenn_pangea_lines.inc: every vignette's line (2.2-09)."""
    from gen_hoenn_hints import wrap
    L = ["@ Generated by tools/hoenn/gen_hoenn_pangea.py from data/hoenn/pangea/vignettes/*.json. Do not edit.",
         "@ What talking to a Pangea Pokémon says: one line per vignette (src/hoenn_pangea_behaviour_b.c).", ""]
    for mp in maps:
        seen = set()
        for mem in (mem for zm in mp["by_zone"] for mem in zm):
            if mem["line"] and mem["vignette"] not in seen:
                seen.add(mem["vignette"])
                L.append(f"{line_label(mp['name'], mem['vignette'])}::")
                L.append(f'\t.string "{wrap(mem["line"])}$"')
                L.append("")
    return "\n".join(L) + "\n"


def group_keys():
    """The species groups' keys (2.2-04), upper case: a vignette's key starts with
    its group's (a group of one family keeps the group's key)."""
    path = P("data/hoenn/pangea/groups.json")
    if not os.path.exists(path):
        return []
    return sorted((g["key"].upper() for g in json.load(open(path))["groups"]), key=len, reverse=True)


def group_of(key, keys):
    """Follower reactions (2.2 review): the group a vignette belongs to. Test maps'
    vignettes aren't from a group; each is its own."""
    for k in keys:
        if key == k or key.startswith(k + "_"):
            return k
    return key


def header(maps):
    gkeys = group_keys()
    L = ["// Generated by tools/hoenn/gen_hoenn_pangea.py from data/hoenn/pangea/vignettes/*.json. Do not edit.",
         "// Included by src/hoenn_pangea_stream.c; the structs are in include/hoenn_pangea.h.", ""]
    for mp in maps:
        sym = mp["name"].replace("_hoenn", "")
        flat = [mem for zm in mp["by_zone"] for mem in zm]
        # Vignettes in member order (a vignette's members are together: one zone each).
        vig, vfirst = [], {}
        for i, mem in enumerate(flat):
            if mem["vignette"] not in vfirst:
                vfirst[mem["vignette"]] = (len(vig), i)
                vig.append([mem["vignette"], mem["area"], i, 0, mem["line"]])
            vig[vfirst[mem["vignette"]][0]][3] += 1
        waypoints = []
        L.append(f"static const struct HoennPangeaMember sPangeaMembers_{sym}[] = {{")
        zone_of = [zi for zi, zm in enumerate(mp["by_zone"]) for _ in zm]
        for i, mem in enumerate(flat):
            vi, first = vfirst[mem["vignette"]]
            partner = mem["partner"]
            plen, pstart = len(mem["path"]), 0
            if plen:
                key = list(mem["path"])
                # Members of a vignette sharing a path share its waypoints.
                for k in range(len(waypoints) - plen + 1):
                    if waypoints[k:k + plen] == key:
                        pstart = k
                        break
                else:
                    pstart = len(waypoints)
                    waypoints += key
            L.append(f"    {{OBJ_EVENT_GFX_MON_BASE + {mem['species']}, {mem['x']}, {mem['y']}, {mem['elevation']}, "
                     f"{mem['movement']}, {mem['range']}, {mem['behaviour']}, {mem['flag']}, {vi}, "
                     f"{'HOENN_PANGEA_NO_PARTNER' if partner == 0xFF else partner}, {plen}, {pstart}}}, "
                     f"// {mp['zones'][zone_of[i]]['key']}: {mem['vignette']}")
        L.append("};")
        L.append(f"static const struct HoennPangeaVignette sPangeaVignettes_{sym}[] = {{")
        # A vignette's group, numbered per map in order of first use: the vignettes
        # of one species group stand on one spot, and a follower of that group
        # gets a welcome from all of them (src/hoenn_pangea_reactions.c).
        gnum = {}
        for key, (x0, y0, x1, y1), first, count, line in vig:
            text = line_label(mp["name"], key) if line else "NULL"
            g = gnum.setdefault(group_of(key, gkeys), len(gnum))
            if g > 255:
                die(f"{mp['name']}: more than 256 groups")
            L.append(f"    {{{x0}, {y0}, {x1}, {y1}, {first}, {count}, {g}, {text}}}, // {key}")
        L.append("};")
        L.append(f"static const u8 sPangeaWaypoints_{sym}[][2] = {{")
        L.append("    " + (", ".join(f"{{{x}, {y}}}" for x, y in waypoints) or "{0, 0}") + ",")
        L.append("};")
        # 2.2-37: members that may be the biome's shiny of the day. A shiny object
        # loads its own sprite sheet, so only a member whose species nothing else
        # on its spot shows at the same hours (same area; a day-only and a
        # night-only member never meet) can be one without costing tiles.
        def meet(a, b):
            return a["flag"] == "0" or b["flag"] == "0" or a["flag"] == b["flag"]
        shinies = [i for i, mem in enumerate(flat)
                   if not any(j != i and o["species"] == mem["species"] and tuple(o["area"]) == tuple(mem["area"])
                              and meet(o, mem) for j, o in enumerate(flat))]
        mp["shiny_count"] = len(shinies)
        L.append(f"static const u16 sPangeaShinies_{sym}[] = {{")
        L.append("    " + (", ".join(str(i) for i in shinies) or "0") + ",")
        L.append("};")
        L.append(f"static const struct HoennPangeaZone sPangeaZones_{sym}[] = {{")
        first = 0
        for zi, z in enumerate(mp["zones"]):
            x0, y0, x1, y1 = z["rect"]
            mask = sum(1 << j for j in mp["nbr"][zi])
            L.append(f"    {{{x0}, {y0}, {x1}, {y1}, {first}, {len(mp['by_zone'][zi])}, 0x{mask:X}}}, // {z['key']}")
            first += len(mp["by_zone"][zi])
        L.append("};")
        L.append("")
    externs = sorted({line_label(mp["name"], mem["vignette"]) for mp in maps for zm in mp["by_zone"] for mem in zm if mem["line"]})
    L[3:3] = [f"extern const u8 {e}[];" for e in externs] + ([""] if externs else [])
    L.append("static const struct HoennPangeaStreamMap sPangeaStreamMaps[] = {")
    for mp in maps:
        sym = mp["name"].replace("_hoenn", "")
        L.append(f"    {{{mp['id']}, sPangeaZones_{sym}, sPangeaMembers_{sym}, sPangeaVignettes_{sym}, sPangeaWaypoints_{sym}, "
                 f"ARRAY_COUNT(sPangeaZones_{sym}), {mp['first_slot']}, sPangeaShinies_{sym}, {mp['shiny_count']}, "
                 f"ARRAY_COUNT(sPangeaVignettes_{sym})}},")
    L.append("};")
    return "\n".join(L) + "\n"


def main():
    check = "--check" in sys.argv
    maps = [build(f) for f in sorted(glob.glob(P("data/hoenn/pangea/vignettes/*.json")))]
    out = {P("src/data/hoenn_pangea_vignettes.h"): header(maps),
           P("data/scripts/hoenn_pangea_lines.inc"): lines_inc(maps)}
    for mp in maps:
        out[mp["mpath"]] = json.dumps(mp["map"], indent=2, ensure_ascii=False) + "\n"
    changed = [p for p, t in out.items() if not os.path.exists(p) or open(p, encoding="utf-8").read() != t]
    if check:
        if changed:
            die("out of date: " + ", ".join(os.path.relpath(p, ROOT) for p in changed))
    else:
        for p in changed:
            open(p, "w", encoding="utf-8").write(out[p])
    for mp in maps:
        n = sum(len(z) for z in mp["by_zone"])
        busiest = max(len(mp["by_zone"][i]) + sum(len(mp["by_zone"][j]) for j in mp["nbr"][i]) for i in range(len(mp["zones"])))
        w = " / ".join(f"{s}: {o} obj, {p} pal, {t} tiles" for s, o, p, t, _, _ in mp["worst"])
        print(f"{mp['name']}: {len(mp['zones'])} zones, {n} Pokémon, busiest zone set {busiest} of "
              f"{mp['pool']} slots; worst screen {w}")


if __name__ == "__main__":
    main()
