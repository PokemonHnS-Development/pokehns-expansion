import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-ecruteak-cianwood.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
def P(r, x, y, *ids, k='TH'): [r.add(x+i, y, (k, m, 't')) for i, m in enumerate(ids) if m is not None]
def T(r, x, y, *ids): [r.set(x+i, y, ('TH', m, 'f')) for i, m in enumerate(ids) if m is not None]
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)
PET = (90,170,90); ITEM = (150,110,40); STAIR = (60,140,220)
LOWTABLE = [[804, 805], [802, 803]]
def up(r, x, k='TH'): r.stamp(x, 0, k, [[235,236],[243,244],[251,252]]); r.mark(x, 3, "to 2F", STAIR)
def dn(r, x): r.stamp(x, 1, 'PH', [[218,219,220],[226,227,228]], 'f'); r.mark(x+1, 3, "to 1F", STAIR)

# A dance teacher (2.0 part 9, already open, generic house today) ----------
a = th_room(10, 10, door=5, sections=4)
tatami(a, 5, 4, 4, 3, cushions=[(1, 1), (2, 1)])          # where students wait
for x, y in ((2, 4), (2, 6)): npc(a, x, y, "student")
npc(a, 3, 5, "teacher"); npc(a, 6, 3, "Eevee", PET); npc(a, 8, 8, "Eevee", PET)
T(a, 1, 3, 778); T(a, 8, 3, 778); a.stamp(1, 7, 'TH', LOWTABLE, 't')
A = building('EcruteakCity_hns', (56, 22, 4, 4), "A  Kimono dance teacher's house (rebuild)", "Opened in 2.0 part 9 as a plain house; becomes a dance room. Bare wood floor to dance on, a tatami corner for students waiting, bonsai, Eevee pets.",
             [("1F practice room", a)])

# B big house, two-tier roof -> tea house with family upstairs -------------
a = th_room(15, 10, door=7)
tatami(a, 2, 4, 5, 4, cushions=[(1, 1), (3, 1), (1, 2), (3, 2)]); a.stamp(3, 5, 'TH', LOWTABLE, 't')
tatami(a, 8, 4, 5, 4, cushions=[(1, 1), (3, 1), (1, 2), (3, 2)]); a.stamp(9, 5, 'TH', LOWTABLE, 't')
up(a, 12); npc(a, 7, 4, "tea master"); npc(a, 3, 8, "guest"); npc(a, 11, 8, "hint")
T(a, 1, 3, 778)
b = th_room(15, 8); dn(b, 11)
tatami(b, 2, 3, 6, 4, cushions=[(4, 1), (1, 3)]); b.stamp(2, 4, 'TH', LOWTABLE, 't')  # P4 step 2: the lighthouse bed can't share a map with theater tiles
npc(b, 6, 5, "grandma"); T(b, 9, 6, 780); P(b, 12, 6, 115, 116, k='PH')
B = building('EcruteakCity_hns', (18, 29, 6, 5), "B  Tea house (new door)", "Biggest house, two-tier roof = 2 floors. 1F two tatami tea rooms with low tables; 2F the owner's family room (a low table and cushions; the bed was the lighthouse's tile and was dropped when the room was built).",
             [("1F tea room", a), ("2F family room", b)])

# C calligraphy school ------------------------------------------------------
a = th_room(12, 10, door=6, sections=5)
for x in (2, 5, 8):
    for y in (4, 7): a.stamp(x, y, 'TH', LOWTABLE, 't'); npc(a, x, y+2, "pupil") if y == 4 else None
npc(a, 6, 3, "sensei"); T(a, 10, 3, 778); T(a, 10, 8, 780)
C = building('EcruteakCity_hns', (27, 29, 5, 4), "C  Calligraphy school (new door)", "Low writing desks in rows facing the sensei. Pupils write Pokemon names; one hints at Unown in the Ruins of Alph.",
             [("1F", a)])

# D lantern maker -------------------------------------------------------------
a = th_room(12, 10, door=6, sections=5)
for x in (2, 3, 4): T(a, x, 3, 759)                       # lanterns on the shelf row
a.stamp(7, 4, 'TH', LOWTABLE, 't'); npc(a, 6, 5, "lantern maker"); npc(a, 9, 5, "apprentice")
tatami(a, 2, 6, 3, 2); T(a, 10, 3, 778); npc(a, 3, 6, "lanterns", ITEM); npc(a, 9, 8, "hint")
D = building('EcruteakCity_hns', (46, 44, 5, 4), "D  Lantern maker (new door)", "Workshop for the lanterns of the evening dance festival (P6): lanterns on the back shelf, a work table, tatami corner for finished stock.",
             [("1F", a)])

# E thatched hut ------------------------------------------------------------
a = barn_room(20, 8, door=16)
a.stamp(1, 1, 'BARN', [[704, 705, 706, 707], [712, 713, 714, 715], [720, 721, 722, 723], [728, 729, None, None]], 'f')
P(a, 11, 3, 48, 49, 50, k='PH'); P(a, 7, 4, 24, 25, k='PH'); P(a, 7, 5, 84, 85, k='PH')
npc(a, 9, 5, "old woodsman"); npc(a, 13, 6, "Hoothoot", PET); P(a, 18, 3, 87, k='PH')
E = building('EcruteakCity_hns', (2, 52, 8, 3), "E  Woodsman's hut (fake door -> real)", "The hut by the trees: an earth mound 8 x 3 outside, so one long, low room with no stairs. Hay, a stove, a table; he knows the Burned Tower from before the fire.",
             [("1F", a)])

# F Cianwood cliff house -------------------------------------------------------
a = from_layout('CianwoodHouse3_hns', 'HL', [0,1,2,3,4,5,6,7,8,10], [0,1,2,3,4,5,6,8,9])
npc(a, 1, 6, "shell man"); npc(a, 8, 6, "Corsola", PET); npc(a, 7, 2, "shells", ITEM)
F = building('CianwoodCity_hns', (12, 49, 4, 3), "F  Cianwood cliff house (new door)", "Small blue-roof house by the cliff, same look as Cianwood's other houses. A shell collector who trades stories for the shells you've found.",
             [("1F", a)])

sheet = column([A, B, C, D, E, F], header=("Ecruteak + Cianwood (2.3 P3 mockup, batch 2)",
    "Ecruteak rooms use the theater/sage-office tiles: paper screens, wood floor, tatami, cushions, bonsai. Size rule as batch 1 (~2.5 inside per outside tile).\nOnly B is tall (two-tier roof) so it alone gets a 2F. B-F are P4's buildings with no door today: the purposes are my picks, change any."))
sheet.save(OUT); print(sheet.size)
