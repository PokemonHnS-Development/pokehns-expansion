#!/usr/bin/env python3
"""Hoenn & Seek 2.2-24..29: draft a biome's vignette file from its species groups.

    tools/hoenn/gen_pangea_vignette_layout.py BIOME [BIOME...] [--dry-run]

Reads data/hoenn/pangea/groups.json (2.2-04: every species in exactly one group)
and the biome's map, and writes data/hoenn/pangea/vignettes/<biome>.json for
gen_hoenn_pangea.py. The file is a draft: hand edits are expected afterwards
(lines, a nicer anchor), and a hand-edited file is never overwritten unless it's
named again on the command line.

What the budgets force (measured in 2.2-03 and 2.2-07):
  - a group is ~5 species, ~500 of a screen's 640 sprite tiles, so two groups
    that are out together must never be in one view: groups sit on SPOTS that no
    screen sees two of (check_screens' window around AREA-tile boxes). A spot
    holds a day group and a night group. Every group is out every day (Bryan,
    Dec 1): a biome short of spots gets a bigger map, not groups taking turns;
  - a zone and its neighbours hold at most 64 templates, day and night together,
    so a group keeps at most MAX_PER_GROUP Pokémon (every species once, the
    rest of its counts trimmed from the largest);
  - when a map has fewer spots than its day (or night) groups need, "any"
    groups are dealt out to day and night.

Each group becomes one vignette per family (each with its own leader), plus one
for a pair (faceoff/play) and one for a ferry. Behaviour suggestions from
groups.json are turned into generator behaviours:
  wander, graze, follow (behind the family's first non-follower; a family of
  followers only wanders), chase (after its family's first non-chaser, which
  grazes), fly_perches -> fly (perches: free tiles at the corners of the spot),
  swim_laps (on water near the spot), sleep -> doze, pop_up -> pop, bounce,
  splash, patrol -> wander, pair -> faceoff (play for Plusle/Minun), ferry ->
  carrier + ride.
Lines are a short sentence per vignette from LINES (2.2-33 is the dialogue pass).
"""
import json, os, random, sys
from collections import OrderedDict, deque

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)

import gen_hoenn_pangea as gp  # noqa: E402
import gen_hoenn_pangea_groups as gg  # noqa: E402
import check_screens as cs  # noqa: E402
from gen_hoenn_pangea import LAND, WATER, SEAWEED  # noqa: E402  (LAND includes THE DEEP's seabed)

MAPS = {"EDGE": "Pangea_Edge_hoenn", "FOREST": "Pangea_Forest_hoenn", "RIVERLANDS": "Pangea_Riverlands_hoenn",
        "SHORE": "Pangea_Shore_hoenn", "DEEP": "Pangea_Deep_hoenn", "CAVERNS": "Pangea_Caverns_hoenn",
        "HIGHLANDS": "Pangea_Highlands_hoenn", "DUNES": "Pangea_Dunes_hoenn", "EMBER": "Pangea_Ember_hoenn",
        "FROST": "Pangea_Frost_hoenn", "RUINS": "Pangea_Ruins_hoenn", "HEART": "Pangea_Heart_hoenn"}
MAX_PER_GROUP = 7
AREA = 3                           # a spot's area: anchor +- AREA
ZONE_W, ZONE_H = 20, 15
FAMILY_OFFSETS = [(0, 0), (-3, 1), (3, 1), (0, 3), (-3, -2), (3, -2)]
STAGE = {}  # species -> evolution stage, filled by build()
PLAY_PAIRS = {frozenset(("SPECIES_PLUSLE", "SPECIES_MINUN"))}

# A few lines per behaviour, taken in turn through a biome so neighbours differ.
# {big} is the family's most evolved Pokémon there.
LINES = {
    "follow": ["Wherever {big} goes, the little ones go too.",
               "{big} keeps looking back to check nobody's been left behind.",
               "A family out for a walk, with {big} in front.",
               "{big} leads the way. The little ones do their best to keep up."],
    "fly": ["They hop from perch to perch, keeping an eye on you.",
            "{big} watches from up high, ready to take off.",
            "The flock never stays in one place for long."],
    "graze": ["{big} is nibbling at the grass, quite at ease.",
              "{big} doesn't seem to mind you at all.",
              "{big} stops eating for a moment to look at you."],
    "wander": ["{big} pads about, curious about everything.",
               "{big} sniffs the air, then goes back to exploring.",
               "{big} is in no hurry to be anywhere."],
    "swim_laps": ["{big} swims round and round without a care.",
                  "{big} glides through the water in lazy circles."],
    "doze": ["{big} is fast asleep. Best not to wake it.",
             "{big} is snoring softly."],
    "chase": ["They're playing tag, and nobody's winning.",
              "{big} is trying to get away, but not very hard."],
    "faceoff": ["These two aren't about to back down.",
                "Neither of them will look away first."],
    "play": ["These two never stop playing.",
             "They tumble about, cheering each other on."],
    "ride": ["{big} gives the little ones a ride."],
    "pop": ["Something keeps popping up out of the ground."],
    "bounce": ["{big} just can't keep still.",
               "Boing! Boing! {big} is full of beans today."],
    "splash": ["Splash! Splash! {big} is having a great time."],
}


_NAMES = None


def name(sp):
    """The species' in-game name (its speciesName, as the message box shows it).
    2.2-40: it used to be built from the constant, which leaked form names into lines
    ("DEOXYS ATTACK", "PORYGON Z")."""
    global _NAMES
    if _NAMES is None:
        import gen_hoenn_mon_lines
        _NAMES = gen_hoenn_mon_lines.species_names()
    return _NAMES.get(sp[len("SPECIES_"):], gg.display(sp).upper())


def reachable(c, w, h, start, surf=False):
    """Tiles you can walk to from `start` (collision and elevation, as gen_pangea_joins).
    With `surf`, water counts too (RIVERLANDS' east bank is across the river);
    stepping onto or off water ignores elevation, as in the game."""
    seen = {start}
    q = deque([start])
    while q:
        x, y = q.popleft()
        _, e0, _ = c[x, y]
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if not (0 <= nx < w and 0 <= ny < h) or (nx, ny) in seen:
                continue
            col, e1, beh = c[nx, ny]
            wet = surf and beh in WATER
            if col or (beh not in LAND and beh not in SEAWEED and not wet):
                continue
            if not wet and c[x, y][2] not in WATER and e0 not in (0, 15) and e1 not in (0, 15) and e0 != e1:
                continue
            seen.add((nx, ny))
            q.append((nx, ny))
    return seen


def count_near(c, x, y, r, kinds):
    return sum(1 for dy in range(-r, r + 1) for dx in range(-r, r + 1)
               if c.get((x + dx, y + dy), (1, 0, 0))[0] == 0 and c[x + dx, y + dy][2] in kinds)


def apart(a, b, rb=AREA):
    """Can no screen see both? check_screens' window (WIN_*) around any tile,
    against a box AREA tiles around spot a and rb tiles around b."""
    dx, dy = abs(a[0] - b[0]), abs(a[1] - b[1])
    return dx > AREA + rb + cs.WIN_LEFT + cs.WIN_RIGHT or dy > AREA + rb + cs.WIN_UP + cs.WIN_DOWN


def pick_spots(c, w, h, reach, need_water, keep_clear=()):
    """As many spots as fit, on reachable open land, no two in one view; the
    packing with the most spots wins, then the one with the most wet spots."""
    # Open land, or (for maps with water groups) a stretch of bank: half
    # land for the walkers, a good share of water for the swimmers.
    def ok(t):
        nl = count_near(c, *t, AREA, LAND)
        return nl >= 34 or (need_water and nl >= 18 and count_near(c, *t, AREA, WATER) >= 16)
    land = [t for t in sorted(reach) if c[t][2] in LAND and 3 <= t[0] < w - 3 and 3 <= t[1] < h - 3 and ok(t)]
    wetset = {t for t in land if count_near(c, *t, AREA, WATER) >= 10}
    rng = random.Random(24)
    best = []
    orders = [sorted(land, key=k) for k in (lambda t: (t[1], t[0]), lambda t: (t[1], -t[0]), lambda t: (-t[1], t[0]),
                                             lambda t: (-t[1], -t[0]), lambda t: (t[0], t[1]), lambda t: (-t[0], t[1]))]
    for _ in range(60):
        o = land[:]
        rng.shuffle(o)
        orders.append(o)
    for order in orders:
        if need_water:  # wet spots first, so water groups have somewhere to go
            order = [t for t in order if t in wetset] + [t for t in order if t not in wetset]
        spots = []
        for t in order:
            if all(apart(t, s2) for s2 in spots) and all(apart(t, k, 0) for k in keep_clear):
                spots.append(t)
        score = (len(spots), min(need_water, sum(1 for t in spots if t in wetset)), sum(count_near(c, *t, 3, LAND) for t in spots))
        if not best or score > best[0]:
            best = [score, spots]
    return best[1]


def trim(members):
    """Every species once, then counts trimmed (largest first) to MAX_PER_GROUP."""
    ms = [dict(m) for m in members]
    while sum(m["count"] for m in ms) > MAX_PER_GROUP:
        big = max(ms, key=lambda m: m["count"])
        if big["count"] == 1:
            break
        big["count"] -= 1
    return ms


def family_split(group, fam):
    out = OrderedDict()
    pair, ferry = [], []
    for m in group["members"]:
        if m["behaviour"] == "pair":
            pair.append(m)
        elif m["behaviour"] == "ferry":
            ferry.append(m)
        else:
            out.setdefault(fam[m["species"]], []).append(m)
    return list(out.values()), pair, ferry


# Species that only ever swim (fish and the like): never put on land, and
# their groups go to the wettest spots. Water/Ground fish (BARBOACH) count.
SWIMMERS = {"SPECIES_" + n for n in (
    "MAGIKARP GOLDEEN SEAKING FEEBAS MILOTIC BARBOACH WHISCASH LAPRAS HORSEA SEADRA KINGDRA TENTACOOL TENTACRUEL "
    "CHINCHOU LANTURN REMORAID OCTILLERY QWILFISH MANTINE MANTYKE CARVANHA SHARPEDO WAILMER WAILORD RELICANTH LUVDISC "
    "CLAMPERL HUNTAIL GOREBYSS FINNEON LUMINEON STARYU STARMIE SHELLDER CLOYSTER SEEL DEWGONG KYOGRE").split()}


def vignette_members(fam_members, water_ok):
    """Generator members for one family, with roles."""
    out = []
    lead = next((m for m in fam_members if m["behaviour"] not in ("follow", "chase")), None)
    for m in fam_members:
        for _ in range(m["count"]):
            b = m["behaviour"]
            mem = {"species": m["species"]}
            if b == "fly_perches":
                mem["behaviour"] = "fly"
            elif b == "sleep":
                mem["behaviour"] = "doze"
            elif b == "pop_up":
                mem["behaviour"] = "pop"
            elif b == "patrol":
                mem["behaviour"] = "wander"
            elif b == "swim_laps" or (m["species"] in SWIMMERS and b not in ("splash", "ferry") and water_ok):
                mem["behaviour"] = "swim_laps" if water_ok else "wander"
                if water_ok:
                    mem["water"] = True
            elif b in ("follow", "chase"):
                mem["behaviour"] = b if lead is not None else "wander"
            elif b in ("bounce", "splash", "graze", "wander"):
                mem["behaviour"] = b
                if b == "splash":
                    if not water_ok:
                        mem["behaviour"] = "wander"
            else:
                mem["behaviour"] = "wander"
            out.append(mem)
    # the leader: the first member of `lead`'s species that isn't a follower/chaser
    if any(x["behaviour"] in ("follow", "chase") for x in out):
        for x in out:
            if x["species"] == lead["species"] and x["behaviour"] not in ("follow", "chase", "fly", "swim_laps", "doze", "pop"):
                x["role"] = "leader" if any(y["behaviour"] == "follow" for y in out) else "target"
                if any(y["behaviour"] == "chase" for y in out):
                    x["role"] = "target"
                break
        else:  # nobody can lead: followers wander
            for x in out:
                if x["behaviour"] in ("follow", "chase"):
                    x["behaviour"] = "wander"
    # a follower and a chaser can't both want a leader/target in one vignette
    roles = {x.get("role") for x in out}
    for x in out:
        if x["behaviour"] == "follow" and "leader" not in roles:
            x["behaviour"] = "wander"
        if x["behaviour"] == "chase" and "target" not in roles:
            x["behaviour"] = "wander"
    # leaders/targets must come first among their dependants: move them to the front
    out.sort(key=lambda x: 0 if x.get("role") else 1)
    return out


def line_for(members, used):
    """A line for the vignette's main behaviour; `used` counts lines taken per behaviour."""
    order = ["ride", "faceoff", "play", "pop", "bounce", "splash", "doze", "chase", "follow", "swim_laps", "fly", "graze", "wander"]
    behs = [m["behaviour"] for m in members]
    b = next(k for k in order if k in behs)
    big = max(members, key=lambda m: (STAGE.get(m["species"], 0), m.get("role") is not None))["species"]
    n = used.get(b, 0)
    used[b] = n + 1
    return LINES[b][n % len(LINES[b])].format(big=name(big))


def build(biome, dry):
    mapname = MAPS[biome]
    groups = [g for g in json.load(open(P("data/hoenn/pangea/groups.json")))["groups"] if g["biome"] == biome]
    scope = [s for _, s in gg.in_scope()]
    fam, stage = gg.families(scope, gg.species_data())
    STAGE.update(stage)
    m = json.load(open(P("data/maps", mapname, "map.json")))
    w, h, c = gp.cells(m["layout"])
    wx, wy = m["warp_events"][0]["x"], m["warp_events"][0]["y"]
    reach = reachable(c, w, h, (wx, wy), surf=True)
    fixed = {(o["x"], o["y"]) for o in m.get("object_events", []) if not gp.is_slot(o)}

    def needs_water(g):
        return any(x["behaviour"] in ("swim_laps", "splash", "ferry") or x["species"] in SWIMMERS for x in g["members"])

    # Spots, then who goes where: a spot holds one group by day and one by night.
    nwet = sum(1 for g in groups if needs_water(g))
    # A fixed Pokémon (THE EDGE's CELEBI) takes a sheet of its own: no group in view of it.
    mons = [(o["x"], o["y"]) for o in m.get("object_events", [])
            if not gp.is_slot(o) and "MON_BASE" in str(o.get("graphics_id", ""))]
    spots = pick_spots(c, w, h, reach - fixed, nwet, mons)
    S = len(spots)
    wet_spot = [count_near(c, *t, AREA, WATER) >= 10 for t in spots]
    wetness = [count_near(c, *t, AREA, WATER) for t in spots]

    def water_need(g):
        return sum(x.get("count", 1) for x in g["members"]
                   if x["behaviour"] in ("swim_laps", "splash", "ferry") or x["species"] in SWIMMERS)
    day = [g for g in groups if g["time"] == "day"]
    night = [g for g in groups if g["time"] == "night"]
    anyt = [g for g in groups if g["time"] not in ("day", "night")]
    times, at = {}, {}
    if len(day) + len(anyt) <= S and len(night) + len(anyt) <= S:
        for g in anyt:
            times[g["key"]] = "always"
    else:  # deal "any" out, to the side with fewer
        for g in sorted(anyt, key=lambda g: not needs_water(g)):
            nd = len(day) + sum(1 for t in times.values() if t == "day")
            nn = len(night) + sum(1 for t in times.values() if t == "night")
            times[g["key"]] = "day" if nd <= nn else "night"
    for g in day:
        times[g["key"]] = "day"
    for g in night:
        times[g["key"]] = "night"
    always = [g for g in groups if times[g["key"]] == "always"]
    for g in sorted(always, key=lambda g: not needs_water(g)):  # whole spots, both sides
        open_ = [i for i in range(S) if i not in at.values()]
        at[g["key"]] = next((i for i in open_ if wet_spot[i] == needs_water(g)), open_[0])
    for side in ("day", "night"):
        mine = [g for g in groups if times[g["key"]] == side]
        free = [i for i in range(S) if not any(at.get(g["key"]) == i for g in always)]
        if len(mine) > len(free):
            sys.exit(f"{biome}: {len(mine)} {side} groups but only {len(free)} free spots on {mapname} "
                     f"({w}x{h}); the map needs to grow")
        for g in sorted(mine, key=lambda g: -water_need(g)):
            # the wettest free spot for the group that needs the most water,
            # the driest for a group with none
            pick = max(free, key=lambda i: wetness[i] if needs_water(g) else -wetness[i])
            free.remove(pick)
            at[g["key"]] = pick
    # zones: a grid, shifted so the used spots' areas lose least to it (an
    # area may only reach 2 tiles past its zone), within 32 zones
    def grid(ox, oy):
        xs = sorted({0} | {x for x in range(ox, w, ZONE_W) if x > 0})
        ys = sorted({0} | {y for y in range(oy, h, ZONE_H) if y > 0})
        out = []
        for j, zy in enumerate(ys):
            for i, zx in enumerate(xs):
                x1 = (xs[i + 1] if i + 1 < len(xs) else w) - 1
                y1 = (ys[j + 1] if j + 1 < len(ys) else h) - 1
                out.append({"key": f"Z{i}{j}", "rect": [zx, zy, x1, y1]})
        return out

    def clipped(zs):
        lost = 0
        for i in set(at.values()):
            sx, sy = spots[i]
            z = next(z["rect"] for z in zs if z["rect"][0] <= sx <= z["rect"][2] and z["rect"][1] <= sy <= z["rect"][3])
            lost += max(0, z[0] - 2 - (sx - AREA)) + max(0, sx + AREA - z[2] - 2) + \
                max(0, z[1] - 2 - (sy - AREA)) + max(0, sy + AREA - z[3] - 2)
        return lost

    zones = min((grid(ox, oy) for oy in range(0, ZONE_H) for ox in range(0, ZONE_W)
                 if len(grid(ox, oy)) <= 32 and min(r["rect"][2] - r["rect"][0] for r in grid(ox, oy)) >= 4
                 and min(r["rect"][3] - r["rect"][1] for r in grid(ox, oy)) >= 4),
                key=lambda zs: (clipped(zs), len(zs)))

    def zone_of(x, y):
        return next(z for z in zones if z["rect"][0] <= x <= z["rect"][2] and z["rect"][1] <= y <= z["rect"][3])

    # vignettes
    vigs = []
    used_lines = {}
    used_perches = {}
    for g in groups:
        sx, sy = spots[at[g["key"]]]
        water_ok = count_near(c, sx, sy, AREA, WATER) >= 6
        zr = zone_of(sx, sy)["rect"]  # an area may reach 2 tiles past its zone (the generator's rule)
        area = [max(1, sx - AREA, zr[0] - 2), max(1, sy - AREA, zr[1] - 2),
                min(w - 2, sx + AREA, zr[2] + 2), min(h - 2, sy + AREA, zr[3] + 2)]
        fams, pair, ferry = family_split({"members": trim(g["members"])}, fam)
        laps_left = 3  # swimmers going round, for the whole group
        # and room on the water at all: about one swimmer per four water tiles
        wet_left = max(1, sum(1 for yy in range(area[1], area[3] + 1) for xx in range(area[0], area[2] + 1)
                              if c[xx, yy][0] == 0 and c[xx, yy][2] in WATER) // 4)
        parts = [vignette_members(f, water_ok) for f in fams]
        if pair:
            sps = frozenset(x["species"] for x in pair)
            b = "play" if sps in PLAY_PAIRS else "faceoff"
            parts.append([{"species": x["species"], "behaviour": b} for x in pair])
        if ferry and water_ok:
            carrier, *riders = ferry
            parts.append([{"species": carrier["species"], "behaviour": "swim_laps", "water": True, "role": "carrier"}] +
                         [{"species": r["species"], "behaviour": "ride"} for r in riders])
        elif ferry:
            parts.append([{"species": x["species"], "behaviour": "wander"} for x in ferry])
        for k, members in enumerate(parts):
            ox, oy = FAMILY_OFFSETS[k % len(FAMILY_OFFSETS)]
            key = g["key"].upper() if len(parts) == 1 else f"{g['key'].upper()}_{members[0]['species'][8:]}"
            v = OrderedDict([("_group", g["key"]), ("key", key), ("zone", None), ("time", times[g["key"]]),
                             ("anchor", [min(max(sx + ox, area[0]), area[2]), min(max(sy + oy, area[1]), area[3])]),
                             ("area", area)])
            # merge counts back to the file's compact form
            # A spot's water holds about three swimmers going round; the
            # rest wander the bank instead.
            laps = [x for x in members if x["behaviour"] == "swim_laps" and x.get("role") != "carrier"]
            keep, laps_left = laps[:laps_left], max(0, laps_left - len(laps))
            for x in laps[len(keep):]:
                if x["species"] in SWIMMERS:  # a fish splashes about instead
                    x["behaviour"] = "splash"
                else:
                    x["behaviour"] = "wander"
                x.pop("water", None)
            # Every species keeps one; only extra copies give way. A fish copy
            # with no room is left out, anyone else walks the bank.
            wet = lambda x: (x.get("water") or x["behaviour"] in ("splash", "ferry", "swim_laps")) \
                and x.get("role") != "carrier" and x["behaviour"] != "ride"
            firsts, seen_sp = set(), set()
            for i, x in enumerate(members):
                if x["species"] not in seen_sp:
                    seen_sp.add(x["species"])
                    firsts.add(i)
            wet_left -= sum(1 for i in firsts if wet(members[i]))
            kept = []
            for i, x in enumerate(members):
                if i not in firsts and wet(x):
                    if wet_left <= 0:
                        if x["species"] in SWIMMERS:
                            continue
                        x["behaviour"] = "wander"
                        x.pop("water", None)
                    else:
                        wet_left -= 1
                kept.append(x)
            members = kept
            merged = []
            for mem in members:
                if merged and {k2: v2 for k2, v2 in merged[-1].items() if k2 != "count"} == mem:
                    merged[-1]["count"] = merged[-1].get("count", 1) + 1
                else:
                    merged.append(dict(mem))
            v["members"] = merged
            if any(x["behaviour"] == "fly" for x in members):
                mx, my = (area[0] + area[2]) // 2, (area[1] + area[3]) // 2
                corners = [(area[0] + 1, area[1] + 1), (area[2] - 1, area[3] - 1), (area[2] - 1, area[1] + 1), (area[0] + 1, area[3] - 1),
                           (mx, area[1]), (mx, area[3]), (area[0], my), (area[2], my)]
                # Several flocks on one spot each get perches of their own: the
                # generator counts a flock's perches as taken by its flyers.
                taken_perches = used_perches.setdefault(tuple(area), set())
                want = max(4, sum(x.get("count", 1) for x in members if x["behaviour"] == "fly") + 2)
                perches = []
                for cx, cy in corners:
                    if len(perches) >= want:
                        break
                    best = min(((x, y) for y in range(area[1], area[3] + 1) for x in range(area[0], area[2] + 1)
                                if gp.free_tile(c, x, y, False, {"fixed": fixed}) and (x, y) not in taken_perches
                                and (x, y) not in perches),
                               key=lambda t: (t[0] - cx) ** 2 + (t[1] - cy) ** 2, default=None)
                    if best:
                        perches.append(best)
                taken_perches.update(perches)
                v["perches"] = [list(p) for p in perches]
            v["line"] = line_for(members, used_lines)
            vigs.append(v)
    for v in vigs:
        v["zone"] = zone_of(*spots[at[v.pop("_group")]])["key"]
    out = OrderedDict([("comment", f"{biome}'s vignettes, drafted by tools/hoenn/gen_pangea_vignette_layout.py from groups.json "
                                   f"({len(groups)} groups on {S} spots, no two in one view), then hand-checked."),
                       ("map", mapname), ("zones", zones), ("vignettes", vigs)])
    path = P("data/hoenn/pangea/vignettes", biome.lower() + ".json")
    if dry:
        print(json.dumps(out, indent=1)[:3000])
    else:
        json.dump(out, open(path, "w"), indent=2)
        open(path, "a").write("\n")
    print(f"{biome}: {len(groups)} groups, {len(vigs)} vignettes, {S} spots: "
          + ", ".join(f"{g['key']}@{spots[at[g['key']]]}/{times[g['key']]}" for g in groups))


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    for b in args:
        build(b.upper(), "--dry-run" in sys.argv)
