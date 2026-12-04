import sys, os, struct, json
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")
sys.path.insert(0, os.path.join(ROOT, "tools", "hoenn"))
os.chdir(ROOT)
from render_layout import tileset_sources, read_tiles, read_pal, P
from PIL import Image, ImageDraw
_S = None
LAYOUTS = {l["name"].replace("_Layout",""): l for l in json.load(open("data/layouts/layouts.json"))["layouts"] if "name" in l}
class Pair:
    def __init__(self, prim, sec, hns=True):
        global _S
        _S = _S or tileset_sources()
        p, s = _S[prim], _S[sec]
        self.np = 640 if hns else 512
        npal = 7 if hns else 6
        t = read_tiles(p["tiles"])[:self.np]; t += [[[0]*8]*8]*(self.np-len(t)); t += read_tiles(s["tiles"])
        self.tiles = t
        pals = [read_pal(f) for f in p["pals"][:npal]] + [read_pal(f) for f in s["pals"][npal:]]
        pals += [[(0,0,0)]*16]*(16-len(pals)); self.pals = pals
        rd = lambda f: struct.unpack("<%dH" % (len(open(P(f),"rb").read())//2), open(P(f),"rb").read())
        self.pm, self.sm = rd(p["metatiles"]), rd(s["metatiles"])
        self.cache = {}
        self.nsec = len(self.sm)//8
        attrs = None
    def top(self, mid):
        """RGBA of layer 1 only (furniture over any floor)."""
        ents = self.pm[mid*8:mid*8+8] if mid < self.np else self.sm[(mid-self.np)*8:(mid-self.np)*8+8]
        im = Image.new("RGBA", (16,16), (0,0,0,0)); px = im.load()
        for i in range(4):
            if 4+i >= len(ents): continue
            e = ents[4+i]; t, hf, vf, pal = e&0x3FF, (e>>10)&1, (e>>11)&1, e>>12
            if t >= len(self.tiles): continue
            tile = self.tiles[t]
            for y in range(8):
                for x in range(8):
                    c = tile[7-y if vf else y][7-x if hf else x]
                    if c: px[(i%2)*8+x, (i//2)*8+y] = self.pals[pal][c] + (255,)
        return im
    def mt(self, mid):
        if mid in self.cache: return self.cache[mid]
        ents = self.pm[mid*8:mid*8+8] if mid < self.np else self.sm[(mid-self.np)*8:(mid-self.np)*8+8]
        im = Image.new("RGB", (16,16), self.pals[0][0]); px = im.load()
        for layer in range(2):
            for i in range(4):
                if layer*4+i >= len(ents): continue
                e = ents[layer*4+i]; t, hf, vf, pal = e&0x3FF, (e>>10)&1, (e>>11)&1, e>>12
                if t >= len(self.tiles): continue
                tile = self.tiles[t]
                for y in range(8):
                    for x in range(8):
                        c = tile[7-y if vf else y][7-x if hf else x]
                        if c == 0 and layer: continue
                        px[(i%2)*8+x, (i//2)*8+y] = self.pals[pal][c]
        self.cache[mid] = im; return im
    def grid(self, rows):
        h = len(rows); w = max(len(r) for r in rows)
        im = Image.new("RGB", (w*16, h*16), (0,0,0))
        for y, r in enumerate(rows):
            for x, m in enumerate(r):
                if m is not None and m >= 0: im.paste(self.mt(m), (x*16, y*16))
        return im
def pair_of(layout):
    L = LAYOUTS[layout]; return Pair(L["primary_tileset"], L["secondary_tileset"], L.get("layout_version") != "emerald")
def blocks(layout):
    L = LAYOUTS[layout]; d = open(P(L["blockdata_filepath"]),"rb").read()
    v = struct.unpack("<%dH" % (len(d)//2), d); W = L["width"]
    return [[b & 0x3FF for b in v[y*W:(y+1)*W]] for y in range(L["height"])], [[b >> 10 for b in v[y*W:(y+1)*W]] for y in range(L["height"])]
def sheet(pair, start, count, cols=16, scale=2):
    rows = (count+cols-1)//cols
    im = Image.new("RGB", (cols*18, rows*26), (40,40,40)); d = ImageDraw.Draw(im)
    for i in range(count):
        m = start+i; x, y = (i%cols)*18, (i//cols)*26
        im.paste(pair.mt(m), (x+1, y+9)); d.text((x+1, y-1), str(m), fill=(255,255,0))
    return im.resize((im.width*scale, im.height*scale), 0)
