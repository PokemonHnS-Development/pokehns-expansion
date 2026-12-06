import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-kanto-cerulean-vermilion-viridian-celadon.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
def P(r, x, y, *ids): [r.add(x+i, y, ('PH', m, 't')) for i, m in enumerate(ids) if m is not None]
def S(r, x, y, key, rows, mode='f'): r.stamp(x, y, key, rows, mode)
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)
PET = (90,170,90); ITEM = (150,110,40); STAIR = (60,140,220)
TABLE = [[24, 25], [84, 85]]
def up(r, x): up_stairs(r, x)
def dn(r, x): down_stairs(r, x)
def plants(r, *xy): [P(r, x, y, 87) for x, y in xy]

# ---------------- Cerulean (town's own house look) ----------------
# P4 cleanup (Dec 6): hl_room (HnS's own house pieces, whole), a different look per house.
a = hl_room(10, 10, door=4, style='wood', wall_items=[(0, 'shelf'), (2, 'picture'), (5, 'window'), (7, 'fridge'), (8, 'desk'), (9, 'cabinet')], table=(2, 3))
npc(a, 3, 7, "swim coach"); npc(a, 8, 6, "Psyduck", PET); npc(a, 1, 1, "trophies", ITEM)
CA = building('CeruleanCity_hns', (46, 17, 4, 4), "Cerulean A  Swim coach (house by the east trees)", "Misty's old swim coach; tips about Water types and Seafoam. Cerulean houses keep the town's existing look.", [("1F", a)])
a = hl_room(12, 10, door=4, wall_items=[(0, 'shelf'), (2, 'fridge'), (3, 'picture'), (6, 'window'), (9, 'drawers')], table=(3, 3))
P(a, 1, 3, 87); P(a, 10, 3, 87); P(a, 10, 4, 87)            # berry plants in pots
npc(a, 2, 7, "berry farmer"); npc(a, 10, 7, "Oddish", PET); npc(a, 1, 1, "berry jars", ITEM)
CB = building('CeruleanCity_hns', (28, 37, 5, 4), "Cerulean B  Berry farmer (south pair, left)", "Grows berries on Route 24/25; gives one a day.", [("1F", a)])
a = hl_room(17, 10, door=8, style='wood', wall_items=[(0, 'shelf'), (2, 'cabinet'), (3, 'picture'), (6, 'window'), (13, 'shelf'), (15, 'desk'), (16, 'cabinet')], table=(1, 3))
P(a, 9, 2, 117, 118); P(a, 11, 2, 117, 118)                # monitoring desks against the wall
npc(a, 4, 7, "researcher"); npc(a, 10, 3, "assistant"); npc(a, 14, 5, "hint")
CC = building('CeruleanCity_hns', (33, 37, 7, 4), "Cerulean C  Cerulean Cave field station (south pair, right)", "Wide house, 7 tiles across -> 17 wide. Researchers watching the cave: rumors about what lives at the bottom.", [("1F", a)])

# ---------------- Vermilion: port town -> ship cabin look ----------------
a = ss_room(10, 10, door=5)
# P4 cleanup (Dec 6): bunks are the captain's room's own bed (one wide, on the wall's base row),
# the chart table sits clear of them, chairs by the right wall as in the captain's room.
for x in (2, 4, 6, 8): S(a, x, 2, 'SS', [[793], [801]])
S(a, 4, 1, 'SS', [[755, 756]])                                 # the sea chart on the wall
S(a, 3, 5, 'SS', [[773, 774, 775], [781, 782, 783]]); S(a, 8, 6, 'SS', [[771], [771]])
npc(a, 2, 6, "old sailor"); npc(a, 6, 7, "Wingull", PET); npc(a, 4, 8, "hint")
VE = building('VermilionCity_hns', (36, 1, 4, 4), "Vermilion  Sailors' bunkhouse (yellow roof, north)", "Port town, so the S.S. Aqua cabin tiles: wood deck floor, ship bunks, chart table. Sailors waiting for a ship.", [("1F", a)])

# ---------------- Viridian: green roof + flower boxes -> florist look ----------------
# P4 cleanup (Dec 6): flower_room, the frame of HnS's Goldenrod flower shop (same tileset):
# flower boxes along the walls, potted plants, the shop's counter table.
a = flower_room(10, 10, door=5)
S(a, 3, 4, 'DAY', [[669, 670, 671], [677, 678, 679]])          # the herbalist's work table
S(a, 6, 6, 'DAY', [[828, 830, 831], [822, 823, 822]])          # herb boxes
npc(a, 4, 3, "herbalist"); npc(a, 2, 6, "Bellsprout", PET); npc(a, 1, 1, "herbs", ITEM)
VI = building('ViridianCity_hns', (31, 6, 4, 4), "Viridian  Herbalist (green roof, north)", "Flower boxes outside, so the Fan Club's soft tiles and lots of plants. Sells/gives healing herbs; Viridian Forest hints.", [("1F", a)])

# ---------------- Celadon: four blocks -> Celadon Mansion look ----------------
# P4 cleanup (Dec 6): cel_room2, the Celadon Mansion's own room frame, with its own furniture
# (glass cases, bookshelves, the octagonal table with stools, desks, sofa, TV) placed whole.
def cel(purpose_npcs, wall_items, props):
    r = cel_room2(10, 12, door=5, wall_items=wall_items)
    for n in purpose_npcs: npc(r, *n)
    props(r); return r
def p1(r): S(r, 3, 4, 'CELA', CEL_TABLE)                                       # perfumer: tasting table
def p2(r): [P(r, x, y, 153, 154) for x in (2, 6) for y in (5, 6)]; P(r, 4, 8, 153, 154)   # stock: crates
def p3(r): S(r, 1, 5, 'CELA', CEL_DESK[1:]); S(r, 6, 5, 'CELA', CEL_DESK[1:])        # dorm: two desks
def p4(r): S(r, 3, 4, 'CELA', CEL_TABLE)                                       # art student: work table
C1 = building('CeladonCity_hns', (44, 15, 4, 5), "Celadon 1  Perfume maker", "Celadon Mansion tiles (white walls, blue carpet). 4 x 5 outside -> 10 x 12. Gives a sample that's a hint about Erika's gym.", [("1F", cel([(7, 6, "perfumer"), (2, 9, "hint")], [(1, 'glass'), (3, 'glass'), (6, 'window'), (7, 'picture')], p1))])
C2 = building('CeladonCity_hns', (48, 15, 4, 5), "Celadon 2  Department Store stock house", "Boxes and shelves overflowing from the store; a worker swaps a rare item weekly.", [("1F", cel([(5, 4, "stock clerk"), (7, 9, "hint")], [(1, 'shelf'), (3, 'shelf'), (6, 'shelf'), (8, 'tv')], p2))])
C3 = building('CeladonCity_hns', (44, 25, 4, 5), "Celadon 3  Game Corner staff dorm", "Off-shift Game Corner workers; one talks about the old Rocket hideout.", [("1F", cel([(4, 6, "dealer"), (7, 9, "hint")], [(1, 'window'), (3, 'sofa'), (7, 'tv'), (8, 'window')], p3))])
C4 = building('CeladonCity_hns', (48, 25, 4, 5), "Celadon 4  Art student's flat", "Paintings on the wall; the student wants to see a certain Pokémon (Smeargle tie-in).", [("1F", cel([(7, 5, "artist"), (2, 6, "Smeargle", PET)], [(1, 'picture'), (4, 'picture'), (7, 'picture')], p4))])

for nm, ims, hdr in [("kanto", [CA, CB, CC, VE, VI, C1, C2, C3, C4], ("Kanto: Cerulean, Vermilion, Viridian, Celadon (2.3 P3 mockup, batch 3a)",
        "Same size rule (~2.5 inside per outside tile). None of these is 6+ rows tall, so all are single floors (Celadon's blocks show two window rows but are only 5 rows tall; say if you want them as 2F). Each town gets its own look: Cerulean keeps its houses, Vermilion = ship cabin, Viridian = florist, Celadon = Celadon Mansion. Purposes are my picks."))]:
    column(ims, header=hdr).save(OUT); print(Image.open(OUT).size)
