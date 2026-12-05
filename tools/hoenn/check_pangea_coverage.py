#!/usr/bin/env python3
"""Hoenn & Seek 2.2-31 (sweep): is every Pokémon really in PANGEA, and can you get to it?

    tools/hoenn/check_pangea_coverage.py

PANGEA's promise (hoenn-docs/2.2-plan.md, sections 1 and 3.4) is that every
species of the living dex's scope (416, hoenn-docs/living-dex.md) lives there at
least once. Three generators each check their own step:
  - gen_hoenn_pangea_groups.py: every in-scope species is in exactly one group;
  - gen_pangea_vignette_layout.py: drafts each biome's vignettes from its groups;
  - gen_hoenn_pangea.py: every member found a tile, every zone fits its budget.
Nothing checked the join between them: a vignette file edited by hand (the
fossil pool moved to THE DEEP in 2.2-28, spots moved in the 2.2 review) could
drop a species, or put a group somewhere you can't reach, and every generator
would still pass. This script is that join. It stops the run (exit 1) if:

  1. an in-scope species is in no biome's vignettes (test maps don't count);
  2. a vignette has a species that isn't in scope (a typo, or a cut species);
  3. a group's species isn't in its own biome's file (groups.json's `biome`);
  4. a day-only group only comes out at night, or a night-only one by day;
  5. a vignette has no line (talking to its Pokémon would show nothing);
  6. no tile of a vignette's area is reachable, or next to a reachable tile
     (you could never walk up to it). Reachable = walked from the map's warps
     and from every tile a PANGEA join puts you on, surfing included
     (gen_pangea_vignette_layout.reachable, the same walk the layout tool uses);
  7. a biome in biomes.json has no vignettes file, or a file names a map that
     doesn't exist.

It prints one summary line per biome, so the sweep's numbers can be copied
into the docs. Run by regen_all.sh after the groups check.
"""
import glob, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)

import gen_hoenn_pangea as gp  # noqa: E402
import gen_pangea_vignette_layout as gl  # noqa: E402

# groups.json's biome ids → the vignette file of that biome.
FILES = {"EDGE": "edge", "FOREST": "forest", "RIVERLANDS": "riverlands", "SHORE": "shore",
         "DEEP": "deep", "CAVERNS": "caverns", "HIGHLANDS": "highlands", "DUNES": "dunes",
         "EMBER": "ember", "FROST": "frost", "RUINS": "ruins", "HEART": "heart"}


def landing_tiles():
    """Every tile a join trigger warps you to, per map: the trigger scripts are generated
    as `warp MAP_X, x, y` (or with the player's own x/y in a var); taking each trigger's
    partner tile from joins.json would repeat gen_pangea_joins, so instead seed the walk
    from every join trigger tile itself. A trigger tile is on the map's edge and is where
    you stand on arrival from the other side, give or take one tile."""
    seeds = {}
    for f in glob.glob(P("data/maps/Pangea_*_hoenn/map.json")):
        m = json.load(open(f))
        name = m["name"]
        for c in m.get("coord_events", []):
            if str(c.get("script", "")).startswith("PangeaJoin_"):
                seeds.setdefault(name, set()).add((c["x"], c["y"]))
    return seeds


def main():
    errors = []
    groups = json.load(open(P("data/hoenn/pangea/groups.json")))["groups"]
    scope = {m["species"] for g in groups for m in g["members"]}
    biomes = json.load(open(P("data/hoenn/pangea/biomes.json")))["biomes"]
    seeds = landing_tiles()

    placed = {}       # species -> {(file, time)}
    summary = []
    for b in biomes:
        key = b["key"]
        f = P("data/hoenn/pangea/vignettes", FILES.get(key, key.lower()) + ".json")
        if not os.path.exists(f):
            errors.append(f"7: biome {key} has no vignettes file ({os.path.relpath(f, ROOT)})")
            continue
        v = json.load(open(f))
        mapname = v["map"]
        mj = P("data/maps", mapname, "map.json")
        if not os.path.exists(mj):
            errors.append(f"7: {os.path.basename(f)} names {mapname}, which has no map.json")
            continue
        m = json.load(open(mj))
        w, h, c = gp.cells(m["layout"])
        start = [(wv["x"], wv["y"]) for wv in m.get("warp_events", [])] + sorted(seeds.get(mapname, ()))
        reach = set()
        for s in start:
            if s not in reach:
                reach |= gl.reachable(c, w, h, s, surf=True)
        near = reach | {(x + dx, y + dy) for x, y in reach for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))}
        base = os.path.basename(f)[:-5]
        mons = 0
        for vg in v["vignettes"]:
            if not vg.get("line"):
                errors.append(f"5: {base} {vg['key']} has no line")
            x0, y0, x1, y1 = vg["area"]
            if not any((x, y) in near for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)):
                errors.append(f"6: {base} {vg['key']}: no tile of its area {vg['area']} can be walked up to")
            for mem in vg["members"]:
                sp = mem["species"]
                mons += mem.get("count", 1)
                placed.setdefault(sp, set()).add((base, vg["time"]))
                if sp not in scope:
                    errors.append(f"2: {base} {vg['key']} has {sp}, which isn't in the living dex's scope")
        summary.append(f"{key:<11} {len(v['vignettes']):>3} vignettes, {mons:>3} Pokémon, "
                       f"{len(reach):>5} reachable tiles")

    for sp in sorted(scope - set(placed)):
        errors.append(f"1: {sp} is in no PANGEA vignette")
    for g in groups:
        want = FILES[g["biome"]]
        for mem in g["members"]:
            got = placed.get(mem["species"], set())
            if want not in {b for b, _ in got}:
                errors.append(f"3: group {g['key']}'s {mem['species']} isn't in {want}.json "
                              f"(found in {sorted({b for b, _ in got}) or 'none'})")
            times = {t for _, t in got}
            if (g["time"] == "day" and times == {"night"}) or (g["time"] == "night" and times == {"day"}):
                errors.append(f"4: group {g['key']} is {g['time']}-only but {mem['species']} is out only at {times.pop()}")

    for line in summary:
        print(line)
    print(f"{len(placed)} of {len(scope)} in-scope species in PANGEA; {len(errors)} problem(s)")
    for e in errors:
        print("  " + e)
    sys.exit(1 if errors else 0)


if __name__ == "__main__":
    main()
