#!/usr/bin/env python3
"""Full playtest (Nov 29): static placement audit of every map's objects.

    placement_audit.py OUT.json [--maps NAME,NAME]

For every object event (NPC, item ball, scenery Pokemon, trainer) it reads the tile
under it from the layout's blockdata and the tileset's metatile attributes, and flags:
  blocked    the tile has collision (a wall, rock face, cliff, tree, counter top...)
  elevation  the object's elevation differs from the tile's (drawn above/below things)
  ledge      it stands on a ledge / jump tile
  water      a land sprite on water (or a swimmer on land)
  warp       it stands on a warp (blocks a door)
  stacked    two always-visible objects share a tile
  offmap     outside the layout
Each flag is a candidate, not a verdict: some NPCs stand on blocked tiles on purpose
(script-only objects, signs drawn as objects). The playtest log records which ones
look wrong in the renders (render_spots.py).
"""
import json, os, re, struct, sys
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
def rd(p): return open(os.path.join(ROOT, p), "rb").read()

beh_txt = open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")).read()
enum = beh_txt[beh_txt.index("{") + 1:beh_txt.index("}")]
NAMES, v = {}, 0
for line in enum.splitlines():
    m = re.match(r"\s*(MB_\w+)(?:\s*=\s*(\w+))?", line)
    if m:
        if m.group(2): v = int(m.group(2), 0)
        NAMES[v] = m.group(1); v += 1
MT = open(os.path.join(ROOT, "src/data/tilesets/metatiles.h")).read()
for f in os.listdir(os.path.join(ROOT, "src/data/tilesets")):
    if f.startswith("hoenn_"): MT += open(os.path.join(ROOT, "src/data/tilesets", f)).read()
_attr = {}
def attrs(sym):
    if sym not in _attr:
        m = re.search(r"gMetatileAttributes_" + sym + r"\[\] = INCBIN_U(16|32)\(\"([^\"]+)\"\)", MT)
        if not m: _attr[sym] = (2, ()); return _attr[sym]
        size = int(m.group(1)) // 8; data = rd(m.group(2))
        _attr[sym] = (size, struct.unpack(f"<{len(data)//size}{'H' if size == 2 else 'I'}", data))
    return _attr[sym]

WATER = {"MB_OCEAN_WATER", "MB_POND_WATER", "MB_SEMI_DEEP_WATER", "MB_DEEP_WATER", "MB_INTERIOR_DEEP_WATER",
         "MB_SOOTOPOLIS_DEEP_WATER", "MB_FAST_WATER", "MB_NO_SURFACING", "MB_EASTWARD_CURRENT",
         "MB_WESTWARD_CURRENT", "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT", "MB_WATERFALL"}
SWIM = ("SWIMMER", "SURF", "LAPRAS", "WAILMER", "MANTINE", "WHIRLPOOL", "BUOY", "SHARPEDO", "TENTACOOL", "GYARADOS",
        "MAGIKARP", "GOLDEEN", "SEAKING", "STARMIE", "STARYU", "LANTURN", "CHINCHOU", "WAILORD", "KYOGRE", "CORSOLA",
        "SEEL", "DEWGONG", "HORSEA", "SEADRA", "KINGDRA", "QWILFISH", "OCTILLERY", "REMORAID", "MARILL", "AZUMARILL",
        "PSYDUCK", "GOLDUCK", "POLIWAG", "SLOWPOKE", "LOTAD", "LOMBRE", "WINGULL", "PELIPPER", "CARVANHA", "BARBOACH",
        "WHISCASH", "CORPHISH", "CLAMPERL", "HUNTAIL", "GOREBYSS", "RELICANTH", "LUVDISC", "SPHEAL", "SEALEO", "WALREIN",
        "FEEBAS", "MILOTIC", "TOTODILE", "MUDKIP", "MARSHTOMP", "SWAMPERT", "SQUIRTLE", "WARTORTLE", "BLASTOISE",
        "PSYDUCK", "SURSKIT", "MASQUERAIN", "VAPOREON", "SHELLDER", "CLOYSTER", "KRABBY", "KINGLER", "OMANYTE", "KABUTO")
IGNORE_GFX = ("INVISIBLE", "NONE", "VAR_")

def layouts():
    return {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l.get("id")}

def audit_map(name, L):
    md = json.load(open(os.path.join(ROOT, f"data/maps/{name}/map.json")))
    lay = L.get(md.get("layout"))
    if not lay or "blockdata_filepath" not in lay: return []
    w, h = lay["width"], lay["height"]
    ver = lay.get("layout_version", "emerald")
    nprim = {"emerald": 512, "hns": 640, "frlg": 640}.get(ver, 512)
    mask = 0x1FF if ver == "frlg" else 0xFF
    blk = struct.unpack(f"<{w*h}H", rd(lay["blockdata_filepath"]))
    pa = attrs(lay["primary_tileset"].replace("gTileset_", "")); sa = attrs(lay["secondary_tileset"].replace("gTileset_", ""))
    def tile(x, y):
        b = blk[y * w + x]; mid = b & 0x3FF
        a, i = (pa, mid) if mid < nprim else (sa, mid - nprim)
        bh = NAMES.get(a[1][i] & mask, "?") if i < len(a[1]) else "?"
        return mid, (b >> 10) & 3, b >> 12, bh
    warps = {(e["x"], e["y"]) for e in md.get("warp_events") or []}
    out, seen = [], {}
    for i, o in enumerate(md.get("object_events") or []):
        if o.get("type") == "clone": continue
        g = str(o.get("graphics_id", "")); x, y = o.get("x", 0), o.get("y", 0)
        if any(k in g for k in IGNORE_GFX): continue
        rec = {"map": name, "idx": i + 1, "gfx": g, "x": x, "y": y, "script": o.get("script"), "flag": o.get("flag"),
               "elev": o.get("elevation"), "move": o.get("movement_type"), "flags": []}
        if not (0 <= x < w and 0 <= y < h):
            rec["flags"].append("offmap"); out.append(rec); continue
        mid, col, el, bh = tile(x, y)
        rec.update(metatile=mid, collision=col, tile_elev=el, behavior=bh)
        swimmer = any(k in g for k in SWIM)
        if col and "TREE" not in g and "BOULDER" not in g and "ROCK" not in g: rec["flags"].append("blocked")
        if bh in WATER and not swimmer: rec["flags"].append("water")
        if "JUMP" in bh: rec["flags"].append("ledge")
        oe = o.get("elevation")
        if isinstance(oe, int) and el not in (0, 15) and oe != el and not (bh in WATER and oe in (1, 3)):
            rec["flags"].append("elevation")
        if (x, y) in warps: rec["flags"].append("warp")
        key = (x, y)
        if key in seen and not o.get("flag") and not seen[key].get("flag"): rec["flags"].append("stacked")
        seen.setdefault(key, rec)
        if rec["flags"]: out.append(rec)
    return out

def main():
    L = layouts()
    maps = sorted(os.listdir(os.path.join(ROOT, "data/maps")))
    if "--maps" in sys.argv: maps = sys.argv[sys.argv.index("--maps") + 1].split(",")
    res = []
    for m in maps:
        if os.path.exists(os.path.join(ROOT, f"data/maps/{m}/map.json")):
            try: res += audit_map(m, L)
            except Exception as ex: print("ERR", m, ex, file=sys.stderr)
    json.dump(res, open(sys.argv[1], "w"), indent=1)
    from collections import Counter
    c = Counter(f for r in res for f in r["flags"])
    print(len(res), "flagged objects;", dict(c))

if __name__ == "__main__":
    main()
