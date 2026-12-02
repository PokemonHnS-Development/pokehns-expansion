#!/usr/bin/env python3
"""Hoenn & Seek 2.2-24: grow a Pangea biome map to a bigger size.

    tools/hoenn/grow_pangea_map.py BIOME WIDTH HEIGHT

Why: a screen holds about one group of Pokémon (2.2-03's 640 sprite tiles), so
groups sit on spots no screen sees two of, one day group and one night group a
spot. Bryan chose (Dec 1) to give the crowded biomes bigger maps rather than
have groups take turns by day; tools/hoenn/gen_pangea_vignette_layout.py says
when a map is short of spots.

What it does:
  - resamples the biome's mockup sketch (data/hoenn/pangea/mockups/<biome>.json)
    onto the bigger grid: each new cell takes the old cell under its centre, so
    every feature keeps its shape and place, only roomier (nearest neighbour
    keeps paths connected: neighbouring new cells come from the same or
    neighbouring old ones);
  - sets the layout's size in data/layouts/layouts.json;
  - moves the map's warps, fixed objects, signs and hand-made triggers to the
    matching tiles (join triggers are left alone: re-run gen_pangea_joins.py);
  - lists the composed map's ops and the script lines with coordinates, which
    need a look by hand (they point at single blocks).

Then: gen_pangea_mockups.py BIOME, gen_hoenn_composed_maps.py, gen_pangea_joins.py,
gen_hoenn_pangea.py (or tools/hoenn/regen_all.sh), and look at the map at 2x.

The engine's size rule: (WIDTH + 15) * (HEIGHT + 14) <= 10240 (the map grid
VMap, MAX_MAP_DATA_SIZE). A sketch cell is `coarse` blocks, so the size must
be a multiple of it.
"""
import json, os, re, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
MAPS = {"EDGE": "Pangea_Edge_hoenn", "FOREST": "Pangea_Forest_hoenn", "RIVERLANDS": "Pangea_Riverlands_hoenn",
        "SHORE": "Pangea_Shore_hoenn", "DEEP": "Pangea_Deep_hoenn", "CAVERNS": "Pangea_Caverns_hoenn",
        "HIGHLANDS": "Pangea_Highlands_hoenn", "DUNES": "Pangea_Dunes_hoenn", "EMBER": "Pangea_Ember_hoenn",
        "FROST": "Pangea_Frost_hoenn", "RUINS": "Pangea_Ruins_hoenn", "HEART": "Pangea_Heart_hoenn"}
JOIN_SCRIPT = "PangeaJoin_"


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    biome, W, H = sys.argv[1].upper(), int(sys.argv[2]), int(sys.argv[3])
    if (W + 15) * (H + 14) > 10240:
        sys.exit(f"{W}x{H} is too big: ({W} + 15) * ({H} + 14) = {(W + 15) * (H + 14)} > 10240")
    name = MAPS[biome]
    spath = P("data/hoenn/pangea/mockups", biome.lower() + ".json")
    spec = json.load(open(spath))
    coarse = spec.get("coarse", 1)
    cw, ch = (coarse, coarse) if isinstance(coarse, int) else coarse
    if W % cw or H % ch:
        sys.exit(f"{biome}: the size must be a multiple of the sketch's cell ({cw}x{ch})")
    rows = spec["rows"]
    ow, oh = len(rows[0]) * cw, len(rows) * ch
    nw, nh = W // cw, H // ch
    spec["rows"] = ["".join(rows[(j * 2 + 1) * len(rows) // (nh * 2)][(i * 2 + 1) * len(rows[0]) // (nw * 2)]
                            for i in range(nw)) for j in range(nh)]
    if "detail" in spec:
        sys.exit(f"{biome}: its sketch has full-size detail rows; grow those by hand")
    json.dump(spec, open(spath, "w"), indent=1, ensure_ascii=False)
    open(spath, "a").write("\n")

    def sx(x):
        return min(W - 1, (2 * int(x) + 1) * W // (2 * ow))

    def sy(y):
        return min(H - 1, (2 * int(y) + 1) * H // (2 * oh))

    lpath = P("data/layouts/layouts.json")
    lay = json.load(open(lpath))
    mpath = P("data/maps", name, "map.json")
    m = json.load(open(mpath))
    for l in lay["layouts"]:
        if l.get("id") == m["layout"]:
            l["width"], l["height"] = W, H
    json.dump(lay, open(lpath, "w"), indent=2, ensure_ascii=False)
    open(lpath, "a").write("\n")
    moved = []
    for kind in ("warp_events", "object_events", "bg_events", "coord_events"):
        for e in m.get(kind) or []:
            if "x" not in e or str(e.get("script", "")).startswith(JOIN_SCRIPT):
                continue
            if e.get("script") == "HoennSeek_EventScript_PangeaSlot":
                continue
            old = (e["x"], e["y"])
            e["x"], e["y"] = sx(e["x"]), sy(e["y"])
            moved.append(f"  {kind[:-7]} {e.get('local_id', e.get('script', e.get('dest_map', '')))}: {old} -> ({e['x']}, {e['y']})")
    json.dump(m, open(mpath, "w"), indent=2, ensure_ascii=False)
    open(mpath, "a").write("\n")
    print(f"{biome}: {ow}x{oh} -> {W}x{H}")
    print("\n".join(moved))
    comp = json.load(open(P("data/hoenn/composed_maps.json")))

    def walk(x):
        if isinstance(x, dict):
            if x.get("layout") == m["layout"] and "base" in x:
                for op in x.get("ops", []):
                    print("  composed op to redo by hand:", json.dumps(op)[:160])
                for k in ("clear_collision",):
                    if k in x:
                        print(f"  composed {k} to redo by hand: {x[k]}")
                return
            for v in x.values():
                walk(v)
        elif isinstance(x, list):
            for v in x:
                walk(v)
    walk(comp)
    sc = P("data/maps", name, "scripts.inc")
    if os.path.exists(sc):
        for i, line in enumerate(open(sc), 1):
            if re.search(r"\b(setobjectxyperm|setobjectxy|warp\w*|setmetatile|getplayerxy|setvar VAR_0x800[89])\b", line):
                print(f"  {os.path.relpath(sc, ROOT)}:{i}: {line.strip()}")
    print(f"  (scale: x' = (2x + 1) * {W} // {2 * ow}, y' = (2y + 1) * {H} // {2 * oh})")


if __name__ == "__main__":
    main()
