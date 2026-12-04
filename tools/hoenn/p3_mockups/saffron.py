import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-kanto-saffron.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
def P(r, x, y, *ids): [r.add(x+i, y, ('PH', m, 't')) for i, m in enumerate(ids) if m is not None]
def S(r, x, y, key, rows, mode='f'): r.stamp(x, y, key, rows, mode)
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)
PET = (90,170,90); ITEM = (150,110,40); STAIR = (60,140,220)
DESK = [[866, 867, 855], [874, 875, 822], [829, 827, 828]]
PLANT = [[845], [853]]
def up(r, x): r.stamp(x, 0, 'PH', [[235,236],[243,244],[251,252]]); r.mark(x, 3, "to 2F", STAIR)
def dn(r, x): r.stamp(x, 1, 'PH', [[218,219,220],[226,227,228]], 'f'); r.mark(x+1, 3, "to 1F", STAIR)
def pics(r, *xs): [S(r, x, 0, 'SILPH', [[861], [869]]) for x in xs]

# Yellow blocks: 3 window rows, 6 rows tall -> 2 floors, Silph Co. look
a = silph_room(10, 12, door=5); up(a, 7); pics(a, 2, 4)
S(a, 1, 4, 'SILPH', DESK); S(a, 5, 4, 'SILPH', DESK); P(a, 1, 8, 117, 118); S(a, 8, 9, 'SILPH', PLANT)
npc(a, 2, 7, "scientist"); npc(a, 6, 7, "scientist"); npc(a, 4, 10, "hint")
b = silph_room(10, 10); dn(b, 7); S(b, 1, 3, 'SILPH', DESK); P(b, 4, 3, 117, 118); npc(b, 4, 6, "Porygon", PET); npc(b, 2, 7, "engineer")
Y1 = building('SaffronCity_hns', (12, 25, 4, 6), "Saffron 1  Silph Co. R&D annex (yellow block, left)", "Three window rows, 6 rows tall -> 2 floors. Silph Co. tiles. 1F lab seating and terminals; 2F the Porygon test room. Talks about the Silph Scope and the Master Ball.", [("1F", a), ("2F lab", b)])

a = silph_room(12, 12, door=6); up(a, 9); pics(a, 2, 5)
for x in (2, 5):
    for y in (5, 8): P(a, x, y, 24, 25); P(a, x, y+1, 84, 85)
npc(a, 7, 4, "teacher"); npc(a, 4, 7, "pupil"); npc(a, 7, 9, "pupil"); S(a, 10, 9, 'SILPH', PLANT)
b = silph_room(12, 10); dn(b, 9); npc(b, 4, 5, "medium"); npc(b, 6, 6, "Abra", PET); npc(b, 3, 8, "hint")
S(b, 1, 8, 'SILPH', PLANT); S(b, 10, 8, 'SILPH', PLANT)
Y2 = building('SaffronCity_hns', (16, 25, 5, 6), "Saffron 2  Psychic school (yellow block, middle)", "Sabrina's junior class. 1F classroom with desks; 2F an empty meditation room with an Abra that teleports between visits.", [("1F", a), ("2F", b)])

a = silph_room(12, 12, door=6); up(a, 9); pics(a, 3)
for x in range(1, 7): P(a, x, 5, 153 if x % 2 else 154)
S(a, 2, 7, 'SILPH', DESK); npc(a, 6, 8, "station clerk"); npc(a, 9, 6, "commuter"); S(a, 1, 9, 'SILPH', PLANT)
b = silph_room(12, 10); dn(b, 9); P(b, 2, 3, 48, 49, 50); P(b, 3, 5, 24, 25); P(b, 3, 6, 84, 85); npc(b, 7, 6, "engineer's wife"); S(b, 10, 7, 'SILPH', PLANT)
Y3 = building('SaffronCity_hns', (22, 25, 5, 6), "Saffron 3  Magnet Train staff building (yellow block, right)", "1F parcel office for the Magnet Train; 2F a train engineer's flat. Times for the train, a Pass hint.", [("1F", a), ("2F flat", b)])

# Green huts: Saffron's existing house look
a = hl_house(10, 12, door=4, window=5, table=2); npc(a, 7, 9, "doll collector"); npc(a, 3, 9, "Clefairy doll", ITEM)
G1 = building('SaffronCity_hns', (12, 34, 4, 5), "Saffron 4  Doll collector (by the POKéMON CENTER)", "4 x 5 outside -> 10 x 12. Copycat's rival collector; wants a doll you can win elsewhere.", [("1F", a)])
a = hl_house(10, 10, door=4, picture=4, table=2); npc(a, 3, 7, "old karateka"); npc(a, 8, 6, "Machop", PET)
G2 = building('SaffronCity_hns', (21, 35, 4, 4), "Saffron 5  Retired dojo master (by the POKéMON CENTER)", "The dojo's old master, who lost to Sabrina's gym long ago. Fighting-type stories.", [("1F", a)])
a = hl_house(10, 10, door=4, window=5, table=2); npc(a, 3, 7, "Silph worker"); npc(a, 7, 7, "kid")
G3 = building('SaffronCity_hns', (13, 41, 4, 4), "Saffron 6  Silph worker's family (south row, left)", "Remembers the Rocket takeover of Silph Co.; a hint NPC.", [("1F", a)])
a = hl_house(10, 10, door=4, picture=3, table=2); npc(a, 3, 7, "psychic girl"); npc(a, 8, 6, "Natu", PET)
G4 = building('SaffronCity_hns', (17, 41, 4, 4), "Saffron 7  Psychic girl's family (south row, middle)", "She 'guesses' what's in your party (reads your lead Pokémon).", [("1F", a)])
a = hl_house(10, 10, door=4, window=4, table=2); npc(a, 3, 7, "news reporter"); npc(a, 7, 7, "hint")
G5 = building('SaffronCity_hns', (21, 41, 4, 4), "Saffron 8  Reporter's house (south row, right)", "A Radio Tower reporter working in Kanto; talks about news from Johto and Hoenn.", [("1F", a)])

column([Y1, Y2, Y3, G1, G2, G3, G4, G5], header=("Saffron (2.3 P3 mockup, batch 3b)",
    "The survey's Saffron group is 8 buildings: 3 tall yellow blocks (Silph Co. look, 2 floors each) and 5 green huts (Saffron's own house look). Same size rule; purposes are my picks.")).save(OUT)
print(Image.open(OUT).size)
