#!/usr/bin/env python3
"""Hoenn & Seek 2.2-05: paint Pangea's biome mockups from terrain sketches.

    gen_pangea_mockups.py [BIOME ...] [--scale 1] [--explain BIOME X Y]

Each biome is a file in data/hoenn/pangea/mockups/<biome>.json:

    {"source": ["LAYOUT_ROUTE46_HNS", ...],   layouts sharing one primary +
                                               secondary tileset pair
     "marks":  {"T": [0x1a0, ...]},           optional: metatile IDs that get
                                               their own class (trees vs rock)
     "blocked_as": {"M": "C"},                optional: a marked block with
                                               collision takes the other class
     "rest":   "o",                           optional: the class of walkable
                                               blocks no mark lists
     "rows":   ["TTTT..,,~~", ...],            the sketch, one char per block
     "coarse": 2,                             optional: each char is 2x2 blocks
                                               ([3, 2]: 3 wide, 2 tall)
     "periods": {"T": [3, 2]},                optional: a class's pattern size
     "anchors": {"T": "0x290"},               optional: the metatile at the
                                               pattern's (0, 0) (its top left)
     "phase_tiles": {"T": {"0x014": [0, 0]}}, optional: for patterns with no
                                               map-wide grid, a source cell's
                                               phase comes from the nearest
                                               listed metatile (Route 50's pines)
     "detail": ["   v  ", ...],              optional: full-size rows drawn
                                               over it (space = keep)
     "pairs": [["0x022", "0x023"], ...]}     optional: two-wide pieces (Route
                                               50's pine edges): after painting,
                                               the left one goes on even x and
                                               the right one on odd x

Every block of the sketch is a terrain class. Source blocks get a class too:
a `marks` entry first, else from the metatile's behaviour and the block's
collision (CLASSES below). The painter then picks, for each sketch cell, the
source block of the same class whose 3x3 neighbourhood of classes matches the
sketch best (orthogonal neighbours count 2, diagonals 1), with a vote among
the best ones: the metatile seen most often in that neighbourhood wins. That
is how 22r-b's clifftop and 32's lagoon were drawn (by a scratch matcher);
here it is one tool, so 2.2-12..23 turn the approved sketches into maps with
the same picks.

Patterned classes (trees on a 2x2 grid, the meadow's grass checker) also
match the cell's position in the pattern: for each source layout and class
the tool finds the 2x2 phase under which that class's metatiles repeat most
cleanly, and a sketch cell only takes source blocks of the same phase
(sketches are anchored at (0,0), like composed_maps.json's grid op).

Writes hoenn-docs/2.2-mockups/<biome>.png (2x, for Bryan) and
data/hoenn/pangea/mockups/<biome>.bin (the blocks, u16 each, collision and
elevation kept from the source block) that the map parts start from.
"""
import argparse, collections, glob, json, os, re, struct, sys
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import render_layout as rl

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
SPEC_DIR = P("data/hoenn/pangea/mockups")
OUT_DIR = P("hoenn-docs/2.2-mockups")

# Behaviour -> class. Anything else: '#' if the block has collision, '.' if not.
BEHAVIOUR_CLASSES = {
    "~": ["MB_POND_WATER", "MB_DEEP_WATER", "MB_OCEAN_WATER", "MB_INTERIOR_DEEP_WATER", "MB_SOOTOPOLIS_DEEP_WATER",
          "MB_FAST_WATER", "MB_NO_SURFACING", "MB_SEAWEED", "MB_SEAWEED_NO_SURFACING",
          "MB_EASTWARD_CURRENT", "MB_WESTWARD_CURRENT", "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT"],
    "W": ["MB_WATERFALL"],
    ",": ["MB_TALL_GRASS", "MB_LONG_GRASS", "MB_ASHGRASS", "MB_LONG_GRASS_SOUTH_EDGE"],
    "s": ["MB_SAND", "MB_DEEP_SAND", "MB_FOOTPRINTS"],
    "_": ["MB_SHALLOW_WATER", "MB_PUDDLE"],
    "i": ["MB_ICE", "MB_THIN_ICE", "MB_CRACKED_ICE"],
    "v": ["MB_JUMP_SOUTH"], ">": ["MB_JUMP_EAST"], "<": ["MB_JUMP_WEST"], "^": ["MB_JUMP_NORTH"],
}
ORTHO = [(0, -1), (-1, 0), (1, 0), (0, 1)]
DIAG = [(-1, -1), (1, -1), (-1, 1), (1, 1)]


def behaviour_ids():
    """MB_ name -> value, from the enum (one name per line, in order)."""
    out, n = {}, 0
    for line in open(P("include/constants/metatile_behaviors.h")):
        m = re.match(r"\s*(MB_\w+)\s*(?:=\s*(\w+))?\s*,", line)
        if m:
            if m.group(2):
                n = int(m.group(2), 0)
            out[m.group(1)] = n
            n += 1
    return out


def layout_row(layout_id):
    return next(l for l in json.load(open(P("data/layouts/layouts.json")))["layouts"] if l.get("id") == layout_id)


def source_blockdata(row):
    """A source layout's blocks as the Pangea maps were drawn from them (Dec 4 2026).

    The mockups vote on blocks seen in their source layouts, so any later edit
    to a source (2.3 P2 put secret-base trees into Ilex Forest, Routes 42/43
    and Lake of Rage) would re-vote cells of the finished, hand-checked Pangea
    maps. data/hoenn/pangea/mockups/sources/<LAYOUT_ID>.bin pins each source as
    it was on `hoenn-2.2` when the maps were drawn; the live layout is only
    read for a source with no snapshot (a new biome's)."""
    snap = os.path.join(SPEC_DIR, "sources", row["id"] + ".bin")
    return open(snap if os.path.exists(snap) else P(row["blockdata_filepath"]), "rb").read()


def attributes(tileset):
    """Behaviour of each metatile of a tileset (u16 attributes, behaviour in the low byte)."""
    text = open(P("src/data/tilesets/metatiles.h")).read() + open(P("src/data/tilesets/headers.h")).read()
    for f in glob.glob(P("src/data/tilesets/hoenn_*.h")):
        text += open(f).read()
    body = re.search(r"const struct Tileset %s\s*=\s*\{(.*?)\};" % tileset, text, re.S).group(1)
    name = re.search(r"\.metatileAttributes\s*=\s*(\w+)", body).group(1)
    path = re.search(r"%s\[\]\s*=\s*INCBIN_U16\(\"([^\"]+)\"\)" % name, text).group(1)
    d = open(P(path), "rb").read()
    return [a & 0xFF for a in struct.unpack("<%dH" % (len(d) // 2), d)]


class Source:
    """The source layouts of one biome: their blocks, classes and pattern phases."""

    def __init__(self, layout_ids, marks, rest=None, periods=None, anchors=None, blocked_as=None, phase_tiles=None):
        rows = [layout_row(i) for i in layout_ids]
        pair = {(r["primary_tileset"], r["secondary_tileset"]) for r in rows}
        if len(pair) != 1:
            sys.exit("mockups: source layouts must share one tileset pair, got %s" % sorted(pair))
        self.layout = layout_ids[0]
        self.layout_ids = list(layout_ids)
        prim, sec = rows[0]["primary_tileset"], rows[0]["secondary_tileset"]
        self.nprim = 512 if rows[0].get("layout_version") == "emerald" else 640
        self.beh = attributes(prim)[:self.nprim]
        self.beh += [0] * (self.nprim - len(self.beh)) + attributes(sec)
        names = behaviour_ids()
        self.beh_class = {}
        for c, mbs in BEHAVIOUR_CLASSES.items():
            for mb in mbs:
                if mb in names:
                    self.beh_class[names[mb]] = c
        self.rest = rest
        self.periods = {k: tuple(v) for k, v in (periods or {}).items()}
        self.blocked_as = blocked_as or {}
        self.anchors = {k: int(v, 16) for k, v in (anchors or {}).items()}
        # "phase_tiles": {class: {metatile: [px, py]}} for patterns with no
        # map-wide grid (Route 50's pines are stacked in columns that start on
        # any row): a cell's phase comes from the nearest listed metatile
        self.phase_tiles = {k: {int(m, 16): tuple(v) for m, v in t.items()} for k, t in (phase_tiles or {}).items()}
        self.marks = {}
        for c, ids in marks.items():
            for i in ids:
                self.marks[int(i, 16) if isinstance(i, str) else i] = c
        self.maps = []  # (width, height, blocks, classes)
        for r in rows:
            d = source_blockdata(r)
            b = struct.unpack("<%dH" % (len(d) // 2), d)
            w, h = r["width"], r["height"]
            self.maps.append((w, h, b, [self.cls(v) for v in b]))
        self.phase = self._phases()
        self._index()

    def period(self, k):
        return self.periods.get(k, (2, 2))

    def cls(self, block):
        mid = block & 0x3FF
        if mid in self.marks:
            k = self.marks[mid]
            # "blocked_as": a marked block with collision gets another class
            # (Route 114's 241 is both mountain floor and cliff)
            return self.blocked_as.get(k, k) if (block >> 10) & 3 else k
        c = self.beh_class.get(self.beh[mid] if mid < len(self.beh) else 0)
        if c:
            return c
        if (block >> 10) & 3:
            return "#"
        # "rest": walkable blocks no mark names (house fronts, signs' feet...)
        # get their own class, so '.' is only the ground the marks list
        return self.rest or "."

    def _phases(self):
        """(map index, class) -> the (ox, oy) offset that puts the class's
        anchor metatile at phase (0, 0), for classes that repeat on a 2x2 grid.

        A class is patterned in a map when, split by (x % px, y % py) (its
        period, 2x2 unless the spec's "periods" says otherwise: Ilex trees are
        3 wide), one
        metatile covers at least half of each phase's cells. The anchor is the
        class's most common metatile over every source map, so all maps agree
        on which corner of a tree is (0, 0)."""
        out = {}
        total = collections.defaultdict(collections.Counter)
        for w, h, b, c in self.maps:
            for v, k in zip(b, c):
                total[k][v & 0x3FF] += 1
        for mi, (w, h, b, c) in enumerate(self.maps):
            for k in set(c):
                if k in self.phase_tiles:
                    out[(mi, k)] = "local"
                    continue
                kx, ky = self.period(k)
                buckets = collections.defaultdict(collections.Counter)
                for y in range(h):
                    for x in range(w):
                        if c[y * w + x] == k:
                            buckets[(x % kx, y % ky)][b[y * w + x] & 0x3FF] += 1
                n = sum(sum(v.values()) for v in buckets.values())
                if n < 8 or len(buckets) < kx * ky:
                    continue
                pure = sum(v.most_common(1)[0][1] for v in buckets.values()) / n
                tops = {v.most_common(1)[0][0] for v in buckets.values()}
                if pure < 0.5 or len(tops) < 2:
                    continue
                anchor = self.anchors.get(k)
                if anchor is None or not any(v.most_common(1)[0][0] == anchor for v in buckets.values()):
                    anchor = next(m for m, _ in total[k].most_common() if any(v.most_common(1)[0][0] == m for v in buckets.values()))
                px, py = next(ph for ph, v in buckets.items() if v.most_common(1)[0][0] == anchor)
                out[(mi, k)] = ((kx - px) % kx, (ky - py) % ky)  # adding it to (x, y) puts the anchor at (0, 0)
        return out

    def _index(self):
        """Every source cell, by class: (neighbour classes, phase, block)."""
        self.cells = collections.defaultdict(list)
        for mi, (w, h, b, c) in enumerate(self.maps):
            for y in range(1, h - 1):
                for x in range(1, w - 1):
                    k = c[y * w + x]
                    nb = tuple(c[(y + dy) * w + x + dx] for dx, dy in ORTHO + DIAG)
                    ph = self.phase.get((mi, k))
                    if ph == "local":
                        phase = self._local_phase(w, h, b, c, x, y, k)
                    else:
                        phase = ((x + ph[0]) % self.period(k)[0], (y + ph[1]) % self.period(k)[1]) if ph else None
                    self.cells[k].append((nb, phase, b[y * w + x]))

    def _local_phase(self, w, h, b, c, x, y, k):
        """The phase of (x, y) from the nearest cell of class k (within 3)
        whose metatile has a listed phase, or None if there is none."""
        tiles, (kx, ky) = self.phase_tiles[k], self.period(k)
        for r in range(4):
            for dy in range(-r, r + 1):
                for dx in range(-r, r + 1):
                    if max(abs(dx), abs(dy)) != r:
                        continue
                    xx, yy = x + dx, y + dy
                    if 0 <= xx < w and 0 <= yy < h and c[yy * w + xx] == k:
                        p = tiles.get(b[yy * w + xx] & 0x3FF)
                        if p:
                            return ((p[0] - dx) % kx, (p[1] - dy) % ky)
        return None

    def pick(self, k, nb, phase, explain=False):
        """The best source block for class k with sketch neighbours nb."""
        cands = self.cells.get(k)
        if not cands:
            return None
        scored = collections.defaultdict(collections.Counter)
        for snb, sph, blk in cands:
            if phase is not None and sph is not None and sph != phase:
                continue
            s = sum(2 for i in range(4) if snb[i] == nb[i]) + sum(1 for i in range(4, 8) if snb[i] == nb[i])
            scored[s][blk] += 1
        if not scored:
            return None
        top = max(scored)
        if explain:
            for s in sorted(scored, reverse=True)[:3]:
                print("  score %d: %s" % (s, ", ".join("%03x (x%d)" % (b & 0x3FF, n) for b, n in scored[s].most_common(5))))
        return scored[top].most_common(1)[0][0]


def sketch_rows(spec):
    """The sketch at block resolution: "coarse": 2 draws every char as 2x2
    blocks (trees on the 2x2 grid come out whole), then "detail" rows, if
    any, overwrite single blocks (a space keeps the coarse one)."""
    rows = spec["rows"]
    n = spec.get("coarse", 1)
    cx, cy = (n, n) if isinstance(n, int) else n
    if cx > 1 or cy > 1:
        rows = ["".join(ch * cx for ch in r) for r in rows for _ in range(cy)]
    for y, r in enumerate(spec.get("detail", [])):
        if y < len(rows):
            rows[y] = "".join(d if d != " " else c for c, d in zip(rows[y].ljust(len(r)), r.ljust(len(rows[y])))) [:max(len(rows[y]), len(r))]
    return rows


def paint(spec, src):
    rows = sketch_rows(spec)
    h, w = len(rows), max(len(r) for r in rows)
    rows = [r.ljust(w, r[-1]) for r in rows]
    at = lambda x, y: rows[min(max(y, 0), h - 1)][min(max(x, 0), w - 1)]
    blocks, missing = [], collections.Counter()
    for y in range(h):
        for x in range(w):
            k = at(x, y)
            nb = tuple(at(x + dx, y + dy) for dx, dy in ORTHO + DIAG)
            patterned = any(key[1] == k for key in src.phase)
            kx, ky = src.period(k)
            b = src.pick(k, nb, (x % kx, y % ky) if patterned else None)
            if b is None:
                missing[k] += 1
                b = src.pick(".", nb, None) or 0
            blocks.append(b)
    fix_pairs(spec, src, w, blocks)
    return w, h, blocks, missing


def fix_pairs(spec, src, w, blocks):
    """A two-wide piece's halves voted one at a time can come out as the same
    half twice (a row of left trunks under a pine clump); put each on its own
    column parity instead, with the collision and elevation the source layouts
    give that metatile most often."""
    pairs = [(int(a, 16), int(b, 16)) for a, b in spec.get("pairs", [])]
    if not pairs:
        return
    seen = collections.defaultdict(collections.Counter)
    for lid in src.layout_ids:
        lay = layout_row(lid)
        data = source_blockdata(lay)
        for v in struct.unpack("<%dH" % (len(data) // 2), data):
            seen[v & 0x3ff][v] += 1
    for i, v in enumerate(blocks):
        for pair in pairs:
            if v & 0x3ff in pair:
                want = pair[(i % w) % 2]
                if v & 0x3ff != want and seen[want]:
                    blocks[i] = seen[want].most_common(1)[0][0]


def render(src, w, h, blocks, out, scale):
    bin_path = os.path.join(SPEC_DIR, "_render.bin")
    # render_layout draws a layout's own size, so give it a padded block array
    lay = layout_row(src.layout)
    LW, LH = lay["width"], lay["height"]
    img = Image.new("RGB", (w * 16, h * 16))
    # draw in tiles of the source layout's size
    for oy in range(0, h, LH):
        for ox in range(0, w, LW):
            chunk = []
            for y in range(LH):
                for x in range(LW):
                    chunk.append(blocks[(oy + y) * w + ox + x] if oy + y < h and ox + x < w else 0)
            open(bin_path, "wb").write(struct.pack("<%dH" % len(chunk), *chunk))
            part = rl.render_image(src.layout, bin_path=os.path.relpath(bin_path, ROOT))
            img.paste(part, (ox * 16, oy * 16))
    os.remove(bin_path)
    img = img.crop((0, 0, w * 16, h * 16))
    if scale != 1:
        img = img.resize((img.width * scale, img.height * scale), Image.NEAREST)
    img.save(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("biomes", nargs="*")
    ap.add_argument("--scale", type=int, default=2)
    ap.add_argument("--explain", nargs=3, metavar=("BIOME", "X", "Y"))
    a = ap.parse_args()
    if a.explain:
        b, x, y = a.explain[0], int(a.explain[1]), int(a.explain[2])
        spec = json.load(open(os.path.join(SPEC_DIR, b + ".json")))
        src = Source(spec["source"], spec.get("marks", {}), spec.get("rest"), spec.get("periods"), spec.get("anchors"), spec.get("blocked_as"), spec.get("phase_tiles"))
        rows = sketch_rows(spec)
        at = lambda xx, yy: rows[min(max(yy, 0), len(rows) - 1)][min(max(xx, 0), len(rows[0]) - 1)]
        k = at(x, y)
        nb = tuple(at(x + dx, y + dy) for dx, dy in ORTHO + DIAG)
        print("cell (%d,%d) class %r, neighbours %s" % (x, y, k, "".join(nb)))
        kx, ky = src.period(k)
        src.pick(k, nb, (x % kx, y % ky) if any(key[1] == k for key in src.phase) else None, explain=True)
        return
    names = a.biomes or sorted(os.path.basename(f)[:-5] for f in glob.glob(os.path.join(SPEC_DIR, "*.json")))
    os.makedirs(OUT_DIR, exist_ok=True)
    bad = False
    for name in names:
        spec = json.load(open(os.path.join(SPEC_DIR, name + ".json")))
        src = Source(spec["source"], spec.get("marks", {}), spec.get("rest"), spec.get("periods"), spec.get("anchors"), spec.get("blocked_as"), spec.get("phase_tiles"))
        w, h, blocks, missing = paint(spec, src)
        open(os.path.join(SPEC_DIR, name + ".bin"), "wb").write(struct.pack("<%dH" % len(blocks), *blocks))
        render(src, w, h, blocks, os.path.join(OUT_DIR, name + ".png"), a.scale)
        if (w + 15) * (h + 14) > 10240:
            print("mockups: %s is %dx%d, over MAX_MAP_DATA_SIZE" % (name, w, h)); bad = True
        print("mockups: %s %dx%d%s" % (name, w, h, "" if not missing else ", no source block for " +
                                       ", ".join("%r x%d" % kv for kv in missing.items())))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
