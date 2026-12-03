#!/usr/bin/env python3
"""Hoenn & Seek (2.0 part 13a): secret base entrances drawn into Johto/Kanto tilesets.

Reads data/hoenn/base_entrances.json. Emerald's entrance metatiles (the cave indents, the
tree with vines, the shrub) live in Emerald's tilesets, which Johto and Kanto maps don't
load, and HnS's 640-entry primary tilesets are full. So each "host" (a Johto/Kanto
secondary tileset with room) gets two new metatiles appended to it, a closed entrance and
its open state, drawn over one of the host's own metatiles (a tree trunk, a rock face):

  * "kinds" hold the art: 16 rows of 16 characters for the closed and the open metatile.
    '.' keeps the base metatile's pixel; the letters are colour roles, matched against the
    palette of the layer that is painted (the top layer where it is opaque, else the bottom
    one): K darkest, D second darkest, M third darkest, H lightest, G and L the palette
    colours closest to a vine green and a light vine green. A kind can hold several
    "styles" (mockups); "style" picks the one that is built.
  * new 8x8 tiles go into blank tiles of the host's tiles.png that no metatile uses,
    taken from the end of the sheet; the metatile entries pointing at them drop their
    flips (the tile is stored the way it is drawn);
  * attributes: the base metatile's layer type with the kind's behavior
    (MB_SECRET_BASE_SPOT_* closed and *_OPEN, so Secret Power and the entrance script
    accept it).

A secondary can hold several hosts (2.3 P2b): a tree and a rock entrance, or one per
primary it is used with (a host's art keeps the base metatile's primary tiles, so it only
looks right under that primary). They are added one after another.

Metatile IDs are host-local (secondary metatile n is ID 640 + n), so one ID means
different art in different hosts. secret_base.c looks entrances up by ID in one table
(sSecretBaseEntranceMetatiles, closed -> open and open -> closed), so the generator checks
that no closed ID of one host is an open ID of another (or of Emerald's own rows) and pads
a host by one blank metatile when they would clash.

Standalone Hoenn trees (2.3 P2c, Brock: Johto/Kanto tree bases are Hoenn's own base
tree, not one of the region's trees, standing on its own where a base is). A "hoenn_tree"
host has no base metatile: its spots (base_spots.json johto_kanto_spots with this host as
"entrance") are 2x2 trees whose x,y is the bottom-left block. The kind's "tiles" are
Emerald General's tree (canopy 0x1E, trunk 0x26, open trunk 0x36; the right half is the
same tiles mirrored, as in Emerald). Only the tree's own pixels are kept (Emerald's grass
colours 12-15 become transparent) and drawn on the top layer, in the host primary's
palette 0 (index for index Emerald's palette 2, but for "colour_map"), so the tree takes
the region's greens. Each block keeps the bottom layer of the ground it is stamped on
(a spot's "grounds" in base_spots.json when the tree replaces a regional tree, else read
from the layout, or from base_spot_slots.json where a tree already stands; a ground drawn
on its top layer alone moves to the bottom layer), so one
host gets a metatile per (position, ground) its spots need: canopy (normal layer type,
no behavior), bottom-left closed/open (covered, MB_SECRET_BASE_SPOT_TREE_LEFT[_OPEN]: the
entrance, in the entrance table) and bottom-right closed/open (covered, no behavior).
The bottom-right block opens with the entrance: secret_base.c's HoennBaseEntrancePartner
swaps the block right of an entrance using HOENN_SECRET_BASE_TREE_PARTNERS rows
{entrance closed, entrance open, right closed, right open}, so a vine hangs on each side
of the trunk. The four blocks of every spot go to data/hoenn/base_tree_blocks.json for
gen_hoenn_base_spots.py.

Writes include/constants/hoenn_base_entrances.h: METATILE_HOENN_BASE_<HOST>[_OPEN] for the
rock hosts, METATILE_HOENN_TREE_<HOST>_<n>[_OPEN|_RIGHT|_RIGHT_OPEN] for the trees,
HOENN_SECRET_BASE_ENTRANCE_METATILES (rows appended to sSecretBaseEntranceMetatiles) and
HOENN_SECRET_BASE_TREE_PARTNERS.
data/hoenn/base_entrance_slots.json records what was added to each host (metatile count
before, tiles used), so a re-run first takes it back out: re-runs give the same result.
Run tools/hoenn/gen_hoenn_base_spots.py afterwards (spots use these metatiles).
"""
import json, os, re, struct, sys
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
P = lambda *a: os.path.join(ROOT, *a)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import render_layout as R  # tileset sources, palettes, tile sheets

NUM_PRIMARY = 640          # HnS primary tilesets: 640 tiles, 640 metatiles, 7 palettes
NUM_PRIMARY_PALS = 7
MAX_SECONDARY = 1024 - NUM_PRIMARY
EMERALD_ROWS = [(0x026, 0x036), (0x027, 0x037), (0x1A0, 0x1A1), (0x1A8, 0x1A9), (0x1B0, 0x1B1),
                (0x208, 0x210), (0x271, 0x278)]  # sSecretBaseEntranceMetatiles before ours
SLOTS = "data/hoenn/base_entrance_slots.json"
TREE_BLOCKS = "data/hoenn/base_tree_blocks.json"
SPOT_SLOTS = "data/hoenn/base_spot_slots.json"
LAYER_NORMAL, LAYER_COVERED = 0x0000, 0x1000
HEADER = "include/constants/hoenn_base_entrances.h"
VINE, LIGHT_VINE = (72, 136, 56), (136, 192, 88)


def load(path):
    return json.load(open(P(path)))


def behaviors():
    names = re.findall(r"^\s*(MB_\w+),", open(P("include/constants/metatile_behaviors.h")).read(), re.M)
    return {n: i for i, n in enumerate(names)}


def tileset_dir(name):
    return f"data/tilesets/secondary/{name}"


def read_sheet(path):
    im = Image.open(P(path))
    assert im.mode == "P", path
    return im


def sheet_tile(im, i):
    w = im.size[0] // 8
    tx, ty = i % w, i // w
    return [[im.getpixel((tx * 8 + x, ty * 8 + y)) & 15 for x in range(8)] for y in range(8)]


def put_tile(im, i, tile):
    w = im.size[0] // 8
    tx, ty = i % w, i // w
    for y in range(8):
        for x in range(8):
            im.putpixel((tx * 8 + x, ty * 8 + y), tile[y][x])


def roles(pal):
    """Palette index for each colour role (index 0 is transparent and never used)."""
    lum = lambda c: 0.3 * c[0] + 0.59 * c[1] + 0.11 * c[2]
    idx = sorted(range(1, 16), key=lambda i: (lum(pal[i]), i))
    near = lambda rgb: min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(pal[i], rgb)))
    return {"K": idx[0], "D": idx[1], "M": idx[2], "H": idx[-1], "G": near(VINE), "L": near(LIGHT_VINE)}


class Host:
    def __init__(self, h, sets):
        self.name = h["tileset"]
        self.dir = tileset_dir(self.name)
        prim, sec = sets[h["primary"]], sets[h["secondary"]]
        self.prim_tiles = R.read_tiles(prim["tiles"])[:NUM_PRIMARY]
        self.pals = [R.read_pal(f) for f in prim["pals"][:NUM_PRIMARY_PALS]] + \
                    [R.read_pal(f) for f in sec["pals"][NUM_PRIMARY_PALS:]]
        d = open(P(prim["metatiles"]), "rb").read()
        self.prim_mt = list(struct.unpack("<%dH" % (len(d) // 2), d))
        self.prim_attr = open(P(re.sub(r"metatiles\.bin$", "metatile_attributes.bin", prim["metatiles"])), "rb").read()
        self.sheet = read_sheet(f"{self.dir}/tiles.png")
        d = open(P(f"{self.dir}/metatiles.bin"), "rb").read()
        self.mt = list(struct.unpack("<%dH" % (len(d) // 2), d))
        self.attr = bytearray(open(P(f"{self.dir}/metatile_attributes.bin"), "rb").read())

    def undo(self, slot):
        """Take a previous run's metatiles and tiles back out."""
        if not slot:
            return
        n = slot["metatiles_before"]
        self.mt, self.attr = self.mt[:n * 8], self.attr[:n * 2]
        for t in slot["tiles"]:
            put_tile(self.sheet, t, [[0] * 8 for _ in range(8)])

    def count(self):
        return len(self.mt) // 8

    def entries(self, mid):
        return list(self.prim_mt[mid * 8:mid * 8 + 8]) if mid < NUM_PRIMARY else \
               list(self.mt[(mid - NUM_PRIMARY) * 8:(mid - NUM_PRIMARY) * 8 + 8])

    def attr_of(self, mid):
        a = self.prim_attr if mid < NUM_PRIMARY else self.attr
        i = mid if mid < NUM_PRIMARY else mid - NUM_PRIMARY
        return struct.unpack_from("<H", a, i * 2)[0]

    def layer_attr(self, mid):
        a = self.prim_attr if mid < NUM_PRIMARY else self.attr
        i = mid if mid < NUM_PRIMARY else mid - NUM_PRIMARY
        return struct.unpack_from("<H", a, i * 2)[0] & 0xF000

    def tile(self, t):
        return self.prim_tiles[t] if t < NUM_PRIMARY else sheet_tile(self.sheet, t - NUM_PRIMARY)

    def free_tiles(self):
        """Blank sheet tiles no metatile refers to, last first."""
        used = {e & 0x3FF for e in self.mt}
        total = self.sheet.size[0] // 8 * (self.sheet.size[1] // 8)
        return [i for i in range(total - 1, -1, -1)
                if NUM_PRIMARY + i not in used and not any(any(r) for r in sheet_tile(self.sheet, i))]

    def paint(self, base_mid, art, free, used_tiles):
        """The base metatile's 8 entries with the art painted in; new tiles go into free."""
        ents = self.entries(base_mid)
        layers = []  # [layer][quadrant] -> 8x8 pixel rows as drawn (flips applied)
        for e in ents:
            t, hf, vf = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1
            src = self.tile(t)
            layers.append([[src[7 - y if vf else y][7 - x if hf else x] for x in range(8)] for y in range(8)])
        changed = set()
        for y, row in enumerate(art):
            assert len(row) == 16, row
            for x, ch in enumerate(row):
                if ch == ".":
                    continue
                q = (y // 8) * 2 + x // 8
                layer = 1 if layers[4 + q][y % 8][x % 8] else 0
                k = layer * 4 + q
                layers[k][y % 8][x % 8] = roles(self.pals[ents[k] >> 12])[ch]
                changed.add(k)
        for k in sorted(changed):
            t = free.pop(0)
            used_tiles.append(t)
            put_tile(self.sheet, t, layers[k])
            ents[k] = (ents[k] & 0xF000) | (NUM_PRIMARY + t)  # same palette, no flips
        return ents

    def append(self, ents, attr):
        assert self.count() < MAX_SECONDARY, self.name
        self.mt += ents
        self.attr += struct.pack("<H", attr)
        return NUM_PRIMARY + self.count() - 1

    def save(self):
        self.sheet.save(P(f"{self.dir}/tiles.png"))
        open(P(f"{self.dir}/metatiles.bin"), "wb").write(struct.pack("<%dH" % len(self.mt), *self.mt))
        open(P(f"{self.dir}/metatile_attributes.bin"), "wb").write(bytes(self.attr))


def tree_cells(x, y):
    """A tree spot's blocks: top-left, top-right, bottom-left (the entrance), bottom-right."""
    return [(x, y - 1), (x + 1, y - 1), (x, y), (x + 1, y)]


def recorded_blocks():
    """{(layout bin, x, y): block} for every block a spot overwrote (gen_hoenn_base_spots.py
    keeps them), so a tree already stamped there reads as the ground under it."""
    out = {}
    if os.path.exists(P(SPOT_SLOTS)):
        for rec in load(SPOT_SLOTS)["spots"].values():
            for x, y, orig in (rec["cells"] if "cells" in rec else [[rec["x"], rec["y"], rec["orig"]]]):
                out[rec["bin"], x, y] = orig
    return out


def tree_tiles(kind, sets):
    """The tree's 8x8 tiles from Emerald's tileset, grass made transparent: canopy, trunk,
    trunk_open, each 4 tiles in quadrant order (left half; the right half mirrors them)."""
    src = R.read_tiles(sets[kind["source"]]["tiles"])
    cmap = {int(k): v for k, v in kind["colour_map"].items()}
    fix = lambda p: 0 if p == 0 or p >= 12 else cmap.get(p, p)
    return {part: [[[fix(p) for p in row] for row in src[t]] for t in kind["tiles"][part]]
            for part in ("canopy", "trunk", "trunk_open")}


class TreeBuilder:
    """One hoenn_tree host: its tiles once, then a metatile per (position, ground)."""

    def __init__(self, host, kind, sets, mb):
        self.host, self.mb, self.ids = host, mb, {}
        self.behavior = kind["behavior"]
        self.art = tree_tiles(kind, sets)
        self.tile_ids = {}
        self.used = []

    def draw_tiles(self):
        free = self.host.free_tiles()
        for part, tiles in self.art.items():
            self.tile_ids[part] = []
            for t in tiles:
                n = free.pop(0)
                self.used.append(n)
                put_tile(self.host.sheet, n, t)
                self.tile_ids[part].append(NUM_PRIMARY + n)

    def top(self, part, right):
        """Top-layer entries: palette 0, the right half mirrored."""
        t = self.tile_ids[part]
        if right:
            return [t[1] | 0x400, t[0] | 0x400, t[3] | 0x400, t[2] | 0x400]
        return list(t)

    def ents(self, ground, part, right):
        ents = self.host.entries(ground)
        bottom, upper = ents[:4], ents[4:]
        if all(e & 0x3FF == 0 for e in bottom):
            # A tree line's edge pieces (0x22/0x23) are drawn on the top layer
            # alone: under a base tree they move down to the bottom layer.
            bottom, upper = upper, [0] * 4
        assert all(e & 0x3FF == 0 for e in upper), \
            f"{self.host.name}: ground 0x{ground:03X} has a top layer"
        return bottom + self.top(part, right)

    def plain(self, key, ents, attr):
        """A metatile no table refers to (canopy, the right half): shared by key."""
        if key not in self.ids:
            self.ids[key] = self.host.append(ents, attr)
        return self.ids[key]


def ground_at(spot, x, y, recorded, layouts):
    """The block under a tree spot's cell before any spot was stamped there."""
    lay = layouts[load(f"data/maps/{spot['map']}/map.json")["layout"]]
    if (lay["blockdata_filepath"], x, y) in recorded:
        return recorded[lay["blockdata_filepath"], x, y] & 0x3FF
    d = open(P(lay["blockdata_filepath"]), "rb").read()
    return struct.unpack_from("<H", d, (y * lay["width"] + x) * 2)[0] & 0x3FF


# The tip of the next tree down, drawn on the top layer of the row above a tree (HnS's
# General tilesets: tiles 0x06/0x07/0x16/0x17, mirrored on the right half).
TREE_TIP_TILES = {0x06, 0x07, 0x16, 0x17}


def tip_cleared(host, mid, cleared):
    """The block `mid` without the tip of the tree below it (a base tree took that
    tree's place, so the tip would float over its canopy), or None if it has no tip.
    An existing metatile with the same entries is reused; otherwise one is added."""
    ents = host.entries(mid)
    if not any(e & 0x3FF in TREE_TIP_TILES for e in ents[4:]):
        return None
    # The bottom layer still has the dark gap between this tree and the one below
    # (tile 0x1D1 in a 0x14/0x15 block); a tree that ends there has 0x1EB (0x24/0x25).
    # The map comes from the host primary's own 0x14 -> 0x24 and 0x15 -> 0x25 pairs.
    sub = {}
    for a, b in ((0x14, 0x24), (0x15, 0x25)):
        if a < len(host.prim_mt) // 8:
            for x, y in zip(host.entries(a)[:4], host.entries(b)[:4]):
                if x != y:
                    sub[x & 0x3FF] = y & 0x3FF
    new = [(e & ~0x3FF) | sub.get(e & 0x3FF, e & 0x3FF) for e in ents[:4]] + \
          [0 if e & 0x3FF in TREE_TIP_TILES or e & 0x3FF == 0 else e for e in ents[4:]]
    key = tuple(new)
    if key not in cleared:
        same = [i for i in list(range(min(len(host.prim_mt) // 8, NUM_PRIMARY))) + [NUM_PRIMARY + j for j in range(host.count())]
                if tuple(host.entries(i)) == key]
        cleared[key] = same[0] if same else host.append(new, host.attr_of(mid))
    return cleared[key]


def build_tree_host(h, host, kind, sets, mb, spot_cfg, recorded, layouts,
                    closed_ids, open_ids, defines, rows, partner_rows, tree_blocks, new_slots, behind):
    """A hoenn_tree host: the tree's tiles, then each spot's four blocks (see the header)."""
    tb = TreeBuilder(host, kind, sets, mb)
    tb.draw_tiles()
    cleared = {}
    spots = [sp for sp in spot_cfg if sp["entrance"] == h["name"]]
    assert spots, f"{h['name']}: a tree host with no spot"
    entrances, partners = {}, set()
    for sp in spots:
        if "grounds" in sp:
            # The spot replaces a regional tree, so what the base tree stands on
            # isn't in the layout: the spot names it (TL, TR, BL, BR).
            tl, tr, bl, br = [int(g, 16) for g in sp["grounds"]]
        else:
            tl, tr, bl, br = [ground_at(sp, x, y, recorded, layouts) for x, y in tree_cells(sp["x"], sp["y"])]
        ids = [tb.plain(("TL", tl), tb.ents(tl, "canopy", False), LAYER_NORMAL),
               tb.plain(("TR", tr), tb.ents(tr, "canopy", True), LAYER_NORMAL)]
        right = tb.plain(("BR", br), tb.ents(br, "trunk", True), LAYER_COVERED)
        right_open = tb.plain(("BRo", br), tb.ents(br, "trunk_open", True), LAYER_COVERED)
        if bl not in entrances:
            # Entrance IDs are unique across hosts (see "Pad until" below).
            while True:
                c = NUM_PRIMARY + host.count()
                if not any(i in open_ids or i in closed_ids for i in (c, c + 1)):
                    break
                host.append([0] * 8, 0)
            c = host.append(tb.ents(bl, "trunk", False), LAYER_COVERED | mb[tb.behavior])
            o = host.append(tb.ents(bl, "trunk_open", False), LAYER_COVERED | mb[tb.behavior + "_OPEN"])
            closed_ids.add(c)
            open_ids.add(o)
            const = f"METATILE_HOENN_TREE_{h['name']}_{len(entrances)}"
            entrances[bl] = (c, o, const)
            defines.append(f"#define {const:40s} 0x{c:03X}  // {host.name}: Hoenn tree, entrance over 0x{bl:03X}")
            defines.append(f"#define {const + '_OPEN':40s} 0x{o:03X}")
            rows.append(f"    {{.closedMetatileId = {const}, .openMetatileId = {const}_OPEN}}, \\")
        c, o, const = entrances[bl]
        if (bl, br) not in partners:
            partners.add((bl, br))
            partner_rows.append(f"    {{{const}, {const}_OPEN, 0x{right:03X}, 0x{right_open:03X}}}, \\")
        tree_blocks[sp["name"]] = ids + [c, right]
        if "grounds" in sp:
            behind[sp["name"]] = [[xx, sp["y"] - 2, tip_cleared(host, ground_at(sp, xx, sp["y"] - 2, recorded, layouts), cleared)]
                                  for xx in (sp["x"], sp["x"] + 1)]
            behind[sp["name"]] = [c for c in behind[sp["name"]] if c[2] is not None]
        print(f"  {sp['name']}: {' '.join(f'0x{i:03X}' for i in ids + [c, right])} (grounds "
              f"{' '.join(f'0x{g:03X}' for g in (tl, tr, bl, br))})")
    host.save()
    new_slots[host.name]["tiles"] = sorted(new_slots[host.name]["tiles"] + tb.used)
    print(f"{host.name}: Hoenn tree, {len(spots)} spots, {host.count() - new_slots[host.name]['metatiles_before']} metatiles, tiles {sorted(tb.used)}")


def main():
    cfg = load("data/hoenn/base_entrances.json")
    mb = behaviors()
    sets = R.tileset_sources()
    slots = load(SLOTS) if os.path.exists(P(SLOTS)) else {}
    new_slots, rows, defines, partner_rows = {}, [], [], []
    closed_ids = {c for c, _ in EMERALD_ROWS}
    open_ids = {o for _, o in EMERALD_ROWS}

    spot_cfg = load("data/hoenn/base_spots.json")["johto_kanto_spots"]
    recorded = recorded_blocks()
    layouts = {l["id"]: l for l in load("data/layouts/layouts.json")["layouts"] if "id" in l}
    tree_blocks = {}
    behind = {}
    shared = {}  # tileset -> the Host holding its secondary as changed so far
    for h in cfg["hosts"]:
        host = Host(h, sets)
        if host.name in shared:
            # A second host in the same secondary (2.3 P2b: a tree and a rock, or the same
            # secondary under another primary): carry on from the first one's changes.
            prev = shared[host.name]
            host.sheet, host.mt, host.attr = prev.sheet, prev.mt, prev.attr
            before = new_slots[host.name]["metatiles_before"]
        else:
            host.undo(slots.get(host.name))
            before = host.count()
            new_slots[host.name] = {"metatiles_before": before, "tiles": []}
        shared[host.name] = host
        if h["kind"] == "hoenn_tree":
            build_tree_host(h, host, cfg["kinds"]["hoenn_tree"], sets, mb, spot_cfg, recorded, layouts,
                            closed_ids, open_ids, defines, rows, partner_rows, tree_blocks, new_slots, behind)
            continue
        kind = cfg["kinds"][h["kind"]]
        style = kind["styles"][h.get("style", kind["style"])]
        base = int(h["base_metatile"], 0)
        layer = host.layer_attr(base)
        free, used = host.free_tiles(), []
        closed_ents = host.paint(base, style["closed"], free, used)
        open_ents = host.paint(base, style["open"], free, used)
        partners = [int(m, 0) for m in h.get("partners", [])]
        partner_ents = [host.paint(m, style["open_right"], free, used) for m in partners]

        # Pad until this host's pair clashes with no other row (see the header comment).
        # A partner's open ID is kept out of the table's IDs too, so a player facing it
        # can never open or close it as if it were an entrance.
        while True:
            c, o = NUM_PRIMARY + host.count(), NUM_PRIMARY + host.count() + 1
            ids = range(c, c + 2 + len(partners))
            if not any(i in open_ids or i in closed_ids for i in ids):
                break
            host.append([0] * 8, 0)
        c = host.append(closed_ents, layer | mb[kind["behavior"]])
        o = host.append(open_ents, layer | mb[kind["behavior"] + "_OPEN"])
        closed_ids.add(c)
        open_ids.add(o)
        partner_ids = []
        for m, ents in zip(partners, partner_ents):
            po = host.append(ents, host.attr_of(m))
            closed_ids.add(po)
            partner_ids.append((m, po))
        host.save()

        const = f"METATILE_HOENN_BASE_{h['name']}"
        defines.append(f"#define {const:40s} 0x{c:03X}  // {host.name}: {h['kind']} over 0x{base:03X}")
        defines.append(f"#define {const + '_OPEN':40s} 0x{o:03X}")
        rows.append(f"    {{.closedMetatileId = {const}, .openMetatileId = {const}_OPEN}}, \\")
        for n, (m, po) in enumerate(partner_ids):
            pc = f"{const}_PARTNER{n}_OPEN"
            defines.append(f"#define {pc:40s} 0x{po:03X}  // 0x{m:03X}, right of the trunk, opened")
            partner_rows.append(f"    {{{const}, {const}_OPEN, 0x{m:03X}, {pc}}}, \\")
        new_slots[host.name]["tiles"] = sorted(new_slots[host.name]["tiles"] + used)
        print(f"{host.name}: {h['kind']} 0x{c:03X}/0x{o:03X}, tiles {sorted(used)}")

    with open(P(TREE_BLOCKS), "w") as f:
        f.write(json.dumps({"_comment": "Generated by tools/hoenn/gen_hoenn_base_entrances.py: each tree spot's "
                                        "blocks (top-left, top-right, bottom-left = entrance, bottom-right), "
                                        "closed, and 'behind': the blocks above a tree set into a tree line, without the "
                                        "tip of the tree it replaced. Read by gen_hoenn_base_spots.py.",
                            "spots": {k: [f"0x{v:03X}" for v in vs] for k, vs in sorted(tree_blocks.items())},
                            "behind": {k: [[x, y, f"0x{v:03X}"] for x, y, v in vs] for k, vs in sorted(behind.items()) if vs}},
                           indent=2))
        f.write("\n")
    with open(P(SLOTS), "w") as f:
        json.dump(new_slots, f, indent=2)
        f.write("\n")
    with open(P(HEADER), "w") as f:
        f.write("// Generated by tools/hoenn/gen_hoenn_base_entrances.py from data/hoenn/base_entrances.json.\n")
        f.write("// Secret base entrances in Johto/Kanto tilesets (2.0 part 13a). Each ID is local to its\n")
        f.write("// host secondary tileset (named in the comment).\n")
        f.write("#ifndef GUARD_CONSTANTS_HOENN_BASE_ENTRANCES_H\n#define GUARD_CONSTANTS_HOENN_BASE_ENTRANCES_H\n\n")
        f.write("\n".join(defines) + "\n\n")
        f.write("// Rows appended to sSecretBaseEntranceMetatiles (src/secret_base.c).\n")
        f.write("#define HOENN_SECRET_BASE_ENTRANCE_METATILES \\\n" + "\n".join(rows) + "\n\n")
        f.write("// Trees: the block right of the entrance opens and closes with it (2.3 P2c).\n")
        f.write("// {entrance closed, entrance open, partner, partner open}; used by secret_base.c.\n")
        f.write("#define HOENN_SECRET_BASE_TREE_PARTNERS \\\n" + "\n".join(partner_rows) + "\n\n#endif\n")


if __name__ == "__main__":
    main()
