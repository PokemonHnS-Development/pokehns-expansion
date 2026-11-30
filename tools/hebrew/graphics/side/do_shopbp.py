from kit import *
from check import check
P = 'graphics/shop/bp.png'
f = load_head(P)
# The Battle Points marts' label: a 32x16 sprite over the top-left corner of the box that shows the
# player's BP (AddBPLabelObject, src/money.c). English BP: yellow letters (rows 4-5 index 14, 6-7
# index 12, 8 index 13) on a dark plate (6) that is the 8-way outline of the letters, from x 3.
# Hebrew נ”ק, the abbreviation the BP amounts print, in the letters and colours of the MONEY label
# beside it (graphics/shop/money.png, coreui/make_coreui.py): the 5-row C5 letters of
# coreui/coreui_mini_designs.txt, a 1-px gap, the same gradient, with the qof's stem one row below.
# The plate starts where the English one does, so the tag keeps its place on the frame's corner,
# and the wider word grows to the right over the empty box.
QOF = ['####', '...#', '#..#', '#.#.', '#...', '#...']
GERSHAYIM = ['#.#', '#.#', '...', '...', '...', '...']
NUN = ['.#.', '..#', '..#', '..#', '###', '...']
m = [q + '.' + g + '.' + n for q, g, n in zip(QOF, GERSHAYIM, NUN)]
PLATE, X, Y = 6, 4, 4
GRAD = {4: 14, 5: 14, 6: 12, 7: 12, 8: 13, 9: 13}
draw.fill(f, 0, 2, 31, 11, 0)
draw.paint(f, m, X, Y, lambda px, py, r: GRAD[py], outline=PLATE, outline_diag=PLATE)
print('BP נ”ק', width(m))
print(save_and_pair(f, P, 6, region=(0, 0, 32, 16)))

e, g = load_head(P), load(P)
ok, a, b, ac, bc = check(P)
used = lambda im: {im.get(x, y) for y in range(im.height) for x in range(im.width)}
moved = {(x, y) for y in range(g.height) for x in range(g.width) if g.get(x, y) != e.get(x, y)}
assert ok and g.palette == e.palette and used(g) <= used(e) and all(2 <= y <= 11 for x, y in moved), ok
print('pixel rules OK: size, depth, palette and chunks as English; indices', sorted(used(g)),
      '; changed', len(moved), 'px in rows', min(y for x, y in moved), '-', max(y for x, y in moved))
