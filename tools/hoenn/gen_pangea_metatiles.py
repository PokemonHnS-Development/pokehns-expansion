#!/usr/bin/env python3
"""Hoenn & Seek 2.2-22: extra metatiles Pangea's maps need, appended to a tileset.

Some pieces only exist over one ground. The Ruins of Alph's chambers are built into its
rock plateau, so the roof's corners show rock behind them; on SUNKEN RUINS' sand that
reads as a brown patch. An entry here makes a copy of a metatile with its bottom layer
(the four ground tiles under the piece) taken from another metatile, keeping the top
layer and the attributes (behaviour, layer type), at a fixed slot of the tileset.

data/hoenn/pangea/metatiles.json:
  {"tileset": "<secondary tileset folder in data/tilesets/secondary>",
   "slot": "0x33a",            the new metatile's ID (block value, primary metatiles first)
   "copy": "0x316",            the piece
   "ground": "0x0d9"}          the metatile whose bottom layer goes under it
Slots are fixed, so re-runs write the same bytes (idempotent). A slot must be the next
free one or one this file already owns (checked), so nothing the tileset uses is
overwritten. HnS secondaries start at metatile 640 (Emerald ones at 512).
"""
import json, os, struct, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
P = lambda *a: os.path.join(ROOT, *a)


def u16(path):
    d = open(path, "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def main():
    spec = json.load(open(P("data/hoenn/pangea/metatiles.json")))
    by_set = {}
    for e in spec["metatiles"]:
        by_set.setdefault(e["tileset"], []).append(e)
    for ts, entries in by_set.items():
        d = P("data/tilesets/secondary", ts)
        first = entries[0].get("first", 640)
        mts, attrs = u16(os.path.join(d, "metatiles.bin")), u16(os.path.join(d, "metatile_attributes.bin"))
        primary = u16(P("data/tilesets/primary", entries[0]["primary"], "metatiles.bin"))
        own = sorted(int(e["slot"], 16) - first for e in entries)
        base = own[0]
        assert own == list(range(base, base + len(own))), (ts, "slots must be consecutive", own)
        assert len(attrs) in (base, base + len(own)), (ts, "slot %#x is not the next free metatile" % (base + first), len(attrs))

        def layers(m):
            if m < first:
                return primary[m * 8:m * 8 + 8]
            return mts[(m - first) * 8:(m - first) * 8 + 8]
        mts, attrs = mts[:base * 8], attrs[:base]
        for e in sorted(entries, key=lambda e: int(e["slot"], 16)):
            piece, ground = int(e["copy"], 16), int(e["ground"], 16)
            mts += layers(ground)[:4] + layers(piece)[4:]
            attrs.append(attrs[piece - first] if piece >= first else u16(P("data/tilesets/primary", e["primary"], "metatile_attributes.bin"))[piece])
        open(os.path.join(d, "metatiles.bin"), "wb").write(struct.pack("<%dH" % len(mts), *mts))
        open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
        print("pangea metatiles: %s, %d (%#x-%#x)" % (ts, len(entries), base + first, base + first + len(entries) - 1))


if __name__ == "__main__":
    sys.exit(main())
