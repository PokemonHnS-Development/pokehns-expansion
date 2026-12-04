import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-olivine-harbor.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
STAIRS_UP = [[235,236],[243,244],[251,252]]   # Johto_Building primary, top layer
STAIRS_DN = [[218,219,220],[226,227,228]]
BED = [[966,967],[974,975],[982,983]]                    # lighthouse bed
RUG_TABLE = [[944,945,945,945,946],[947,76,77,75,927],[947,84,85,78,927],[948,949,949,949,935]]
def up(r, x): r.stamp(x+1, 1, 'PH', STAIRS_UP); r.mark(x+1, 4, "to 2F", (60,140,220))
def dn(r, x): r.stamp(x, 3, 'LH', [[720,721,722],[728,729,730],[736,737,738]], 'f' if r.c[5][5][0][0]=='LH' else 't'); r.mark(x+1, 6, "to 1F", (60,140,220))
def P(r, x, y, *ids): [r.add(x+i, y, ('PH', m, 't')) for i, m in enumerate(ids)]
def L(r, x, y, *ids): [r.set(x+i, y, ('LH', m, 'f')) for i, m in enumerate(ids) if m is not None]
def Lt(r, x, y, *ids): [r.add(x+i, y, ('LH', m, 't')) for i, m in enumerate(ids) if m is not None]
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)

# 1 Harbor office -------------------------------------------------
a = port_room(10, 12, windows=(2, 4), door=5)
up(a, 7)
for x in range(1, 6): Lt(a, x, 4, 800 if x == 1 else 802 if x == 5 else 801)  # front counter
L(a, 1, 1, 885, 886, 887)                       # schedule board on the back wall
npc(a, 3, 3, "clerk"); Lt(a, 1, 3, 796)
for x in (1, 2): a.set(x, 7, ('PORT', 646, 'f'))  # waiting benches
for x in (1, 2): a.set(x, 9, ('PORT', 646, 'f'))
npc(a, 7, 7, "sailor"); Lt(a, 8, 10, 787); Lt(a, 1, 10, 787); P(a, 8, 5, 153); P(a, 8, 6, 154)
b = port_room(10, 10, windows=(2, 3, 5)); dn(b, 7)
for x, m in zip(range(1, 4), (797, 798, 799)): Lt(b, x, 3, m)
Lt(b, 4, 3, 805); Lt(b, 5, 3, 806)
P(b, 2, 6, 24, 25); P(b, 2, 7, 84, 85); npc(b, 3, 4, "radio op"); npc(b, 6, 7, "hint")
Lt(b, 8, 8, 796); Lt(b, 1, 8, 852); Lt(b, 1, 7, 852)
B1 = building('OlivineCity_hns', (1, 10, 4, 6), "1  Harbor office", "Industrial (port building's concrete + red wall). 1F counter, schedule board, waiting benches. 2F radio room with the lighthouse's radar sets.",
              [("1F", a), ("2F radio room", b)])

# 2 Sailor's family home ------------------------------------------
a = lh_room(10, 12, windows=(3,), door=5); up(a, 6)
P(a, 2, 3, 48, 49, 50); P(a, 2, 2, 96)            # kitchen run
a.stamp(2, 6, 'LH', RUG_TABLE, 'f'); npc(a, 7, 8, "kid"); npc(a, 3, 5, "mom")
Lt(a, 8, 10, 787); P(a, 2, 10, 117); r = a
b = lh_room(10, 10, windows=(2,)); dn(b, 6)
b.stamp(2, 3, 'LH', BED, 'f'); b.stamp(4, 3, 'LH', BED, 'f'); npc(b, 7, 6, "Wingull", (90,170,90))
P(b, 2, 7, 115, 116); Lt(b, 8, 8, 787)
B2 = building('OlivineCity_hns', (5, 10, 4, 6), "2  Sailor's family home", "Home (lighthouse's brick floor, purple walls, arched windows). 1F kitchen + family table. 2F kids' bunks, Wingull pet.",
              [("1F", a), ("2F bedroom", b)])

# 3 Retired captain ------------------------------------------------
a = lh_room(10, 12, windows=(2, 5), door=5); up(a, 7)
for x in range(2, 6): P(a, x, 3, 115 if x % 2 == 0 else 116)   # bookshelves
a.stamp(2, 6, 'LH', RUG_TABLE, 'f'); npc(a, 4, 5, "captain")
Lt(a, 8, 9, 804); Lt(a, 1, 10, 787); P(a, 8, 6, 54)
b = lh_room(10, 10, windows=(2, 5)); dn(b, 7)
b.stamp(2, 3, 'LH', BED, 'f'); Lt(b, 5, 3, 797); npc(b, 5, 4, "telescope", (150,110,40))
P(b, 4, 7, 117); Lt(b, 7, 7, 787)
B3 = building('OlivineCity_hns', (9, 10, 4, 6), "3  Retired captain", "Home. 1F study: bookshelves, chart table, the captain rates your Pokemon. 2F bedroom with a telescope at the window.",
              [("1F", a), ("2F bedroom", b)])

# 4 Fishing tackle shop --------------------------------------------
a = port_room(10, 12, windows=(3, 5), door=5); up(a, 7)
for x in range(1, 5): Lt(a, x, 5, 800 if x == 1 else 802 if x == 4 else 801)
npc(a, 2, 4, "clerk")
for y in (8, 9): Lt(a, 1, y, 852); Lt(a, 2, y, 853)
for y in (8, 9): Lt(a, 6, y, 853); Lt(a, 7, y, 854)
P(a, 1, 3, 153, 154); Lt(a, 8, 10, 787)
b = port_room(10, 10, windows=(2,)); dn(b, 7)
for x in range(1, 6): P(b, x, 4, 153 if x % 2 else 154); P(b, x, 5, 154 if x % 2 else 153)
for y in (7, 8): Lt(b, 1, y, 768); Lt(b, 2, y, 769); Lt(b, 3, y, 770)
npc(b, 6, 7, "stock boy")
B4 = building('OlivineCity_hns', (26, 10, 4, 6), "4  Fishing tackle shop", "Industrial. 1F shop counter (small mart: Net/Dive/Lure Balls) and metal racks. 2F stock room with crates.",
              [("1F", a), ("2F stock room", b)])

# 5 Shipwright's workshop ------------------------------------------
a = port_room(10, 12, windows=(2, 3, 5), door=5); up(a, 7)
for x in range(1, 7): Lt(a, x, 3, (760, 761, 762, 768, 769, 770)[x-1])   # tool racks on back wall
for x in range(2, 6):
    for y in (6, 7): P(a, x, y, 153 if (x + y) % 2 else 154)            # hull timber stack
npc(a, 3, 8, "shipwright"); npc(a, 7, 9, "worker")
Lt(a, 1, 10, 805); Lt(a, 2, 10, 806)
b = port_room(10, 10, windows=(2, 4)); dn(b, 7)
P(b, 2, 4, 24, 25); P(b, 2, 5, 84, 85); P(b, 5, 4, 117); Lt(b, 1, 3, 885, 886)
npc(b, 3, 6, "foreman"); Lt(b, 8, 8, 796)
B5 = building('OlivineCity_hns', (30, 10, 4, 6), "5  Shipwright's workshop", "Industrial. 1F open floor: tool racks, timber stack, workers talk lighthouse + Amphy. 2F drafting office.",
              [("1F", a), ("2F office", b)])

# 6 Lighthouse keeper's family -------------------------------------
a = lh_room(10, 12, windows=(3,), door=5); up(a, 7)
P(a, 2, 3, 48, 49, 50); a.stamp(2, 6, 'LH', RUG_TABLE, 'f')
L(a, 6, 3, 788); npc(a, 5, 5, "keeper"); npc(a, 7, 9, "daily item", (150,110,40))
Lt(a, 8, 10, 787); P(a, 2, 10, 117)
b = lh_room(10, 10, windows=(3,)); dn(b, 7)
b.stamp(2, 3, 'LH', BED, 'f'); b.stamp(4, 3, 'LH', BED, 'f'); P(b, 2, 7, 115, 116); Lt(b, 7, 7, 787)
npc(b, 5, 7, "daughter")
B6 = building('OlivineCity_hns', (34, 10, 4, 6), "6  Lighthouse keeper's family", "Home. 1F family room with a lighthouse statue piece; Jasmine/Amphy lines + daily item. 2F bedroom.",
              [("1F", a), ("2F bedroom", b)])

sheet = column([B1, B2, B3, B4, B5, B6], header=("Olivine City: six harbor buildings (2.3 P3 mockup, batch 1)",
    "Outside 4 x 6 tiles each (3-row roof + window band = tall) -> 1F 10 x 12 + 2F 10 x 10. Size rule: ~2.5 interior tiles per outside tile.\nTall buildings (6+ rows) get stairs and a 2F. Red tags = NPCs, blue = stairs. Tiles are the game's own (port, lighthouse, house furniture)."))
sheet.save(OUT); print(sheet.size)
