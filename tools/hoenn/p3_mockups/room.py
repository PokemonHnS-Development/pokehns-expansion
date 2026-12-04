import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from mt import *
from PIL import ImageDraw, ImageFont
PAIRS = {}
def pair(key):
    if key not in PAIRS:
        spec = {'PORT': ('gTileset_Johto_General_Hns','gTileset_PortIndoor_Hns'),
                'LH': ('gTileset_Johto_Building_Hns','gTileset_Lighthouse_Hns'),
                'PH': ('gTileset_Johto_Building_Hns','gTileset_PlayersHouse_Hns'),
                'HL': ('gTileset_Johto_Building_Hns','gTileset_House_Lab_Hns'),
                'TH': ('gTileset_Johto_Building_Hns','gTileset_EcruteakTheater_Hns'),
                'KH': ('gTileset_Johto_Building_Hns','gTileset_KurtsHouse_Hns'),
                'SC': ('gTileset_Johto_Building_Hns','gTileset_SeaCottage_Hns'),
                'CAFE': ('gTileset_Johto_Building_Hns','gTileset_Cafe_Hns'),
                'SOUL': ('gTileset_Johto_Building_Hns','gTileset_SoulHouse_Hns'),
                'BARN': ('gTileset_Johto_Building_Hns','gTileset_Barn_Hns'),
                'SS': ('gTileset_Johto_Building_Hns','gTileset_ssaqua_Hns'),
                'PP': ('gTileset_Johto_Building_Hns','gTileset_PowerPlant_GeneratorRoom_Hns'),
                'DAY': ('gTileset_Johto_Building_Hns','gTileset_PokemonDayCare_Hns'),
                'WHITE': ('gTileset_Johto_Building_Hns','gTileset_PokemonCenter_White_Hns'),
                'SILPH': ('gTileset_Johto_Building_Hns','gTileset_SilphCo_Hns'),
                'CELA': ('gTileset_Johto_Building_Hns','gTileset_CeladonApartments_Hns'),
                }[key]
        PAIRS[key] = Pair(*spec)
    return PAIRS[key]
VOID = None
class Room:
    """A grid of cells; each cell is a list of layers (pairkey, id, mode) with mode 'f' (whole metatile) or 't' (top layer only)."""
    def __init__(s, w, h, floor):
        s.w, s.h = w, h
        s.c = [[[floor] for _ in range(w)] for _ in range(h)]
        s.marks = []
    def set(s, x, y, *layers):
        if 0 <= x < s.w and 0 <= y < s.h: s.c[y][x] = list(layers)
    def add(s, x, y, layer):
        if 0 <= x < s.w and 0 <= y < s.h: s.c[y][x].append(layer)
    def fill(s, x0, y0, x1, y1, layer):
        for y in range(y0, y1):
            for x in range(x0, x1): s.set(x, y, layer)
    def stamp(s, x, y, key, rows, mode='t'):
        for dy, r in enumerate(rows):
            for dx, m in enumerate(r):
                if m is None: continue
                if mode == 'f': s.set(x+dx, y+dy, (key, m, 'f'))
                else: s.add(x+dx, y+dy, (key, m, 't'))
    def void(s, x, y): s.set(x, y)
    def mark(s, x, y, label, color=(255,80,80)): s.marks.append((x, y, label, color))
    def image(s, grid=True):
        im = Image.new("RGBA", (s.w*16, s.h*16), (0,0,0,255))
        for y in range(s.h):
            for x in range(s.w):
                for (k, m, mode) in s.c[y][x]:
                    p = pair(k)
                    if mode == 'f': im.paste(p.mt(m), (x*16, y*16))
                    else:
                        t = p.top(m); im.paste(t, (x*16, y*16), t)
        return im.convert("RGB")
