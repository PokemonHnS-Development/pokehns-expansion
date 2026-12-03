#!/usr/bin/env python3
"""Hoenn & Seek 2.3 (P4 step 1): list the buildings that don't open.

2.0's find_fake_doors.py found door metatiles without a warp. Some HnS buildings
have no door tile in the first place: a house front of plain wall. This survey
finds them by learning what a building looks like from the buildings that do
have doors:

1. Learn. On every outdoor HnS map, take each door tile or warp on a blocked
   wall and look at the box around it (3 columns each side, 5 rows up). Every
   blocked metatile in that box gets a "near a door" vote for its tileset pair.
   A metatile is a BUILDING metatile when at least half of its uses on maps
   with that tileset pair are near a door, and it's used near doors at least
   twice (trees and rocks by a door are used everywhere else too, so they fail).
2. Find. On each map, building metatiles are joined into 4-connected groups.
   A group of 6 or more tiles with no warp on or next to it doesn't open. It's a
   "fake door" if a door tile is drawn there (2.0 part 8a's kind; parts 8b-11
   opened 16 of them), "no door, sign" if a sign is next to it (it may read
   "locked"), and "no door" otherwise: nothing drawn at all. The door may be
   under a roof group (DOOR_BELOW rows), and a route gate is entered from its
   side or top, so a warp into a *GATE* map up to BELOW rows and SIDE columns
   around the group counts too. Groups cut by the map edge (a gate whose
   doors are on the next map) are left out.

Each hit has its bounding box and the tile below its bottom row, where a door
would go. False hits happen (a fence or wall made of house pieces); the report
lists them all and the P4 plan picks the real buildings by eye
(`--render DIR` draws a crop of each).

Usage: tools/hoenn/find_doorless_buildings.py [--json OUT] [--render DIR]
"""
import json, os, struct, sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from find_fake_doors import P, OUTDOOR, DOORS, attributes, layouts  # noqa: E402

BOX_X, BOX_UP = 3, 5     # the box around a door that counts as "its building"
MIN_NEAR, MIN_SHARE = 1, 0.3
MIN_SIZE = 6
MIN_SEEDS = 3
DOOR_BELOW = 2     # rows under a roof group where its door may be
BELOW, SIDE = 4, 3  # around a route gate, where a GATE warp counts


def read_blocks(layout):
    data = open(P(layout["blockdata_filepath"]), "rb").read()
    w = layout["width"]
    vals = struct.unpack("<%dH" % (len(data) // 2), data)
    return w, len(vals) // w, vals


def behavior(layout, mt):
    prim, sec = attributes(layout["primary_tileset"]), attributes(layout["secondary_tileset"])
    nprim = 640 if layout.get("layout_version") == "hns" else 512
    if mt < nprim:
        return prim[mt] & 0xFF if mt < len(prim) else 0
    return sec[mt - nprim] & 0xFF if mt - nprim < len(sec) else 0


def outdoor_maps():
    lays = layouts()
    for name in sorted(os.listdir(P("data/maps"))):
        path = P("data/maps", name, "map.json")
        if not os.path.exists(path):
            continue
        m = json.load(open(path))
        if m.get("game_version") != "hns" or m.get("map_type") not in OUTDOOR or m["layout"] not in lays:
            continue
        yield name, m, lays[m["layout"]]


def entrances(m, layout, w, h, vals):
    """(warps, door tiles): where buildings are entered, and drawn doors."""
    warps = {(e["x"], e["y"]): "GATE" in e["dest_map"] for e in m.get("warp_events") or []}
    doors = {(i % w, i // w) for i, v in enumerate(vals) if behavior(layout, v & 0x3FF) in DOORS}
    return {k: g for k, g in warps.items() if 0 <= k[0] < w and 0 <= k[1] < h}, doors


def learn(maps):
    near, total = defaultdict(int), defaultdict(int)
    for name, m, layout, w, h, vals, (warps, doors) in maps:
        pair = (layout["primary_tileset"], layout["secondary_tileset"])
        boxed = set()
        for ex, ey in set(warps) | doors:
            for y in range(max(0, ey - BOX_UP), ey + 1):
                for x in range(max(0, ex - BOX_X), min(w, ex + BOX_X + 1)):
                    boxed.add((x, y))
        for i, v in enumerate(vals):
            if (v >> 10) & 3 == 0:
                continue
            key = pair + (v & 0x3FF,)
            total[key] += 1
            if (i % w, i // w) in boxed:
                near[key] += 1
    return {k for k in near if near[k] >= MIN_NEAR and near[k] >= MIN_SHARE * total[k]}


def find(maps, building):
    found = []
    for name, m, layout, w, h, vals, (warps, doors) in maps:
        pair = (layout["primary_tileset"], layout["secondary_tileset"])
        signs = {(b["x"], b["y"]) for b in m.get("bg_events") or []}
        nprim = 640 if layout.get("layout_version") == "hns" else 512
        # a group grows through every blocked tile of the town's own (secondary)
        # tileset, so a house whose pieces are rare still joins up; it counts as
        # a building only if MIN_SEEDS of its tiles are learned building pieces
        seeds = {(i % w, i // w) for i, v in enumerate(vals)
                 if (v >> 10) & 3 and pair + (v & 0x3FF,) in building}
        cells = seeds | {(i % w, i // w) for i, v in enumerate(vals)
                         if (v >> 10) & 3 and (v & 0x3FF) >= nprim}
        seen = set()
        for start in sorted(cells, key=lambda c: (c[1], c[0])):
            if start in seen:
                continue
            group, todo = [], [start]
            seen.add(start)
            while todo:
                x, y = todo.pop()
                group.append((x, y))
                for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if n in cells and n not in seen:
                        seen.add(n)
                        todo.append(n)
            if len(group) < MIN_SIZE or len(seeds.intersection(group)) < MIN_SEEDS:
                continue
            xs, ys = [c[0] for c in group], [c[1] for c in group]
            x0, x1, y0, y1 = min(xs), max(xs), min(ys), max(ys)
            # a roof can be its own group, with the wall and door below it, so a
            # door in the columns under the group (up to DOOR_BELOW rows) counts too
            ring = {(x + dx, y + dy) for x, y in group for dx in (-1, 0, 1) for dy in (-1, 0, 1)}
            ring |= {(x, y) for x in range(x0, x1 + 1) for y in range(y1, y1 + DOOR_BELOW + 1)}
            # route gates are entered from the side or the top, further out
            gate = {(x, y) for x in range(x0 - SIDE, x1 + SIDE + 1) for y in range(y0 - BELOW, y1 + BELOW + 1)}
            if x0 == 0 or y0 == 0 or x1 == w - 1 or y1 == h - 1:
                continue  # cut by the map edge: a gate whose door is on the next map
            if ring & set(warps) or any(warps[k] for k in gate & set(warps)):
                continue  # it opens
            if ring & doors:
                kind = "fake door"  # a door is drawn, but nothing warps from it
            elif ring & signs:
                kind = "no door, sign"  # a sign next to it may read "locked"
            else:
                kind = "no door"
            # only fronts you can walk up to: an unblocked tile below the bottom row
            front = [(x, y1 + 1) for x in range(x0, x1 + 1) if (x, y1) in group and y1 + 1 < h
                     and not (vals[(y1 + 1) * w + x] >> 10) & 3]
            found.append({"map": name, "x": x0, "y": y0, "w": x1 - x0 + 1, "h": y1 - y0 + 1,
                          "tiles": len(group), "kind": kind, "front": front[len(front) // 2] if front else None})
    return found


def render(found, out_dir):
    import render_layout
    os.makedirs(out_dir, exist_ok=True)
    cache = {}
    for i, f in enumerate(found):
        m = json.load(open(P("data/maps", f["map"], "map.json")))
        if m["layout"] not in cache:
            cache[m["layout"]] = render_layout.render_image(m["layout"])
        img = cache[m["layout"]]
        box = (max(0, (f["x"] - 3) * 16), max(0, (f["y"] - 3) * 16),
               min(img.width, (f["x"] + f["w"] + 3) * 16), min(img.height, (f["y"] + f["h"] + 3) * 16))
        img.crop(box).save(os.path.join(out_dir, "%02d_%s_%d_%d.png" % (i, f["map"], f["x"], f["y"])))


def main():
    maps = []
    for name, m, layout in outdoor_maps():
        w, h, vals = read_blocks(layout)
        maps.append((name, m, layout, w, h, vals, entrances(m, layout, w, h, vals)))
    found = find(maps, learn(maps))
    for f in found:
        print("%-30s %3d,%-3d %2dx%-2d %3d tiles  %-13s front %s" % (f["map"], f["x"], f["y"], f["w"], f["h"],
                                                                     f["tiles"], f["kind"], f["front"]))
    for k in ("fake door", "no door, sign", "no door"):
        print("%d %s" % (sum(f["kind"] == k for f in found), k))
    if "--json" in sys.argv:
        json.dump(found, open(sys.argv[sys.argv.index("--json") + 1], "w"), indent=1)
    if "--render" in sys.argv:
        render(found, sys.argv[sys.argv.index("--render") + 1])


if __name__ == "__main__":
    main()
