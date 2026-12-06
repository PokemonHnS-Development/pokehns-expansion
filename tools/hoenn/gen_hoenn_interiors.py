#!/usr/bin/env python3
"""Hoenn & Seek 2.3 P4 step 2: the doorless buildings' rooms, built from P3's mockups.

P3's approved mockups (tools/hoenn/p3_mockups/*.py, hoenn-docs/2.3-p3-interiors.md) draw
each room as a grid of cells, and each cell is a stack of (tileset pair, metatile, whole or
top layer only). This tool turns those rooms into real layouts:

  - a cell with one whole metatile becomes that metatile;
  - a cell with pieces stacked on a floor (a table on tatami, a door mat on carpet) becomes a
    new metatile: the floor's metatile with each piece's drawing put on its top layer (the
    piece's top layer, or its bottom layer when it has no top layer), and the last piece's
    attributes (behaviour, layer type). These go into unused slots of the room's secondary
    tileset: slots no layout, metatile label or numeric setmetatile uses, blank ones first.
    data/hoenn/interior_slots.json keeps what each slot held before, so a re-run puts them
    back first and the result never depends on the last run;
  - collision and elevation come from how HnS's own layouts use the metatile (a vote over
    every layout with the same tileset; never used anywhere = blocked); a stacked cell takes its
    piece's vote when the piece is the room's own tileset's (a door mat's edges), and
    blocks when it is primary furniture (tables and plants are walkable elsewhere as parts
    of other pieces);
  - the exit is the cell with a south-arrow warp behaviour (the door mat). A room whose mat
    isn't one (the S.S. Aqua cabin's) gets one: data/hoenn/interiors.json names it;
  - stairs: the mockups stack HnS's own staircases (NewBarkTown_PlayersHouse_1F/2F's) with
    room.py's up_stairs/down_stairs. A stacked primary piece keeps the drawing on both of its
    layers (see the merge below), so the steps come out whole over the room's own wall. The up
    mat is an east-arrow warp (stand on it, press right), the down mat a west-arrow warp.

data/hoenn/interiors.json lists the rooms: {name: the map folder, mockup: the start of the
mockup building's title, floor: which of its floors (0 = 1F), exit: [x, y] (optional),
solid: [[x, y], ...] (optional: cells to block whatever the vote says)}. The
layouts are written to data/layouts/<name>/ and registered in data/layouts/layouts.json as
LAYOUT_<NAME>; the maps themselves come from data/hoenn/buildings.json through
tools/hoenn/gen_hoenn_buildings.py, which runs after this (regen_all.sh). Each room's warp
tiles are printed and written to data/hoenn/interior_warps.json, which gen_hoenn_buildings.py
reads for the entrance and the stairs.
"""
import collections, json, os, re, runpy, struct, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
MOCKUPS = P("tools/hoenn/p3_mockups")

MB_EAST_ARROW_WARP, MB_WEST_ARROW_WARP, MB_SOUTH_ARROW_WARP = 98, 99, 101
FLOOR_ELEVATION = 3
BORDER = 0x0008                       # HnS houses' border: the black primary block
UP_MAT_BELOW = 250                    # the mat's lower edge, the row below it; 228 is the down mat's
WALKABLE_PIECES = {UP_MAT_BELOW, 228} # primary pieces that stay walkable when stacked
# Primary pieces whose drawing is on both layers: HnS's staircases (NewBarkTown_PlayersHouse_1F's
# up stairs and mat, 2F's down stairs). Other primary furniture (tables, counters) has its own
# room's floor on the bottom layer, so only its top layer is stacked.
# Furniture of a room's own secondary that must block wherever it stands, whatever the vote says
# (the vote comes from rooms that use these pieces differently: the theater's audience walks over
# its cushions and its stage table's front row). 2.3 P4 cleanup.
SOLID_PIECES = {
    'gTileset_EcruteakTheater_Hns': {802, 803, 804, 805, 959, 778, 759, 780, 726, 734},
}
TWO_LAYER_PIECES = {235, 236, 243, 244, 251, 252, 242, 250, 218, 219, 220, 226, 227, 228}


def u16(path):
    d = open(path, "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def w16(path, vals):
    open(path, "wb").write(struct.pack("<%dH" % len(vals), *vals))


def load_json(path, default=None):
    return json.load(open(P(path))) if os.path.exists(P(path)) else default


def save_json(path, data):
    with open(P(path), "w") as fh:
        json.dump(data, fh, indent=1)
        fh.write("\n")


# --- the mockups -------------------------------------------------------------------------
def load_mockups():
    """Run the P3 mockup scripts with the sheet drawing switched off, keeping each building."""
    sys.path.insert(0, MOCKUPS)
    import sheet  # noqa: E402
    import styles  # noqa: E402
    capt = []

    class Dummy:
        size = (0, 0)

        def save(self, *a, **k):
            pass

    def building(layout, box, title, purpose, floors, s=2):
        capt.append(dict(map=layout, box=box, title=title, purpose=purpose, floors=floors))
        return Dummy()
    sheet.building = building
    sheet.column = lambda *a, **k: Dummy()
    import PIL.Image
    real_open = PIL.Image.open
    PIL.Image.open = lambda *a, **k: Dummy()     # kanto.py prints the saved sheet's size
    argv, cwd = sys.argv, os.getcwd()
    try:
        for n in ("ecruteak", "kanto", "saffron"):
            sys.argv = ["mockup", os.devnull]
            runpy.run_path(os.path.join(MOCKUPS, n + ".py"), run_name="__main__")
    finally:
        sys.argv = argv
        PIL.Image.open = real_open
        os.chdir(cwd)
    return capt, styles.pair


# --- tilesets ----------------------------------------------------------------------------
SYM_DIRS = {}


def tileset_dir(sym):
    """gTileset_Foo_Hns -> data/tilesets/secondary/foo_hns (from src/data/tilesets/headers.h)."""
    if not SYM_DIRS:
        heads = open(P("src/data/tilesets/headers.h")).read()
        mets = open(P("src/data/tilesets/metatiles.h")).read()
        for m in re.finditer(r"const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};", heads, re.S):
            mt = re.search(r"\.metatiles\s*=\s*(\w+)", m.group(2))
            if not mt:
                continue
            f = re.search(r"%s\[\]\s*=\s*INCBIN_U16\(\"([^\"]+)/metatiles\.bin\"\)" % mt.group(1), mets)
            if f:
                SYM_DIRS[m.group(1)] = f.group(1)
    return P(SYM_DIRS[sym])


class Tileset:
    def __init__(self, sym, primary):
        self.sym, self.first = sym, 0 if primary else 640
        self.dir = tileset_dir(sym)
        self.mts = u16(os.path.join(self.dir, "metatiles.bin"))
        self.attrs = u16(os.path.join(self.dir, "metatile_attributes.bin"))

    def layers(self, m):
        i = m - self.first
        return list(self.mts[i * 8:i * 8 + 8])

    def attr(self, m):
        return self.attrs[m - self.first]

    def save(self):
        w16(os.path.join(self.dir, "metatiles.bin"), self.mts)
        w16(os.path.join(self.dir, "metatile_attributes.bin"), self.attrs)


# --- the vote: collision and elevation per metatile --------------------------------------
def vote_table(layouts, skip):
    votes = collections.defaultdict(collections.Counter)
    for l in layouts:
        if l.get("layout_version") != "hns" or l["id"] in skip or not os.path.exists(P(l["blockdata_filepath"])):
            continue
        for v in u16(P(l["blockdata_filepath"])):
            m = v & 0x3FF
            sym = l["primary_tileset"] if m < 640 else l["secondary_tileset"]
            votes[(sym, m)][(v >> 10) & 3, v >> 12] += 1
    return votes


def main():
    cfg = load_json("data/hoenn/interiors.json")
    rooms_cfg = cfg["rooms"]
    layouts_json = load_json("data/layouts/layouts.json")
    layouts = [l for l in layouts_json["layouts"] if "id" in l]
    ours = {"LAYOUT_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", r["name"]).upper() for r in rooms_cfg}

    # 1. Put back every slot a previous run took.
    slots = load_json("data/hoenn/interior_slots.json", {})
    tilesets = {}

    def ts(sym, primary=False):
        if sym not in tilesets:
            tilesets[sym] = Tileset(sym, primary)
        return tilesets[sym]
    for sym, taken in slots.items():
        t = ts(sym)
        grown = [int(s_, 16) - 640 for s_, old in taken.items() if old.get("grown")]
        for slot, old in taken.items():
            i = int(slot, 16) - 640
            t.mts[i * 8:i * 8 + 8] = old["metatile"]
            t.attrs[i] = old["attr"]
        if grown:                    # slots this tool added past the tileset's end
            del t.attrs[min(grown):]
            del t.mts[min(grown) * 8:]

    votes = vote_table(layouts, ours)
    buildings, pairs = load_mockups()

    p_syms = {}
    for k, (prim, sec) in {
            'PORT': ('gTileset_Johto_General_Hns', 'gTileset_PortIndoor_Hns'),
            'LH': ('gTileset_Johto_Building_Hns', 'gTileset_Lighthouse_Hns'),
            'PH': ('gTileset_Johto_Building_Hns', 'gTileset_PlayersHouse_Hns'),
            'HL': ('gTileset_Johto_Building_Hns', 'gTileset_House_Lab_Hns'),
            'TH': ('gTileset_Johto_Building_Hns', 'gTileset_EcruteakTheater_Hns'),
            'BARN': ('gTileset_Johto_Building_Hns', 'gTileset_Barn_Hns'),
            'SS': ('gTileset_Johto_Building_Hns', 'gTileset_ssaqua_Hns'),
            'DAY': ('gTileset_Johto_Building_Hns', 'gTileset_PokemonDayCare_Hns'),
            'SILPH': ('gTileset_Johto_Building_Hns', 'gTileset_SilphCo_Hns'),
            'CELA': ('gTileset_Johto_Building_Hns', 'gTileset_CeladonApartments_Hns')}.items():
        p_syms[k] = (prim, sec)

    # 2. Free slots per secondary: not in any other layout, no metatile label, no numeric
    #    setmetatile in a map that uses the tileset.
    labels = open(P("include/constants/metatile_labels.h")).read()
    labelled = {int(v, 16) for v in re.findall(r"#define METATILE_\w+\s+0x([0-9A-Fa-f]+)", labels)}

    def free_slots(sym):
        used = set()
        maps_using = set()
        for l in layouts:
            if l["secondary_tileset"] == sym and l["id"] not in ours and os.path.exists(P(l["blockdata_filepath"])):
                used |= {v & 0x3FF for v in u16(P(l["blockdata_filepath"]))}
                maps_using.add(l["id"])
        for d in os.listdir(P("data/maps")):
            mj = P("data/maps", d, "map.json")
            if os.path.exists(mj) and json.load(open(mj)).get("layout") in maps_using and os.path.exists(P("data/maps", d, "scripts.inc")):
                for v in re.findall(r"setmetatile [^,]+,[^,]+,\s*(0x[0-9A-Fa-f]+|\d+)", open(P("data/maps", d, "scripts.inc")).read()):
                    used.add(int(v, 0))
        t = ts(sym)
        n = len(t.attrs)
        cand = [640 + i for i in range(n) if 640 + i not in used]
        # Labels are global names; keep any slot whose value a label of this tileset names.
        stem = re.sub(r"^gTileset_|_Hns$", "", sym)
        mine = {int(v, 16) for v in re.findall(r"#define METATILE_%s\w*\s+0x([0-9A-Fa-f]+)" % re.escape(stem), labels, re.I)}
        cand = [m for m in cand if m not in mine]
        blank = [m for m in cand if not any(t.layers(m))]
        rest = [m for m in cand if any(t.layers(m))]
        return blank + rest + list(range(640 + n, 1024))   # then grow the tileset

    free = {}
    new_slots = collections.defaultdict(dict)
    made = {}       # (sym, tuple(layers), attr) -> slot

    def composite(sym, layers8, attr):
        key = (sym, tuple(layers8), attr)
        if key in made:
            return made[key]
        t = ts(sym)
        # An existing metatile that is exactly this? Use it.
        for i in range(len(t.attrs)):
            if t.mts[i * 8:i * 8 + 8] == list(layers8) and t.attrs[i] == attr and (640 + i) not in {int(s, 16) for s in new_slots[sym]}:
                made[key] = 640 + i
                return 640 + i
        if sym not in free:
            free[sym] = free_slots(sym)
        if not free[sym]:
            sys.exit("%s has no free metatile slot left" % sym)
        slot = free[sym].pop(0)
        i = slot - 640
        if i >= len(t.attrs):          # past the end: grow (fill the gap with blanks)
            while len(t.attrs) <= i:
                t.attrs.append(0)
                t.mts += [0] * 8
            old = {"metatile": [0] * 8, "attr": 0, "grown": True}
        else:
            old = {"metatile": t.mts[i * 8:i * 8 + 8], "attr": t.attrs[i]}
        new_slots[sym]["0x%03x" % slot] = old
        t.mts[i * 8:i * 8 + 8] = list(layers8)
        t.attrs[i] = attr
        made[key] = slot
        return slot

    warps_out = {}
    for rc in rooms_cfg:
        b = next((b for b in buildings if b["title"].startswith(rc["mockup"])), None)
        if b is None:
            sys.exit("%s: no mockup titled %r" % (rc["name"], rc["mockup"]))
        fname, room = b["floors"][rc.get("floor", 0)]
        keys = collections.Counter(k for row in room.c for cell in row for (k, m, md) in cell if m >= 640)
        if not keys:    # a room drawn only with primary pieces (a wood-floor house): its cells' own pair
            keys = collections.Counter(cell[0][0] for row in room.c for cell in row if cell)
        key = rc.get("key") or keys.most_common(1)[0][0]
        prim, sec = p_syms[key]
        P_ts, S_ts = ts(prim, True), ts(sec)

        def look(k, m):
            """Tileset object, layers and attribute of a piece."""
            kp, ks = p_syms[k]
            if m < 640:
                if kp != prim:
                    sys.exit("%s: piece %d is from %s's primary" % (rc["name"], m, k))
                t = P_ts
            else:
                if ks != sec:
                    sys.exit("%s: piece %d at a cell is from %s, not %s" % (rc["name"], m, ks, sec))
                t = S_ts
            return t, t.layers(m), t.attr(m)

        def vote(m):
            c = votes.get((prim if m < 640 else sec, m))
            return c.most_common(1)[0][0] if c else None

        cells = [[list(c) for c in row] for row in room.c]
        marks = list(room.marks)
        # Stairs are stacked in the mockup itself (room.py's up_stairs/down_stairs, HnS's
        # NewBarkTown_PlayersHouse staircases); their mats' behaviours give the warps below.
        blocks = []
        warp_tiles = []
        for y, row in enumerate(cells):
            for x, cell in enumerate(row):
                if not cell:
                    blocks.append(BORDER | (1 << 10))
                    continue
                k0, m0, _ = cell[0]
                t0, l0, a0 = look(k0, m0)
                tops = cell[1:]
                if not tops:
                    mt, attr, cv = m0, a0, vote(m0)
                else:
                    entries = list(l0)
                    attr, cv = a0, vote(m0)
                    for (k, m, md) in tops:
                        _, lp, ap = look(k, m)
                        if m in TWO_LAYER_PIECES:
                            # HnS's staircases draw on both layers: their primary
                            # bottom-layer tiles are steps; the rest is the players' house wall,
                            # which would be garbage here. Where only one layer draws, it goes on
                            # top so the room's floor shows through; where both do, the
                            # bottom one replaces the room's floor in that quarter.
                            for i in range(4):
                                pb = lp[i] if 0 < (lp[i] & 0x3FF) < 0x200 else 0
                                pt = lp[4 + i] if lp[4 + i] & 0x3FF else 0
                                if pb and pt:
                                    entries[i], entries[4 + i] = pb, pt
                                elif pb or pt:
                                    entries[4 + i] = pb or pt
                        else:
                            piece = lp[4:8] if any(e & 0x3FF for e in lp[4:8]) else lp[0:4]
                            for i in range(4):
                                if piece[i] & 0x3FF:
                                    entries[4 + i] = piece[i]
                        if (ap & 0xFF) or not (attr & 0xFF):
                            attr = ap
                        # Primary furniture on a floor blocks; a piece of the room's own
                        # tileset (a door mat's edge) keeps how its tileset uses it.
                        cv = (vote(m) or (1, 0)) if m >= 640 else (0, FLOOR_ELEVATION) if m in WALKABLE_PIECES else (1, 0)
                    mt = None
                    sym = sec
                    mt = composite(sym, entries, attr)
                beh = attr & 0xFF
                if [x, y] == rc.get("exit") and beh != MB_SOUTH_ARROW_WARP:
                    attr = (attr & ~0xFF) | MB_SOUTH_ARROW_WARP
                    lay = (look(k0, m0)[1] if not tops else entries)
                    mt = composite(sec, lay, attr)
                    beh = MB_SOUTH_ARROW_WARP
                if beh in (MB_SOUTH_ARROW_WARP, MB_EAST_ARROW_WARP, MB_WEST_ARROW_WARP):
                    cv = (0, FLOOR_ELEVATION)
                    warp_tiles.append((beh, x, y))
                if cv is None:
                    cv = (1, 0)
                if [x, y] in rc.get("solid", []):  # a wall piece its tileset uses as floor
                    cv = (1, 0)
                if any(m in SOLID_PIECES.get(sec, ()) for (_, m, _) in cell):
                    cv = (1, 0)
                blocks.append(mt | (cv[0] << 10) | (cv[1] << 12))
        exits = [(x, y) for (b_, x, y) in warp_tiles if b_ == MB_SOUTH_ARROW_WARP]
        if len(exits) != 1 and rc.get("floor", 0) == 0:
            sys.exit("%s: %d exit mats %s (set \"exit\")" % (rc["name"], len(exits), exits))
        ups = [(x, y) for (b_, x, y) in warp_tiles if b_ == MB_EAST_ARROW_WARP]
        downs = [(x, y) for (b_, x, y) in warp_tiles if b_ == MB_WEST_ARROW_WARP]
        warps_out[rc["name"]] = {"exit": list(exits[0]) if exits else None,
                                 "up": list(ups[0]) if ups else None,
                                 "down": list(downs[0]) if downs else None,
                                 "marks": [[mx, my, label] for (mx, my, label, col) in marks if label not in ("to 2F", "to 1F")]}

        # 3. The layout.
        name = rc["name"]
        lid = "LAYOUT_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()
        os.makedirs(P("data/layouts", name), exist_ok=True)
        w16(P("data/layouts", name, "map.bin"), blocks)
        w16(P("data/layouts", name, "border.bin"), [BORDER] * 4)
        entry = {"id": lid, "name": name + "_Layout", "width": room.w, "height": room.h,
                 "primary_tileset": prim, "secondary_tileset": sec,
                 "border_filepath": "data/layouts/%s/border.bin" % name,
                 "blockdata_filepath": "data/layouts/%s/map.bin" % name,
                 "game_version": "hns", "layout_version": "hns"}
        old = next((i for i, l in enumerate(layouts_json["layouts"]) if l.get("id") == lid), None)
        if old is None:
            layouts_json["layouts"].append(entry)
        else:
            layouts_json["layouts"][old] = entry
        print("%-40s %2dx%-2d %-32s exit %s up %s down %s" % (name, room.w, room.h, sec, warps_out[name]["exit"],
                                                            warps_out[name]["up"], warps_out[name]["down"]))

    for t in tilesets.values():
        if t.first:
            t.save()
    open(P("data/layouts/layouts.json"), "w").write(json.dumps(layouts_json, indent=2) + "\n")
    save_json("data/hoenn/interior_slots.json", {k: dict(sorted(v.items())) for k, v in sorted(new_slots.items())})
    save_json("data/hoenn/interior_warps.json", warps_out)
    print("%d rooms, %d new metatiles (%s)" % (len(rooms_cfg), sum(len(v) for v in new_slots.values()),
                                               ", ".join("%s %d" % (k.replace("gTileset_", ""), len(v)) for k, v in sorted(new_slots.items()))))


if __name__ == "__main__":
    main()
