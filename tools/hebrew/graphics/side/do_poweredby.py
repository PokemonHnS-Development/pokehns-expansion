from kit import *
from check import check
import struct
P = 'graphics/expansion_intro/powered_by.png'
M = 'graphics/expansion_intro/powered_by.bin'
f = load_head(P)
# The boot screen's POWERED BY, above the PRET x RHH logos (expansion_intro.c, BG3). The sheet is
# 12 tiles: 0 black (5), 1 clear (0), 2-11 the letters. powered_by.bin places them on map row 4,
# columns 9-20 as 2 3 4 5 6 7 6 8 0 9 10 11: tile 6 is drawn twice and the word space is the black
# tile 0, so no other word fits these tiles. English: 7-px letters with 2-px stems and 1-px bars,
# 5 rows (2..6) shaded 1, 1, 3, 4, 4 from the top, x 79-160, centred on the screen.
# Hebrew: מבוסס על in the 5-row letters of the title screen's לוחצים (B5: W4_7 strokes, stems
# doubled) with the same shading, centred where the English is; lamed's ascender on rows 0-1 takes
# the top shade. The map gives the word's columns one tile each, in order, and the other columns of
# row 4 the black tile; tiles left unused are black.
heb.derive('W4_7', 5, True, name='B5')
SHADE = {0: 1, 1: 1, 2: 1, 3: 1, 4: 3, 5: 4, 6: 4}
BLACK, ROW, CENTRE = 5, 4, 119.5
m = lay('מבוסס על', 'B5', 2, asc=2, desc=0, space=6)
x0 = int(round(CENTRE - (width(m) - 1) / 2.0))
x1 = x0 + width(m) - 1
cols = list(range(x0 // 8, x1 // 8 + 1))
assert len(cols) <= 10, cols

d = gpaths.english(M)
ents = list(struct.unpack('<%dH' % (len(d) // 2), d))
assert [e & 0x3FF for e in ents[ROW * 32 + 9:ROW * 32 + 21]] == [2, 3, 4, 5, 6, 7, 6, 8, 0, 9, 10, 11]
assert [e & 0x3FF for e in ents[ROW * 32:ROW * 32 + 9]] == [0] * 9 and ents[ROW * 32 + 21:ROW * 32 + 30] == [0] * 9
for c in range(9, 21):
    ents[ROW * 32 + c] = 0
for i, c in enumerate(cols):
    ents[ROW * 32 + c] = 2 + i
with open(gpaths.write_target(M), 'wb') as out:
    out.write(struct.pack('<%dH' % len(ents), *ents))

for t in range(2, 12):
    for y in range(8):
        for x in range(8):
            f.put(t * 8 + x, y, BLACK)
s = TileStrip(f, [[2 + i for i in range(len(cols))]])
draw.paint(s, m, x0 - cols[0] * 8, 0, lambda px, py, r: SHADE[py])
s.put_back()
print('POWERED BY מבוסס על', width(m), 'px, screen x', x0, x1, '; map row 4 columns', cols[0], cols[-1])
print(save_and_pair(f, P, 8))

e, g = load_head(P), load(P)
ok, a, b, ac, bc = check(P)
used = lambda im: {im.get(x, y) for y in range(im.height) for x in range(im.width)}
moved = {(x, y) for y in range(g.height) for x in range(g.width) if g.get(x, y) != e.get(x, y)}
assert ok and g.palette == e.palette and used(g) <= used(e), (ok, a, b, ac, bc)
assert all(x >= 16 for x, y in moved), 'tiles 0 and 1 changed'
print('pixel rules OK: size, depth, palette and chunks as English; indices', sorted(used(g)),
      '; changed', len(moved), 'px, all in tiles 2-11; map: row 4 only')
