import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from room import *
# ---- Olivine industrial (port building pieces) ----
def port_room(w, h, windows=(), door=None):
    r = Room(w, h, ('PORT', 641, 'f'))
    for x in range(w):
        r.set(x, 0, ('PORT', 707 if x == 0 else 709 if x == w-1 else 727, 'f'))
        r.set(x, 1, ('PORT', 715 if x == 0 else 717 if x == w-1 else (711 if x in windows else 725), 'f'))
        r.set(x, 2, ('PORT', 708 if x == 0 else 710 if x == w-1 else 726, 'f'))
        r.set(x, 3, ('PORT', 716 if x == 0 else 718 if x == w-1 else 642, 'f'))
    for y in range(4, h): r.set(0, y, ('PORT', 642, 'f'))
    if door is not None: r.add(door, h-1, ('LH', 841, 'f'))
    return r
# ---- Olivine homes (lighthouse pieces) ----
def lh_room(w, h, windows=(), door=None):
    r = Room(w, h, ('LH', 644, 'f'))
    for x in range(w):
        edge = x == 0 or x == w-1
        r.set(x, 0, ('LH', 821 if x == 0 else 822 if x == w-1 else 674, 'f'))
        if not edge:
            win = x in windows; win2 = (x-1) in windows
            r.set(x, 1, ('LH', 888 if win else 889 if win2 else 682, 'f'))
            r.set(x, 2, ('LH', 896 if win else 897 if win2 else 690, 'f'))
        r.set(x, h-1, ('LH', 813 if x == 0 else 814 if x == w-1 else 668, 'f'))
    for y in range(1, h-1):
        r.set(0, y, ('LH', 680, 'f')); r.set(w-1, y, ('LH', 684, 'f'))
    for y in range(3, h-1): r.set(1, y, ('LH', 652, 'f'))
    if door is not None: r.set(door, h-1, ('LH', 841, 'f'))
    return r
# ---- Ecruteak Japanese (theater / sage office pieces) ----
def th_room(w, h, door=None, sections=6):
    r = Room(w, h, ('TH', 729, 'f'))
    for x in range(1, w-1):
        k = (x-1) % sections
        top = 489 if k == 0 else 490 if k == sections-1 else 105
        mid = 1009 if k == 0 else 498 if k == sections-1 else 113
        r.set(x, 0, ('TH', top, 'f')); r.set(x, 1, ('TH', mid, 'f')); r.set(x, 2, ('TH', 712, 'f'))
    for y in range(0, h):
        r.set(0, y, ('TH', 484, 'f')); r.set(w-1, y, ('TH', 988, 'f'))
    r.set(0, h-2, ('TH', 492, 'f')); r.set(0, h-1, ('TH', 500, 'f'))
    r.set(w-1, h-2, ('TH', 990, 'f')); r.set(w-1, h-1, ('TH', 991, 'f'))
    if door is not None:
        for i, m in enumerate((736, 737, 738)): r.set(door-1+i, h-1, ('TH', m, 'f'))
    return r
def tatami(r, x, y, w, h, cushions=()):
    for j in range(h):
        for i in range(w):
            col = 0 if i == 0 else 2 if i == w-1 else 1
            row = 0 if j == 0 else 2 if j == h-1 else 1
            r.set(x+i, y+j, ('TH', [[706,707,708],[714,715,716],[722,723,724]][row][col], 'f'))
    for (i, j) in cushions: r.set(x+i, y+j, ('TH', 959, 'f'))
# ---- Barn / thatched hut (Azalea barn house pieces) ----
def barn_room(w, h, door=None):
    r = Room(w, h, ('BARN', 673, 'f'))
    for x in range(w):
        r.set(x, 0, ('BARN', 642 if x == 0 else 655 if x == w-1 else 641, 'f'))
        r.set(x, 1, ('BARN', 663 if x == w-1 else 649, 'f'))
        r.set(x, 2, ('BARN', 679 if x == w-1 else 692, 'f'))
    for y in range(3, h): r.set(0, y, ('BARN', 699, 'f')); r.set(w-1, y, ('BARN', 679, 'f'))
    r.set(0, 1, ('BARN', 649, 'f')); r.set(0, 2, ('BARN', 692, 'f'))
    if door is not None:
        for i, m in enumerate((675, 676, 677)): r.set(door-1+i, h-1, ('BARN', m, 'f'))
    return r
# ---- Sea cottage (Bill's house pieces) ----
def sc_room(w, h, door=None):
    r = Room(w, h, ('SC', 648, 'f'))
    cols = [[665,673,153,691],[664,672,680,153]] + [[644,645,692,690]]*(w-4) + [[666,674,656,688],[665,673,668,676]]
    for x, c in enumerate(cols):
        for y, m in enumerate(c): r.set(x, y, ('SC', m, 'f'))
    for y in range(4, h): r.set(0, y, ('SC', 656, 'f')); r.set(w-1, y, ('SC', 688, 'f'))
    for x in range(w): r.set(x, h-2, ('SC', 668 if x == 0 else 667 if x in (1, 2, w-3, w-2) else 648, 'f'))
    for x in range(w): r.set(x, h-1, ('SC', 687 if x == 0 else 675 if x in (1, 2, w-2, w-1) else 648, 'f'))
    if door is not None:
        for i, m in enumerate((669, 670, 671)): r.set(door-1+i, h-1, ('SC', m, 'f'))
    return r
def from_layout(layout, key, cols, rows):
    b, _ = blocks(layout)
    r = Room(len(cols), len(rows), (key, 0, 'f'))
    for y, sy in enumerate(rows):
        for x, sx in enumerate(cols): r.set(x, y, (key, b[sy][sx], 'f'))
    return r
def simple_room(key, w, h, walls, floor, left=None, right=None, bottom=None, door=None, mat=(26,27,28), matkey=None):
    """walls: list of rows, each (left_id, mid_id, right_id) or a single id."""
    r = Room(w, h, (key, floor, 'f'))
    for y, spec in enumerate(walls):
        l, m, rr = spec if isinstance(spec, tuple) else (spec, spec, spec)
        for x in range(w): r.set(x, y, (key, l if x == 0 else rr if x == w-1 else m, 'f'))
    for y in range(len(walls), h):
        if left is not None: r.set(0, y, (key, left, 'f'))
        if right is not None: r.set(w-1, y, (key, right, 'f'))
    if door is not None:
        for i, m in enumerate(mat):
            if m is not None: r.add(door-1+i, h-1, (matkey or key, m, 't'))
    return r
def cel_room(w, h, door=None):   # Celadon Mansion (CeladonApartments_Hns): white wall, blue carpet
    r = simple_room('CELA', w, h, [649, 657, 642], 641, door=door, matkey='CELA', mat=(744, 745, 746))
    return r
def silph_room(w, h, door=None):  # Silph Co. (SilphCo_Hns): teal tiles
    r = simple_room('SILPH', w, h, [816, 824, (821, 821, 821)], 820, left=821, door=door, matkey='SILPH', mat=(938, 939, 940))
    return r
def club_room(w, h, door=None):   # Vermilion Fan Club (PokemonDayCare_Hns)
    r = simple_room('DAY', w, h, [(641, 690, 643), (649, 698, 651), (657, 658, 659)], 648, door=door, matkey='DAY', mat=(685, 686, 687))
    return r
def ss_room(w, h, door=None):     # S.S. Aqua captain's room (ssaqua_Hns)
    r = simple_room('SS', w, h, [(646, 652, 647), (654, 763, 655), (654, 764, 655)], 664, left=654, right=655, door=None)
    for x in range(w): r.set(x, h-1, ('SS', 702 if x == 0 else 694 if x == w-1 else 644, 'f'))
    for y in range(3, h-1): r.set(1, y, ('SS', 676, 'f'))
    if door is not None: r.set(door, h-1, ('SS', 685, 'f'))
    return r
def hl_house(w, h, door=None, shelf=True, picture=None, window=None, drawers=True, table=None, plants=True):
    """Standard HnS house (House_Lab), any size. h includes the black mat row at the bottom."""
    K = 'HL'; r = Room(w, h, (K, 169, 'f'))
    for x in range(w):
        r.set(x, 0, (K, 168, 'f')); r.set(x, 1, (K, 176, 'f')); r.set(x, 2, (K, 177, 'f')); r.set(x, h-1, (K, 8, 'f'))
    for y in range(3, h-1): r.set(0, y, (K, 177, 'f'))
    if shelf: r.stamp(0, 0, K, [[221,222,170],[229,230,837],[237,238,186]], 'f')
    if picture is not None: r.stamp(picture, 0, K, [[240,241],[248,249]], 'f')
    if window is not None: r.stamp(window, 0, K, [[184,215],[192,217]], 'f')
    if drawers: r.stamp(w-3, 0, K, [[168,838,839],[179,180,181],[187,188,189]], 'f')
    if table is not None:
        for tx in (table if isinstance(table, (list, tuple)) else [table]):
            r.stamp(tx, 3, K, [[195,196,196,196,197],[203,198,200,201,199,205][:5] and [203,198,200,201,205],[203,198,208,209,205],[211,212,212,212,213]], 'f')
            r.set(tx+3, 4, (K, 199, 'f')); r.set(tx+3, 5, (K, 199, 'f'))
            r.stamp(tx, 3, K, [[195,196,196,196,196,197]], 'f')
            r.stamp(tx, 4, K, [[203,198,200,201,199,205],[203,198,208,209,199,205],[211,212,212,212,212,213]], 'f')
    if plants:
        r.stamp(0, h-3, K, [[246],[254]], 'f'); r.stamp(w-1, h-3, K, [[245],[253]], 'f')
    if door is not None: r.stamp(door-1, h-2, K, [[223,231,239]], 'f'); r.stamp(door-1, h-1, K, [[26,27,28]], 'f')
    return r

# ---- HnS's own house template (House_Lab), cleaned up for 2.3 P4 ---------------------------
# Every piece below is copied from HnS's real houses (CianwoodHouse3_hns for the tatami look,
# BlackthornCity_House2_hns for the wood one), so walls, corners, plants and the door mat are
# always whole. A room is: 2 wall rows + the wall's base row, the floor, a row of plant
# bottoms + the mat's top half, and a black row holding the mat's bottom half (as in HnS).
HL_STYLES = {
    'tatami': dict(
        wall=(168, 176, 177), floor=169, left=177, plant_l=(246, 254), plant_r=(245, 253), mat=(223, 231, 239),
        table=[[195, 196, 196, 196, 196, 197], [203, 198, 200, 201, 199, 205],
               [203, 198, 208, 209, 199, 205], [211, 212, 212, 212, 212, 213]],
        items={'shelf': [[221, 222], [229, 230], [237, 238]], 'fridge': [[170], [837], [186]],
               'picture': [[240, 241], [248, 249], [177, 177]], 'window': [[184, 215], [192, 217], [177, 177]],
               'drawers': [[168, 838, 839], [179, 180, 181], [187, 188, 189]], 'clock': [[844], [843], [177]]}),
    'wood': dict(
        wall=(264, 272, 273), floor=265, left=273, plant_l=(342, 350), plant_r=(341, 349), mat=(319, 327, 335),
        table=[[291, 292, 292, 292, 292, 293], [299, 294, 296, 297, 295, 301],
               [299, 294, 304, 305, 295, 301], [307, 308, 308, 308, 308, 309]],
        items={'cabinet': [[271], [279], [287]], 'picture': [[336, 337], [344, 345], [273, 273]],
               'window': [[280, 352], [288, 360], [273, 273]], 'fridge': [[266], [837], [282]],
               'desk': [[264], [275], [283]], 'shelf': [[317, 318], [325, 326], [333, 334]]}),
}


def hl_room(w, h, door, wall_items, style='tatami', table=None, plants=True):
    """A House_Lab room w x h (h counts the black row). wall_items: [(x, name), ...] along the
    back wall; table: (x, y) of the 6x4 table with its rug, or None."""
    K, S = 'HL', HL_STYLES[style]
    r = Room(w, h, (K, S['floor'], 'f'))
    for x in range(w):
        for y in range(3):
            r.set(x, y, (K, S['wall'][y], 'f'))
        r.set(x, h - 1, (K, 8, 'f'))
    for y in range(3, h - 1):
        r.set(0, y, (K, S['left'], 'f'))
    for x, name in wall_items:
        r.stamp(x, 0, K, S['items'][name], 'f')
    if table is not None:
        r.stamp(table[0], table[1], K, S['table'], 'f')
    if plants:
        r.stamp(0, h - 3, K, [[S['plant_l'][0]], [S['plant_l'][1]]], 'f')
        r.stamp(w - 1, h - 3, K, [[S['plant_r'][0]], [S['plant_r'][1]]], 'f')
    r.stamp(door - 1, h - 2, K, [list(S['mat'])], 'f')
    r.stamp(door - 1, h - 1, K, [[26, 27, 28]], 'f')
    return r


# ---- Ecruteak rooms, cleaned up for 2.3 P4 ---------------------------------------------------
# The frame is HnS's NewSinjoh_KimonoHideout_hns: cream pillars down both sides with their red
# bases, the door mat on the last floor row and its bottom half in the black row below. The back
# wall is the hideout's green wall with hanging scrolls ('scrolls') or the sage office's paper
# screens over a rail ('screens', 3 rows).
def th_room2(w, h, door, wall='screens', scrolls=()):
    K = 'TH'
    r = Room(w, h, (K, 729, 'f'))
    if wall == 'screens':
        rows = [105, 113, 712]
        for x in range(1, w - 1):
            for y, m in enumerate(rows):
                r.set(x, y, (K, m, 'f'))
    else:
        for x in range(1, w - 1):
            r.set(x, 0, (K, 711 if x in scrolls else 705, 'f'))
            r.set(x, 1, (K, 719 if x in scrolls else 713, 'f'))
    for x in (0, w - 1):
        r.set(x, 0, (K, 709, 'f'))
        for y in range(1, h - 3):
            r.set(x, y, (K, 717, 'f'))
        r.set(x, h - 3, (K, 725, 'f'))
        r.set(x, h - 2, (K, 733, 'f'))
        r.set(x, h - 1, (K, 0, 'f'))
    for x in range(1, w - 1):
        r.set(x, h - 1, (K, 0, 'f'))
    r.set(1, h - 2, (K, 720, 'f'))            # the left pillar's shadow on the floor
    for i, m in enumerate((736, 737, 738)):
        r.set(door - 1 + i, h - 2, (K, m, 'f'))
    for i, m in enumerate((26, 27, 28)):
        r.set(door - 1 + i, h - 1, (K, m, 'f'))
    return r


def tatami2(r, x, y, w, h, cushions=()):
    """A tatami mat with its green border (the hideout's pieces), cushions as whole metatiles."""
    for j in range(h):
        for i in range(w):
            col = 0 if i == 0 else 2 if i == w - 1 else 1
            row = 0 if j == 0 else 2 if j == h - 1 else 1
            r.set(x + i, y + j, ('TH', [[706, 707, 708], [714, 715, 716], [722, 723, 724]][row][col], 'f'))
    for (i, j) in cushions:
        r.set(x + i, y + j, ('TH', 959, 'f'))


# ---- Barn hut, cleaned up for 2.3 P4 ------------------------------------------------------------
# The frame of HnS's AzaleaTown_House1_hns: plank wall (3 rows) with its corner posts, the hay
# stack filling the top-left corner, the floor's shadow along the left wall, the door mat on the
# last floor row and its bottom half in the black row.
def barn_room2(w, h, door, hay=True):
    K = 'BARN'
    r = Room(w, h, (K, 673, 'f'))
    for x in range(1, w - 1):
        r.set(x, 0, (K, 641, 'f')); r.set(x, 1, (K, 649, 'f')); r.set(x, 2, (K, 692, 'f'))
        r.set(x, h - 1, (K, 8, 'f'))
    r.set(0, 0, (K, 642, 'f')); r.set(w - 1, 0, (K, 655, 'f')); r.set(w - 1, 1, (K, 663, 'f'))
    for y in range(1, h - 1):
        r.set(0, y, (K, 642, 'f'))
    for y in range(2, h - 1):
        r.set(w - 1, y, (K, 679, 'f'))
    for y in range(3, h - 1):
        r.set(1, y, (K, 699, 'f'))
    r.set(0, h - 1, (K, 8, 'f')); r.set(w - 1, h - 1, (K, 8, 'f'))
    if hay:
        r.stamp(0, 1, K, [[704, 705, 706, 707], [712, 713, 714, 715], [720, 721, 722, 723], [728, 729]], 'f')
    for i, m in enumerate((675, 676, 677)):
        r.set(door - 1 + i, h - 2, (K, m, 'f'))
    for i, m in enumerate((26, 27, 28)):
        r.set(door - 1 + i, h - 1, (K, m, 'f'))
    return r


# ---- Viridian herbalist, cleaned up for 2.3 P4 ---------------------------------------------------
# The frame of HnS's GoldenrodCity_FlowerShop_hns (PokemonDayCare_Hns): the cream wall with its
# window and shelves, flower boxes and tall pots down the sides, the door mat on the last floor
# row and this tileset's own mat bottom (144-146) in the black row.
def flower_room(w, h, door):
    K = 'DAY'
    r = Room(w, h, (K, 648, 'f'))
    top = [641] + [690] * (w - 2) + [643]
    face = [834] + [833] * (w - 2) + [836]
    for x in range(w):
        r.set(x, 0, (K, top[x], 'f')); r.set(x, 1, (K, face[x], 'f')); r.set(x, h - 1, (K, 8, 'f'))
        if 0 < x < w - 1: r.set(x, 2, (K, 658, 'f'))
    r.stamp(2, 0, K, [[812, 813], [820, 821]], 'f')                   # window
    r.stamp(w - 4, 0, K, [[642, 642], [650, 650]], 'f')               # shelves
    r.stamp(0, 2, K, [[837], [828], [822], [737], [745], [689], [697]][:h - 3], 'f')
    r.stamp(w - 1, 2, K, [[838], [822], [737], [745], [823], [688], [696]][:h - 3], 'f')
    for i, m in enumerate((685, 686, 687)):
        r.set(door - 1 + i, h - 2, (K, m, 'f'))
    for i, m in enumerate((144, 145, 146)):
        r.set(door - 1 + i, h - 1, (K, m, 'f'))
    return r


# ---- Celadon rooms, cleaned up for 2.3 P4 ----------------------------------------------------------
# The frame of HnS's CeladonCity_Apartments_1F/2F_hns rooms: the white wall (top, face, the base
# row with its green strip), the shadow column down the left, plants in the corners, the
# mansion's own door mat on the last floor row and its bottom half in the black row.
CEL = {
    'window': [[760], [761], [642]], 'picture': [[696, 697], [704, 705], [642, 642]],
    'glass': [[698, 699], [706, 707], [700, 701]], 'shelf': [[649, 649], [757, 758], [751, 759]],
    'tv': [[651], [659], [642]], 'sofa': [[649, 649, 649], [741, 742, 743], [736, 737, 738]],
}
CEL_TABLE = [[709, 710, 710, 711], [717, 718, 718, 719], [725, 726, 726, 727], [733, 734, 734, 735], [692, 645, 645, 692]]
CEL_DESK = [[661, 662, 663], [669, 670, 671], [677, 678, 679]]
def cel_room2(w, h, door, wall_items=()):
    K = 'CELA'
    r = Room(w, h, (K, 641, 'f'))
    for x in range(w):
        r.set(x, 0, (K, 649, 'f')); r.set(x, 1, (K, 657, 'f')); r.set(x, 2, (K, 642, 'f'))
        r.set(x, h - 1, (K, 8, 'f'))
    for y in range(3, h - 1):
        r.set(0, y, (K, 642, 'f'))
    for x, name in wall_items:
        r.stamp(x, 0, K, CEL[name], 'f')
    r.stamp(0, h - 4, K, [[713], [721]], 'f'); r.stamp(w - 1, h - 4, K, [[712], [720]], 'f')
    for i, m in enumerate((744, 745, 746)):
        r.set(door - 1 + i, h - 2, (K, m, 'f'))
    for i, m in enumerate((26, 27, 28)):
        r.set(door - 1 + i, h - 1, (K, m, 'f'))
    return r


# ---- Saffron Silph Co. rooms, cleaned up for 2.3 P4 --------------------------------------------
# The frame of HnS's SaffronCity_SilphCo_hns lobby: wall top, the face with its pink stripe, the
# base row, the shadow column down the left, Silph's own door mat and its bottom half in the black
# row. Pieces: pictures, the lobby's blue sofas (2 x 3 with their shadow), the glass coffee table
# with chairs, the reception counter and the potted plants.
SILPH_ITEMS = {'picture': [[861], [869], [821]], 'bigpicture': [[862, 863], [870, 871], [821, 821]],
               'plant': [[816], [824], [854]]}
SILPH_SOFA = [[866, 867, 855], [874, 875, 822], [829, 827, 828]]
SILPH_GLASS = [[837, 835, 836, 842], [None, 843, 844, None], [None, 829, 827, 828]]
SILPH_COUNTER = [[872, 873, 873, 873, 873, 883], [880, 881, 881, 881, 881, 882], [829, 827, 827, 827, 827, 828]]
def silph_room2(w, h, door=None, wall_items=()):
    K = 'SILPH'
    r = Room(w, h, (K, 820, 'f'))
    for x in range(w):
        r.set(x, 0, (K, 816, 'f')); r.set(x, 1, (K, 824, 'f')); r.set(x, 2, (K, 821, 'f'))
        r.set(x, h - 1, (K, 8, 'f'))
    for y in range(3, h - 1):
        r.set(0, y, (K, 821, 'f'))
    for x, name in wall_items:
        r.stamp(x, 0, K, SILPH_ITEMS[name], 'f')
    r.stamp(w - 1, h - 3, K, [[845], [853]], 'f')
    if door is not None:
        for i, m in enumerate((938, 939, 940)):
            r.set(door - 1 + i, h - 2, (K, m, 'f'))
        for i, m in enumerate((26, 27, 28)):
            r.set(door - 1 + i, h - 1, (K, m, 'f'))
    return r
