import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-kanto-cerulean-vermilion-viridian-celadon.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
def P(r, x, y, *ids): [r.add(x+i, y, ('PH', m, 't')) for i, m in enumerate(ids) if m is not None]
def S(r, x, y, key, rows, mode='f'): r.stamp(x, y, key, rows, mode)
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)
PET = (90,170,90); ITEM = (150,110,40); STAIR = (60,140,220)
TABLE = [[24, 25], [84, 85]]
def up(r, x): r.stamp(x, 0, 'PH', [[235,236],[243,244],[251,252]]); r.mark(x, 3, "to 2F", STAIR)
def dn(r, x): r.stamp(x, 1, 'PH', [[218,219,220],[226,227,228]], 'f'); r.mark(x+1, 3, "to 1F", STAIR)
def plants(r, *xy): [P(r, x, y, 87) for x, y in xy]

# ---------------- Cerulean (town's own house look) ----------------
a = hl_house(10, 10, door=4, window=5, table=2)
npc(a, 3, 7, "swim coach"); npc(a, 8, 6, "Psyduck", PET); npc(a, 8, 3, "trophies", ITEM)
CA = building('CeruleanCity_hns', (46, 17, 4, 4), "Cerulean A  Swim coach (house by the east trees)", "Misty's old swim coach; tips about Water types and Seafoam. Cerulean houses keep the town's existing look.", [("1F", a)])
a = hl_house(12, 10, door=4, picture=3, window=6, table=3)
npc(a, 2, 7, "berry farmer"); npc(a, 10, 7, "Oddish", PET); npc(a, 7, 8, "berry gift", ITEM)
CB = building('CeruleanCity_hns', (28, 37, 5, 4), "Cerulean B  Berry farmer (south pair, left)", "Grows berries on Route 24/25; gives one a day.", [("1F", a)])
a = hl_house(17, 10, door=8, picture=3, window=7, table=[2, 9])
npc(a, 4, 7, "researcher"); npc(a, 12, 7, "assistant"); npc(a, 15, 4, "hint")
CC = building('CeruleanCity_hns', (33, 37, 7, 4), "Cerulean C  Cerulean Cave field station (south pair, right)", "Wide house, 7 tiles across -> 17 wide. Researchers watching the cave: rumors about what lives at the bottom.", [("1F", a)])

# ---------------- Vermilion: port town -> ship cabin look ----------------
a = ss_room(10, 10, door=5)
S(a, 4, 5, 'SS', [[773, 774, 775], [781, 782, 783]]); [S(a, x, 1, 'SS', [[792, 793], [800, 801]]) for x in (2, 4, 7)]; S(a, 8, 5, 'SS', [[771], [771]])
npc(a, 3, 6, "old sailor"); npc(a, 6, 7, "Wingull", PET); npc(a, 4, 8, "hint")
VE = building('VermilionCity_hns', (36, 1, 4, 4), "Vermilion  Sailors' bunkhouse (yellow roof, north)", "Port town, so the S.S. Aqua cabin tiles: wood deck floor, ship bunks, chart table. Sailors waiting for a ship.", [("1F", a)])

# ---------------- Viridian: green roof + flower boxes -> florist look ----------------
a = club_room(10, 10, door=5)
plants(a, (1, 3), (8, 3), (1, 8), (8, 8)); P(a, 3, 5, 24, 25); P(a, 3, 6, 84, 85)
npc(a, 6, 4, "herbalist"); npc(a, 6, 7, "Bellsprout", PET); npc(a, 2, 4, "herbs", ITEM)
VI = building('ViridianCity_hns', (31, 6, 4, 4), "Viridian  Herbalist (green roof, north)", "Flower boxes outside, so the Fan Club's soft tiles and lots of plants. Sells/gives healing herbs; Viridian Forest hints.", [("1F", a)])

# ---------------- Celadon: four blocks -> Celadon Mansion look ----------------
BIGTABLE = [[709,710,710,711],[717,718,718,719],[725,726,726,727],[733,734,734,735]]
def cel(purpose_npcs, props):
    r = cel_room(10, 12, door=5)
    for x in (1, 8): S(r, x, 9, 'CELA', [[713], [721]])
    for n in purpose_npcs: npc(r, *n)
    props(r); return r
def p1(r): S(r, 1, 0, 'CELA', [[698, 699], [706, 707], [700, 701]]); P(r, 4, 4, 24, 25); P(r, 4, 5, 84, 85); plants(r, (8, 3), (1, 10))
def p2(r): P(r, 2, 3, 115, 116); P(r, 5, 3, 115, 116); [P(r, x, y, 153, 154) for x in (2, 6) for y in (6, 7)]; P(r, 7, 4, 153)
def p3(r): S(r, 6, 0, 'CELA', [[698, 699], [706, 707], [700, 701]]); P(r, 2, 3, 48, 49, 50); S(r, 3, 5, 'CELA', BIGTABLE)
def p4(r): S(r, 2, 0, 'CELA', [[696, 697], [704, 705]]); S(r, 6, 0, 'CELA', [[696, 697], [704, 705]]); P(r, 6, 3, 117); S(r, 2, 5, 'CELA', BIGTABLE)
C1 = building('CeladonCity_hns', (44, 15, 4, 5), "Celadon 1  Perfume maker", "Celadon Mansion tiles (white walls, blue carpet). 4 x 5 outside -> 10 x 12. Gives a sample that's a hint about Erika's gym.", [("1F", cel([(6, 6, "perfumer"), (3, 8, "hint")], p1))])
C2 = building('CeladonCity_hns', (48, 15, 4, 5), "Celadon 2  Department Store stock house", "Boxes and shelves overflowing from the store; a worker swaps a rare item weekly.", [("1F", cel([(5, 4, "stock clerk"), (4, 9, "hint")], p2))])
C3 = building('CeladonCity_hns', (44, 25, 4, 5), "Celadon 3  Game Corner staff dorm", "Off-shift Game Corner workers; one talks about the old Rocket hideout.", [("1F", cel([(8, 5, "dealer"), (6, 10, "hint")], p3))])
C4 = building('CeladonCity_hns', (48, 25, 4, 5), "Celadon 4  Art student's flat", "Paintings on the wall; the student wants to see a certain Pokémon (Smeargle tie-in).", [("1F", cel([(7, 4, "artist"), (7, 7, "Smeargle", PET)], p4))])

for nm, ims, hdr in [("kanto", [CA, CB, CC, VE, VI, C1, C2, C3, C4], ("Kanto: Cerulean, Vermilion, Viridian, Celadon (2.3 P3 mockup, batch 3a)",
        "Same size rule (~2.5 inside per outside tile). None of these is 6+ rows tall, so all are single floors (Celadon's blocks show two window rows but are only 5 rows tall; say if you want them as 2F). Each town gets its own look: Cerulean keeps its houses, Vermilion = ship cabin, Viridian = florist, Celadon = Celadon Mansion. Purposes are my picks."))]:
    column(ims, header=hdr).save(OUT); print(Image.open(OUT).size)
