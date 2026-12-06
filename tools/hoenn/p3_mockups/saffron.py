import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-kanto-saffron.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
def P(r, x, y, *ids): [r.add(x+i, y, ('PH', m, 't')) for i, m in enumerate(ids) if m is not None]
def S(r, x, y, key, rows, mode='f'): r.stamp(x, y, key, rows, mode)
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)
PET = (90,170,90); ITEM = (150,110,40); STAIR = (60,140,220)
DESK = [[866, 867, 855], [874, 875, 822], [829, 827, 828]]
PLANT = [[845], [853]]
def up(r, x): up_stairs(r, x)
def dn(r, x): down_stairs(r, x)
def pics(r, *xs): [S(r, x, 0, 'SILPH', [[861], [869]]) for x in xs]

# P4 cleanup (Dec 6): silph_room2 (the Silph Co. lobby's own frame and furniture, whole), HnS's
# staircases (room.py), and hl_room (HnS's house pieces) with a different look per hut.
# Yellow blocks: 3 window rows, 6 rows tall -> 2 floors, Silph Co. look
a = silph_room2(10, 12, door=5, wall_items=[(2, 'picture'), (4, 'picture')]); up(a, 7)
S(a, 1, 4, 'SILPH', SILPH_SOFA); S(a, 4, 4, 'SILPH', SILPH_SOFA); P(a, 1, 8, 117, 118); P(a, 3, 8, 117, 118)
npc(a, 2, 7, "scientist"); npc(a, 6, 7, "scientist"); npc(a, 4, 9, "hint")
b = silph_room2(10, 10, wall_items=[(2, 'bigpicture')]); dn(b, 6)
P(b, 1, 2, 117, 118); P(b, 4, 2, 117, 118); S(b, 3, 5, 'SILPH', SILPH_GLASS)
npc(b, 4, 4, "Porygon", PET); npc(b, 2, 7, "engineer")
Y1 = building('SaffronCity_hns', (12, 25, 4, 6), "Saffron 1  Silph Co. R&D annex (yellow block, left)", "Three window rows, 6 rows tall -> 2 floors. Silph Co. tiles. 1F lab seating and terminals; 2F the Porygon test room. Talks about the Silph Scope and the Master Ball.", [("1F", a), ("2F lab", b)])

a = silph_room2(12, 12, door=6, wall_items=[(2, 'picture'), (5, 'bigpicture')]); up(a, 9)
for x in (2, 5):
    for y in (5, 8): P(a, x, y, 24, 25); P(a, x, y+1, 84, 85)
npc(a, 7, 4, "teacher"); npc(a, 4, 7, "pupil"); npc(a, 7, 9, "pupil")
b = silph_room2(12, 10, wall_items=[(2, 'plant'), (4, 'bigpicture'), (7, 'plant')]); dn(b, 9)
npc(b, 4, 5, "medium"); npc(b, 6, 6, "Abra", PET); npc(b, 3, 7, "hint")
Y2 = building('SaffronCity_hns', (16, 25, 5, 6), "Saffron 2  Psychic school (yellow block, middle)", "Sabrina's junior class. 1F classroom with desks; 2F an empty meditation room with an Abra that teleports between visits.", [("1F", a), ("2F", b)])

a = silph_room2(12, 12, door=6, wall_items=[(2, 'picture'), (4, 'bigpicture')]); up(a, 9)
S(a, 1, 5, 'SILPH', SILPH_COUNTER); S(a, 1, 8, 'SILPH', SILPH_SOFA)
npc(a, 3, 4, "station clerk"); npc(a, 9, 6, "commuter")
b = silph_room2(12, 10, wall_items=[(2, 'picture')]); dn(b, 9)
P(b, 1, 2, 48, 49, 50); P(b, 4, 5, 24, 25); P(b, 4, 6, 84, 85); S(b, 6, 4, 'SILPH', SILPH_SOFA)
npc(b, 3, 6, "engineer's wife")
Y3 = building('SaffronCity_hns', (22, 25, 5, 6), "Saffron 3  Magnet Train staff building (yellow block, right)", "1F parcel office for the Magnet Train; 2F a train engineer's flat. Times for the train, a Pass hint.", [("1F", a), ("2F flat", b)])

# Green huts: Saffron's existing house look
a = hl_room(10, 12, door=4, wall_items=[(0, 'shelf'), (2, 'fridge'), (3, 'window'), (5, 'picture'), (7, 'drawers')], table=(2, 3))
P(a, 6, 7, 115, 116); P(a, 6, 8, 115, 116)
npc(a, 7, 9, "doll collector"); npc(a, 1, 1, "doll shelf", ITEM)
G1 = building('SaffronCity_hns', (12, 34, 4, 5), "Saffron 4  Doll collector (by the POKéMON CENTER)", "4 x 5 outside -> 10 x 12. Copycat's rival collector; wants a doll you can win elsewhere.", [("1F", a)])
a = hl_room(10, 10, door=4, style='wood', wall_items=[(0, 'cabinet'), (1, 'picture'), (4, 'window'), (7, 'shelf'), (9, 'desk')], table=(2, 3))
npc(a, 3, 7, "old karateka"); npc(a, 8, 6, "Machop", PET)
G2 = building('SaffronCity_hns', (21, 35, 4, 4), "Saffron 5  Retired dojo master (by the POKéMON CENTER)", "The dojo's old master, who lost to Sabrina's gym long ago. Fighting-type stories.", [("1F", a)])
a = hl_room(10, 10, door=4, wall_items=[(0, 'shelf'), (2, 'window'), (4, 'clock'), (5, 'picture'), (7, 'drawers')], table=(2, 3))
npc(a, 3, 7, "Silph worker"); npc(a, 7, 7, "kid")
G3 = building('SaffronCity_hns', (13, 41, 4, 4), "Saffron 6  Silph worker's family (south row, left)", "Remembers the Rocket takeover of Silph Co.; a hint NPC.", [("1F", a)])
a = hl_room(10, 10, door=4, style='wood', wall_items=[(0, 'shelf'), (2, 'cabinet'), (3, 'window'), (6, 'picture'), (8, 'fridge'), (9, 'desk')], table=(2, 3))
npc(a, 3, 7, "psychic girl"); npc(a, 8, 6, "Natu", PET)
G4 = building('SaffronCity_hns', (17, 41, 4, 4), "Saffron 7  Psychic girl's family (south row, middle)", "She 'guesses' what's in your party (reads your lead Pokémon).", [("1F", a)])
a = hl_room(10, 10, door=4, wall_items=[(0, 'shelf'), (2, 'fridge'), (3, 'picture'), (5, 'window'), (7, 'drawers')], table=(2, 3))
npc(a, 3, 7, "news reporter"); npc(a, 7, 7, "hint")
G5 = building('SaffronCity_hns', (21, 41, 4, 4), "Saffron 8  Reporter's house (south row, right)", "A Radio Tower reporter working in Kanto; talks about news from Johto and Hoenn.", [("1F", a)])

column([Y1, Y2, Y3, G1, G2, G3, G4, G5], header=("Saffron (2.3 P3 mockup, batch 3b)",
    "The survey's Saffron group is 8 buildings: 3 tall yellow blocks (Silph Co. look, 2 floors each) and 5 green huts (Saffron's own house look). Same size rule; purposes are my picks.")).save(OUT)
print(Image.open(OUT).size)
