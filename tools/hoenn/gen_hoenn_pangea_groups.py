#!/usr/bin/env python3
"""Hoenn & Seek 2.2-04: Pangea's grouping plan.

Pangea (hoenn-docs/2.2-plan.md) shows every in-scope species in the
overworld, not as a catalogue but in groups ("vignettes") that fit one screen:
families together, common species in numbers, canon pairs, canon loners. This
generator decides, for each of the 416 species of the living dex
(hoenn-docs/living-dex.md), which group it lives in and in which biome. The
vignette parts (2.2-24..29) then place the groups on the maps.

How a species finds its biome (all automatic, then overridden by hand):
  1. Where it lives in the game today. Every wild table HnS compiles
     (src/data/wild_encounters.json's `_hns` tables and the Hoenn tables in
     data/hoenn/wild_encounters_hoenn.json) votes for a habitat: land tables
     by their map (HABITAT_RULES below: caves, forest, desert...), water and
     fishing tables for the river or the sea (coastal maps are the sea),
     underwater tables for the deep sea. A vote counts once per map.
  2. Its types (TYPE_BIOMES): a Fire type leans to EMBER PEAKS, Ice to
     FROSTREACH, Ghost to the SUNKEN RUINS... The first type counts more.
  3. A whole evolution family goes where its members' votes add up, so a
     species that's never wild (Venusaur, a starter, a fossil) follows its
     family.
  4. data/hoenn/pangea/groups_rules.json, by hand: families sent elsewhere,
     families split (Eevee's), single species joined into canon pairs, the
     legendaries' homes, sleepers, loners, night groups. Every rule there has
     a reason written next to it, for Bryan's review.

What a group is (reworked after Bryan's review: "intermingle the species more"):
  - one or more whole families (or split parts, or joins) of the same biome,
    mixed: the largest families are placed first, and each goes into the open
    group of its biome it fits best (shared types, similar habitat votes), so
    most groups hold two or three families. Water-only and land-only families
    never share a group (flyers go with either); day and night families never
    do ("any" goes with either and takes the group's time);
  - at most MAX_SPECIES different species and MAX_TILES sprite tiles (2.2-03:
    a screen holds 640, a 32x32 species sheet takes 112-144, so the edge of
    the next vignette still fits); one family is at most MAX_FAMILY species;
  - members with a count: a family's first stage comes in numbers, the middle
    stage fewer, the final stage one (the leader), unless a rule says
    otherwise; a group holds at most MAX_POKEMON Pokemon, so mixed groups trim
    their largest counts (evolved ones first);
  - **legendaries and mythicals** (the species data's isRestrictedLegendary,
    isSubLegendary, isMythical) are always one Pokemon and always on their own
    (or as their canon trio, the Regis), as are 64x64 species and the rules'
    `solo` loners. Before the review a lone single-stage species was counted
    three times, which is why the beasts and birds showed up as three each;
  - a time: "day", "night" or "any". A family only in night tables is a night
    family;
  - a suggested behaviour per member, from the plan's library (5.4); the
    vignette parts may change it.

Output:
  data/hoenn/pangea/groups.json   the groups (lane B owns it, plan 2.2-lanes 5.3)
  hoenn-docs/2.2-groups.md        the review doc: every biome's groups
Checks (exit 1): every in-scope species in exactly one group, no group over
the species or tile limit, every rule names a real species, family or biome.

Usage: tools/hoenn/gen_hoenn_pangea_groups.py [--explain SPECIES]
"""
import json, os, re, sys
from collections import defaultdict, Counter

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ow_sheets  # noqa: E402

RULES = P("data/hoenn/pangea/groups_rules.json")
OUT = P("data/hoenn/pangea/groups.json")
DOC = P("hoenn-docs/2.2-groups.md")

MAX_SPECIES = 5     # five species fit when most are 4-frame sheets (5 x 112 = 560 tiles)
MAX_FAMILY = 4      # a single family (or split part, or join) is at most four species
MAX_POKEMON = 10    # plan round 9: a vignette is 8-10 Pokemon (2.1-03's object budget is 13 a screen)
MAX_TILES = 576     # the real limit: four 8-frame species (4 x 144); a legendary alone is 448

# The twelve biomes of plan section 4 (working names; Bryan names them in 05).
BIOMES = ["EDGE", "FOREST", "RIVERLANDS", "SHORE", "DEEP", "CAVERNS",
          "HIGHLANDS", "DUNES", "EMBER", "FROST", "RUINS", "HEART"]
BIOME_NAMES = {"EDGE": "THE EDGE", "FOREST": "OLD FOREST", "RIVERLANDS": "RIVERLANDS",
               "SHORE": "THE SHORE", "DEEP": "THE DEEP", "CAVERNS": "CAVERNS",
               "HIGHLANDS": "HIGHLANDS", "DUNES": "DUNE SEA", "EMBER": "EMBER PEAKS",
               "FROST": "FROSTREACH", "RUINS": "SUNKEN RUINS", "HEART": "THE HEART"}

# Land tables: a map's habitat by its name (first match wins). Maps not listed
# are meadow (THE EDGE): HnS's routes and towns.
HABITAT_RULES = [
    (r"Underwater|SeafloorCavern", "DEEP"),
    (r"IcePath|MtSilver_Snow|SnowsweptCavern|ShoalCave_LowTideIceRoom|SeafoamIslands|Route50|SinjohRuins_RegiceRoom", "FROST"),
    (r"FieryPath|MagmaHideout|JaggedPass|MtChimney|Route113|CinnabarIsland|UlaUla_Cave", "EMBER"),
    (r"Route111|DesertUnderpass|MirageTower|Route228", "DUNES"),
    (r"RuinsOfAlph|SinjohRuins|TinTower|SproutTower|BurnedTower|MtPyre_[0-9]|SkyPillar|AbandonedShip|LavenderTown|"
     r"MtPyre_Summit|NewMauville|RocketHideout", "RUINS"),
    (r"Cave|Tunnel|MtMortar|MtMoon|UnionCave|DarkCave|Granite|Rusturf|VictoryRoad|CliffEdge|WhirlIslands|"
     r"DragonsDen|SlowpokeWell|MeteorFalls|Altering|CaveOfOrigin", "CAVERNS"),
    (r"IlexForest|ViridianForest|PetalburgWoods|Akala_Forest|NationalPark|Route119|Route120|Route123|"
     r"SafariZone_?Brush|SafariZone_Southwest|Route36|Route37|Route38", "FOREST"),
    (r"MtSilver|Route112|Route114|Route115|Route3$|Route4$|Route9$|Route10$|Route26|Route27|Route45|Route46|"
     r"MtPyre_Exterior|SafariZone_?Mountain|SafariZone_North|SafariZone_Top|TohjoFalls|Route22$|Route28", "HIGHLANDS"),
    (r"Route10[5-9]|Route13[0-4]|Route12[4-9]|Route40|Route41|Route19|Route20|Route21|Route34|CianwoodCity|"
     r"OlivineCity|SlateportCity|LilycoveCity|DewfordTown|PacifidlogTown|MossdeepCity|EverGrandeCity|"
     r"SafariZoneBeach|MelemeleIsle|AkalaIsle|UlaulaIsle|PoniIsle|VermilionCity|SootopolisCity|"
     r"SouthernIsland|FarawayIsland|AlolaWater|Route47|Route48", "SHORE"),
]
# Water tables: these maps' water is the sea; any other map's is a river or pond.
SEA_MAPS = r"Route10[5-9]|Route1[23][0-9]|Route40|Route41|Route19|Route20|Route21|Route34|CianwoodCity|" \
           r"OlivineCity|SlateportCity|LilycoveCity|DewfordTown|PacifidlogTown|MossdeepCity|EverGrandeCity|" \
           r"SafariZoneBeach|MelemeleIsle|AkalaIsle|UlaulaIsle|PoniIsle|VermilionCity|SootopolisCity|AlolaWater|" \
           r"WhirlIslands|SeafoamIslands|CinnabarIsland|PalletTown|Route47|Route48|SouthernIsland|FarawayIsland"

TYPE_BIOMES = {
    "FIRE": "EMBER", "ICE": "FROST", "GHOST": "RUINS", "GROUND": "DUNES", "ROCK": "CAVERNS",
    "WATER": "RIVERLANDS", "GRASS": "FOREST", "BUG": "FOREST", "FLYING": "HIGHLANDS",
    "DRAGON": "HIGHLANDS", "STEEL": "CAVERNS", "PSYCHIC": "RUINS", "FIGHTING": "HIGHLANDS",
    "POISON": "FOREST", "ELECTRIC": "EDGE", "NORMAL": "EDGE", "FAIRY": "EDGE", "DARK": "FOREST",
}
TYPE_WEIGHT = (3.0, 1.5)   # first type, second type
WILD_WEIGHT = 6.0          # the wild votes, as shares, add up to this per species
MEADOW_DAMP = 0.6          # a meadow vote counts this much (unlisted maps default to meadow)
TABLE_WEIGHT = {"land_mons": 2.0, "water_mons": 2.0, "fishing_mons": 1.0, "rock_smash_mons": 1.0}

# Member counts by evolution stage, unless a rule sets them.
STAGE_COUNTS = {0: 3, 1: 2, 2: 1}


# ---------------------------------------------------------------- inputs

def in_scope():
    """Species names of the living dex (hoenn-docs/living-dex.md, generated by living_dex.py)."""
    out = []
    for line in open(P("hoenn-docs/living-dex.md")):
        m = re.match(r"\|\s*(\d+)\s*\|\s*([A-Z0-9_]+)\s*\|", line)
        if m:
            out.append((int(m.group(1)), "SPECIES_" + m.group(2)))
    return out


def species_data():
    """SPECIES_X -> {types, evos}; Pokémon built by macros are skipped (in scope they're plain)."""
    info = {}
    for n in range(1, 10):
        text = open(P("src/data/pokemon/species_info/gen_%d_families.h" % n)).read()
        parts = re.split(r"^    \[(SPECIES_[A-Z0-9_]+)\]\s*=", text, flags=re.M)
        for i in range(1, len(parts), 2):
            name, body = parts[i], parts[i + 1]
            t = re.search(r"\.types\s*=\s*MON_TYPES\(([^)]*)\)", body)
            types = [x.strip()[5:] for x in t.group(1).split(",")] if t else []
            em = re.search(r"\.evolutions\s*=\s*EVOLUTION\((.*?)\)\s*,\s*\n", body, re.S)
            evos = set(re.findall(r"\{\s*EVO_[A-Z_]+\s*,[^,{}]*,\s*(SPECIES_[A-Z0-9_]+)", em.group(1))) if em else set()
            legend = bool(re.search(r"\.is(RestrictedLegendary|SubLegendary|Mythical)\s*=\s*TRUE", body))
            info.setdefault(name, {"types": list(dict.fromkeys(types)), "evos": evos, "legend": legend})
    return info


def wild_votes():
    """SPECIES_X -> Counter(biome -> weight), and the set of species seen only at night."""
    votes = defaultdict(Counter)
    day, night = set(), set()

    def habitat(map_name, field):
        if field in ("water_mons", "fishing_mons"):
            if re.search(r"Underwater|SeafloorCavern", map_name):
                return "DEEP"
            return "SHORE" if re.search(SEA_MAPS, map_name) else "RIVERLANDS"
        for pat, biome in HABITAT_RULES:
            if re.search(pat, map_name):
                return biome
        return "EDGE"

    tables = []
    for g in json.load(open(P("src/data/wild_encounters.json")))["wild_encounter_groups"]:
        for e in g["encounters"]:
            if "_hns" in e["base_label"]:
                tables.append((e["base_label"][1:], e))
    for e in json.load(open(P("data/hoenn/wild_encounters_hoenn.json")))["encounters"]:
        tables.append((e["base_label"][len("gHoenn_"):], e))
    seen = set()
    for label, e in tables:
        if "Unused" in label:
            continue
        map_name = re.sub(r"_hns.*$", "", label)
        is_night = "Night" in label
        for field, w in TABLE_WEIGHT.items():
            mons = (e.get(field) or {}).get("mons") or []
            for mon in mons:
                sp = mon["species"]
                (night if is_night else day).add(sp)
                key = (sp, map_name, field)
                if key in seen:
                    continue
                seen.add(key)
                votes[sp][habitat(map_name, field)] += w
    return votes, night - day


def families(scope, info):
    """Family id (its first stage) for every species, from evolutions."""
    parent = {}
    for sp in info:
        for t in info[sp]["evos"]:
            parent.setdefault(t, sp)

    def root(sp):
        seen = set()
        while sp in parent and sp not in seen:
            seen.add(sp)
            sp = parent[sp]
        return sp

    def stage(sp):
        n, seen = 0, set()
        while sp in parent and sp not in seen:
            seen.add(sp)
            sp = parent[sp]
            n += 1
        return n
    return {sp: root(sp) for sp in scope}, {sp: stage(sp) for sp in scope}


# ---------------------------------------------------------------- building

def build(explain=None):
    rules = json.load(open(RULES))
    scope_list = in_scope()
    scope = [sp for _, sp in scope_list]
    dex = {sp: n for n, sp in scope_list}
    info = species_data()
    votes, night_only = wild_votes()
    fam, stage = families(scope, info)
    errors = []

    def known(sp, where):
        if sp not in dex:
            errors.append(f"{where}: {sp} is not an in-scope species")
            return False
        return True

    # Score each species, then each family.
    def score(sp):
        # Wild votes as shares (a species on 40 routes doesn't outvote its
        # types), meadow votes damped: every route is "meadow" by default.
        c = Counter()
        v = votes.get(sp, {})
        total = sum(v.values())
        for b, w in v.items():
            c[b] += WILD_WEIGHT * w / total * (MEADOW_DAMP if b == "EDGE" else 1.0)
        for t, w in zip(info.get(sp, {}).get("types", []), TYPE_WEIGHT):
            c[TYPE_BIOMES.get(t, "EDGE")] += w
        return c

    fam_members = defaultdict(list)
    for sp in scope:
        fam_members[fam[sp]].append(sp)
    for f in fam_members:
        fam_members[f].sort(key=lambda s: (stage[s], dex[s]))

    # Hand rules: splits make sub-families ("units") before biomes are picked.
    units = {}  # unit id -> {"members": [...], "biome": None, "why": [...]}
    split_done = set()
    for s in rules.get("splits", []):
        for i, part in enumerate(s["parts"]):
            uid = s["family"] + "#" + str(i)
            mem = [m for m in part["members"] if known(m, "split " + s["family"])]
            units[uid] = {"members": mem, "biome": part.get("biome"), "why": [s["why"]],
                          "name": part.get("name")}
            split_done.update(mem)
    for f, mem in fam_members.items():
        rest = [m for m in mem if m not in split_done]
        if rest:
            units[f] = {"members": rest, "biome": None, "why": [], "name": None}
    # Joins: two units become one group (canon pairs, a ferry...).
    unit_of = {m: u for u, d in units.items() for m in d["members"]}
    for j in rules.get("joins", []):
        mem = [m for m in j["species"] if known(m, "join " + j.get("name", ""))]
        if not mem:
            continue
        uid = "join:" + j["name"]
        new = {"members": [], "biome": j.get("biome"), "why": [j["why"]], "name": j["name"]}
        for m in mem:
            u = unit_of.get(m)
            if u is None or u not in units:
                continue
            d = units.pop(u)
            for x in d["members"]:
                if x not in new["members"]:
                    new["members"].append(x)
                unit_of[x] = uid
            new["why"] = d["why"] + new["why"]
            new["biome"] = new["biome"] or d["biome"]
        units[uid] = new
    # Family biome overrides.
    for o in rules.get("biomes", []):
        if o["biome"] not in BIOMES:
            errors.append(f"biome rule {o}: unknown biome")
            continue
        if not known(o["species"], "biome rule"):
            continue
        u = unit_of.get(o["species"])
        units[u]["biome"] = o["biome"]
        units[u]["why"].append(o["why"])
    # Automatic biome for the rest.
    for u, d in units.items():
        total = Counter()
        for m in d["members"]:
            total += score(m)
        d["scores"] = total
        if not d["biome"]:
            d["biome"] = max(BIOMES, key=lambda b: (total[b], -BIOMES.index(b)))
            d["auto"] = True
        if explain and explain in d["members"]:
            print(explain, "unit", u, "->", d["biome"], dict(total.most_common(6)), d["why"])

    # Per-species details from rules.
    counts = {c["species"]: c["count"] for c in rules.get("counts", []) if known(c["species"], "count")}
    behaviours = {b["species"]: b["behaviour"] for b in rules.get("behaviours", []) if known(b["species"], "behaviour")}
    times = {}
    for t in rules.get("times", []):
        if known(t["species"], "time"):
            times[t["species"]] = t["time"]

    solo_rules = {}
    for o in rules.get("solo", []):
        if known(o["species"], "solo rule"):
            solo_rules[o["species"]] = o["why"]

    def tile_cost(m):
        return ow_sheets.object_cost("OBJ_EVENT_GFX_MON_BASE+" + m)[1]

    # Each unit (a family, a split part or a join): checks, its time, and
    # whether it stays on its own.
    for u, d in units.items():
        mem = d["members"]
        if len(mem) > MAX_FAMILY:
            errors.append(f"{u}: {len(mem)} species (max {MAX_FAMILY}): split it in groups_rules.json")
        d["tiles"] = sum(tile_cost(m) for m in mem)
        big = [m for m in mem if tile_cost(m) >= 448]
        if big and len(mem) > 1:
            errors.append(f"{u}: {big[0]} is 64x64 (448 tiles) and must be alone")
        if d["tiles"] > max(MAX_TILES, 448):
            errors.append(f"{u}: {d['tiles']} sprite tiles (max {MAX_TILES})")
        tvals = {times.get(m) for m in mem if m in times}
        # A rule's time wins; otherwise a unit is a night unit only if every member is
        # wild and only in night tables (a starter's final form alone at night doesn't count).
        d["time"] = tvals.pop() if len(tvals) == 1 else ("night" if all(m in night_only for m in mem) else "any")
        d["legend"] = any(info.get(m, {}).get("legend") for m in mem)
        d["solo"] = bool(big) or d["legend"] or any(m in solo_rules for m in mem)
        if any(m in solo_rules for m in mem):
            d["why"] = d["why"] + [solo_rules[m] for m in mem if m in solo_rules]
        d["aquatic"] = aquatic_kind(mem, info)
        d["types"] = {t for m in mem for t in info.get(m, {}).get("types", [])}

    # Mixing (Bryan, 2.2-04 review: "intermingle the species more"): families
    # that share a biome and a time share a group, up to MAX_SPECIES species
    # and MAX_TILES tiles. Largest units first; each goes to the open group it
    # fits best (shared types, similar habitat votes), never water-only with
    # land-only, or opens a new group. Legendaries, 64x64 species and the
    # rules' loners stay on their own.
    packs = []  # [ [unit ids], ... ]

    def pack_time(pk):
        # "any" families take on a day or night family's time when they share a group.
        ts = {units[x]["time"] for x in pk} - {"any"}
        return ts.pop() if ts else "any"
    order = sorted(units, key=lambda u: (-len(units[u]["members"]), min(dex[m] for m in units[u]["members"])))
    for u in order:
        d = units[u]
        if d["solo"]:
            packs.append([u])
            continue
        best, best_score = None, None
        for pk in packs:
            first = units[pk[0]]
            ptime = pack_time(pk)
            if first["solo"] or first["biome"] != d["biome"] or not times_mix(ptime, d["time"]):
                continue
            if sum(len(units[x]["members"]) for x in pk) + len(d["members"]) > MAX_SPECIES:
                continue
            if sum(units[x]["tiles"] for x in pk) + d["tiles"] > MAX_TILES:
                continue
            kinds = {units[x]["aquatic"] for x in pk} | {d["aquatic"]}
            if {"water", "land"} <= kinds:
                continue
            sc = sum(affinity(units[x], d) for x in pk) / len(pk)
            # Prefer filling a group that has room for exactly this unit.
            room = MAX_SPECIES - sum(len(units[x]["members"]) for x in pk) - len(d["members"])
            key = (sc - 0.15 * room - (0.5 if ptime != d["time"] else 0.0), -packs.index(pk))
            if best_score is None or key > best_score:
                best, best_score = pk, key
        if best is None:
            packs.append([u])
        else:
            best.append(u)

    groups = []
    for pk in packs:
        ptime = pack_time(pk)
        pk.sort(key=lambda x: min((stage[m], dex[m]) for m in units[x]["members"]))
        members = []
        for u in pk:
            d = units[u]
            mem = d["members"]
            for m in mem:
                big = tile_cost(m) >= 448
                if m in counts:
                    n = counts[m]
                elif big or info.get(m, {}).get("legend"):
                    n = 1  # a legendary is one of a kind, even alone
                else:
                    n = STAGE_COUNTS.get(min(stage[m], 2), 1)
                    if len(mem) == 1 and len(pk) == 1:
                        n = 3 if stage[m] == 0 and not info.get(m, {}).get("evos") else 1
                members.append({"species": m, "count": n,
                                "behaviour": behaviours.get(m, default_behaviour(m, info, stage, mem))})
        # A mixed group keeps to MAX_POKEMON: the largest counts give way first (evolved ones before first stages),
        # the rules' counts only when nothing else can; nobody drops below one.
        while sum(m["count"] for m in members) > MAX_POKEMON:
            free = [m for m in members if m["count"] > 1 and m["species"] not in counts]
            pool = free or [m for m in members if m["count"] > 1]
            if not pool:
                break
            max(pool, key=lambda m: (m["count"], stage[m["species"]], -members.index(m)))["count"] -= 1
        names = [units[u]["name"] or display(min(units[u]["members"], key=lambda s: (stage[s], dex[s]))) for u in pk]
        name = " + ".join(names)
        why = []
        for u in pk:
            d = units[u]
            w = " ".join(d["why"]) if d["why"] else auto_reason(d)
            why.append(w if len(pk) == 1 else f"{names[pk.index(u)]}: {w}")
        groups.append({"key": re.sub(r"[^a-z0-9]+", "_", name.lower()).strip("_"), "name": name,
                       "biome": units[pk[0]]["biome"], "time": ptime,
                       "families": len(pk), "members": members,
                       "tiles": sum(units[u]["tiles"] for u in pk), "why": " ".join(why)})
    seen = Counter(m["species"] for g in groups for m in g["members"])
    for sp in scope:
        if seen[sp] != 1:
            errors.append(f"{sp} is in {seen[sp]} groups")
    keys = Counter(g["key"] for g in groups)
    for k, n in keys.items():
        if n > 1:
            errors.append(f"two groups have the key {k}")
    groups.sort(key=lambda g: (BIOMES.index(g["biome"]), min(dex[m["species"]] for m in g["members"])))
    return groups, errors, dex


def display(sp):
    return sp[len("SPECIES_"):].replace("_", " ").title().replace("Mr Mime", "Mr. Mime").replace("Ho Oh", "Ho-Oh")


def default_behaviour(sp, info, stage, members):
    t = info.get(sp, {}).get("types", [])
    if stage[sp] > 0 or len(members) == 1:
        lead = True
    else:
        lead = False
    if "WATER" in t and "FLYING" not in t and "GROUND" not in t and "GRASS" not in t:
        return "swim_laps"
    if "FLYING" in t:
        return "fly_perches"
    if not lead and len(members) > 1:
        return "follow"
    return "graze" if ("GRASS" in t or "NORMAL" in t) else "wander"


def times_mix(a, b):
    """Day and night never share a group; "any" goes with either."""
    return a == b or "any" in (a, b)


def aquatic_kind(mem, info):
    """'water' if every member lives in the water, 'land' if none does and none flies, else 'both'."""
    def kind(m):
        t = info.get(m, {}).get("types", [])
        if "FLYING" in t:
            return "both"
        return "water" if ("WATER" in t and "GROUND" not in t and "GRASS" not in t and "BUG" not in t) else "land"
    ks = {kind(m) for m in mem}
    return ks.pop() if len(ks) == 1 else "both"


def affinity(a, b):
    """How well two units go together: shared types, then similar habitat votes (cosine)."""
    shared = len(a["types"] & b["types"])
    keys = set(a["scores"]) | set(b["scores"])
    dot = sum(a["scores"][k] * b["scores"][k] for k in keys)
    na = sum(v * v for v in a["scores"].values()) ** 0.5
    nb = sum(v * v for v in b["scores"].values()) ** 0.5
    return 0.5 * shared + (dot / (na * nb) if na and nb else 0.0)


def auto_reason(d):
    top = d["scores"].most_common(2)
    return "Automatic: " + ", ".join(f"{BIOME_NAMES[b]} {w:.1f}" for b, w in top) + "."


# ---------------------------------------------------------------- output

def write(groups, dex):
    data = {"_comment": [
        "Generated by tools/hoenn/gen_hoenn_pangea_groups.py (2.2-04) from data/hoenn/pangea/groups_rules.json.",
        "Do not edit: change the rules and re-run. Pangea's groups: every in-scope species exactly once.",
        "behaviour is a suggestion for the vignette parts (2.2-24..29); keys never change once a vignette uses them."],
        "biomes": [{"id": b, "name": BIOME_NAMES[b]} for b in BIOMES],
        "groups": groups}
    text = json.dumps(data, indent=1, ensure_ascii=False) + "\n"
    if not os.path.exists(OUT) or open(OUT).read() != text:
        open(OUT, "w").write(text)

    lines = ["# Pangea: the grouping plan (2.2-04)", "",
             "Generated by `tools/hoenn/gen_hoenn_pangea_groups.py` from `data/hoenn/pangea/groups_rules.json`; "
             "do not edit, change the rules and re-run. **For Bryan's review:** say which groups or homes to change "
             "(\"move Lapras to THE DEEP\", \"Absol alone on a ridge\") and the rules file gets a line.", "",
             f"**{sum(len(g['members']) for g in groups)} species in {len(groups)} groups** over the 12 biomes "
             f"(working names, Bryan names them in 2.2-05). A group has at most {MAX_SPECIES} different species "
             f"and {MAX_POKEMON} Pokémon (2.2-03: a screen holds 640 sprite tiles, about five species). Whole families "
             "stay together, and families of the same biome and time are mixed into one group (Bryan's review: "
             "most groups hold two or three families). Legendaries and mythicals are always one Pokémon on their "
             "own (the Regis as their trio), as are 64x64 species and the rules' loners.", "",
             "Columns: **Members** (count × species, with the suggested behaviour), **Time** (night groups only "
             "appear at night), **Why** (a hand rule's reason, or the automatic vote: wild tables + types).", "",
             "| Biome | Groups | Species | Pokémon |", "|---|---|---|---|"]
    by = defaultdict(list)
    for g in groups:
        by[g["biome"]].append(g)
    for b in BIOMES:
        gs = by[b]
        lines.append(f"| {BIOME_NAMES[b]} | {len(gs)} | {sum(len(g['members']) for g in gs)} | "
                     f"{sum(m['count'] for g in gs for m in g['members'])} |")
    for b in BIOMES:
        lines += ["", f"## {BIOME_NAMES[b]}", "", "| Group | Members | Time | Why |", "|---|---|---|---|"]
        for g in by[b]:
            mem = ", ".join(f"{m['count']}× {display(m['species'])} ({m['behaviour'].replace('_', ' ')})" for m in g["members"])
            lines.append(f"| {g['name']} | {mem} | {g['time']} | {g['why']} |")
    text = "\n".join(lines) + "\n"
    if not os.path.exists(DOC) or open(DOC).read() != text:
        open(DOC, "w").write(text)


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    explain = argv[argv.index("--explain") + 1] if "--explain" in argv else None
    groups, errors, dex = build(explain)
    for e in errors:
        print("gen_hoenn_pangea_groups: " + e, file=sys.stderr)
    if errors:
        return 1
    write(groups, dex)
    c = Counter(g["biome"] for g in groups)
    print(f"pangea groups: {len(groups)} groups, " + ", ".join(f"{b} {c[b]}" for b in BIOMES))
    return 0


if __name__ == "__main__":
    sys.exit(main())
