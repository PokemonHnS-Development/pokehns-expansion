#!/usr/bin/env python3
"""Hoenn & Seek 2.2-07: Pangea's vignettes and scene streaming, from data to the ROM.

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
                    "behaviour": "wander", "role": "leader",
                    "water": false}],    true: placed on surf water, not land
       "line": "..."}                    the vignette's text (2.2-09 shows it)
    ]
  }

Zones must cover the whole map, one zone per tile (the zone you're in is
looked up from your tile). Two zones are NEIGHBOURS when an object in one can
come into view (the engine's spawn window, plus two tiles of wandering) while
you stand in the other; the runtime keeps your zone's and its neighbours'
Pokémon loaded, so nothing pops in on screen.

Placement: a member goes on a free tile inside its vignette's area, nearest the
anchor first: no collision, a land metatile (or surf water for "water"), not a
warp, not a fixed object's tile, and two tiles from every other member (so
wanderers don't block each other). Deterministic.

Checks (the run stops on any):
  - every zone + its neighbours fits the map's pool (64 minus its fixed objects),
    day and night together (day-only and night-only members both hold a slot;
    the engine hides the other half with FLAG_DAY/NIGHT_POKEMON, as HnS's own
    day/night Pokémon do);
  - the screen budget (check_screens.count_map: objects, palettes and 2.2-03's
    sprite tiles), counting the map's fixed objects and every member;
  - every member found a tile.

Writes:
  - src/data/hoenn_pangea_vignettes.h: members, zones and the map table;
  - each streamed map's map.json: its pool, the objects running
    HoennSeek_EventScript_PangeaSlot, filling the map up to 64 templates (the
    engine reads the count from the ROM header, so the slots must be there). Fixed objects are kept first, in
    order; re-runs replace the pool, so they give the same file.
"""
import glob, json, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)

import check_screens  # noqa: E402
from gen_hoenn_ow_mons import TS, MB, LAND, WATER  # noqa: E402

SLOT_SCRIPT = "HoennSeek_EventScript_PangeaSlot"
POOL_FLAG = "FLAG_HOENN_PANGEA_POOL_EMPTY"
TEMPLATES = 64
# The engine's spawn window around the player (TrySpawnObjectEvents): x - 9 .. x + 10,
# y - 7 .. y + 9; plus two tiles for a wanderer and one for the step being taken.
NEAR_X, NEAR_Y = 10 + 3, 9 + 3
MOVEMENT = {   # behaviour -> (movement type, range). 2.2-08 replaces these with real behaviours.
    "wander": ("MOVEMENT_TYPE_WANDER_AROUND", 1),
    "graze": ("MOVEMENT_TYPE_LOOK_AROUND", 0),
    "idle": ("MOVEMENT_TYPE_LOOK_AROUND", 0),
    "sleep": ("MOVEMENT_TYPE_FACE_DOWN", 0),
    "swim": ("MOVEMENT_TYPE_WANDER_AROUND", 1),
}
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


def place(spec, m, c, taken):
    """Members of one vignette, each a dict ready for the header."""
    x0, y0, x1, y1 = spec["area"]
    ax, ay = spec["anchor"]
    out = []
    for mem in spec["members"]:
        want_water = mem.get("water", False)
        for _ in range(mem.get("count", 1)):
            spots = []
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    col, elev, beh = c.get((x, y), (1, 0, 0))
                    if col or (x, y) in taken["fixed"]:
                        continue
                    if (beh in WATER) != want_water or (not want_water and beh not in LAND):
                        continue
                    if any(max(abs(x - px), abs(y - py)) < 2 for px, py in taken["members"]):
                        continue
                    spots.append(((x - ax) ** 2 + (y - ay) ** 2, y, x, elev))
            if not spots:
                die(f"{m}: vignette {spec['key']}: no free tile left for {mem['species']}")
            _, y, x, elev = min(spots)
            taken["members"].add((x, y))
            mv, rng = MOVEMENT.get(mem.get("behaviour", "idle"), MOVEMENT["idle"])
            out.append({"species": mem["species"], "x": x, "y": y, "elevation": elev, "movement": mv,
                        "range": rng, "flag": TIME_FLAG[spec.get("time", "always")], "vignette": spec["key"]})
    return out


def near(a, b):
    """Can an object in rect b come into view from a tile of rect a?"""
    dx = max(b[0] - a[2], a[0] - b[2], 0)
    dy = max(b[1] - a[3], a[1] - b[3], 0)
    return dx <= NEAR_X and dy <= NEAR_Y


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
             "members": set()}
    keys = set()
    by_zone = [[] for _ in zones]
    for spec in v["vignettes"]:
        if spec["key"] in keys:
            die(f"{name}: vignette key {spec['key']} twice")
        keys.add(spec["key"])
        if spec["zone"] not in zi:
            die(f"{name}: vignette {spec['key']}: no zone {spec['zone']}")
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
        {"graphics_id": f"OBJ_EVENT_GFX_MON_BASE+{mem['species']}", "x": mem["x"], "y": mem["y"],
         "movement_type": mem["movement"], "movement_range_x": mem["range"], "movement_range_y": mem["range"],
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
                           if ob["flag"] != hide and abs(int(ob["x"]) - at[0]) <= 12 and abs(int(ob["y"]) - at[1]) <= 11})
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


def header(maps):
    L = ["// Generated by tools/hoenn/gen_hoenn_pangea.py from data/hoenn/pangea/vignettes/*.json. Do not edit.",
         "// Included by src/hoenn_pangea_stream.c, which explains the tables.", ""]
    for mp in maps:
        sym = mp["name"].replace("_hoenn", "")
        L.append(f"static const struct HoennPangeaMember sPangeaMembers_{sym}[] = {{")
        for zi, zm in enumerate(mp["by_zone"]):
            for mem in zm:
                L.append(f"    {{OBJ_EVENT_GFX_MON_BASE + {mem['species']}, {mem['x']}, {mem['y']}, {mem['elevation']}, "
                         f"{mem['movement']}, {mem['range']}, {mem['flag']}}}, // {mp['zones'][zi]['key']}: {mem['vignette']}")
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
    L.append("static const struct HoennPangeaStreamMap sPangeaStreamMaps[] = {")
    for mp in maps:
        sym = mp["name"].replace("_hoenn", "")
        L.append(f"    {{{mp['id']}, sPangeaZones_{sym}, sPangeaMembers_{sym}, ARRAY_COUNT(sPangeaZones_{sym}), {mp['first_slot']}}},")
    L.append("};")
    return "\n".join(L) + "\n"


def main():
    check = "--check" in sys.argv
    maps = [build(f) for f in sorted(glob.glob(P("data/hoenn/pangea/vignettes/*.json")))]
    out = {P("src/data/hoenn_pangea_vignettes.h"): header(maps)}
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
