#!/usr/bin/env python3
"""Migrate a Pokémon Heart & Soul v1.2.1 save to v2.0.6 (pokeemerald-expansion).

usage: python3 migrate_1x_to_2x.py OLD_v1.2.1.sav NEW_GAME_v2.0.6.sav OUT.sav

NEW_GAME is a v2.0.6 save of a freshly started game (start a new game in 2.0.6 and save once).
It supplies the 2.0-only data (SaveBlock3, options, challenge settings, save version).
OUT keeps the player, play time, money/coins, party + PC (species, moves, items, IVs/EVs,
natures incl. mints, ribbons, balls, OT), bag, Pokédex, story flags/vars, game stats, roamer.
Struct offsets, constants and bitfield positions were taken by compiling the headers of
Release-v1.2.1 (pokemonHnS) and Release-v2.0.6 (pokehns-expansion); see regen/.
"""
import json, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
def data(name): return json.load(open(os.path.join(HERE, 'data', name)))

# ---------- save sectors ----------
SIGNATURE = 0x08012025
def sector_sizes(secsize, sb2, sb1, st):
    sizes = {0: sb2}
    for i in range(4): sizes[1 + i] = min(secsize, sb1 - i * secsize)
    for i in range(9): sizes[5 + i] = min(secsize, st - i * secsize)
    return sizes
def checksum(data):
    s = sum(struct.unpack('<%dI' % (len(data) // 4), data)) & 0xFFFFFFFF
    return ((s >> 16) + s) & 0xFFFF
def newest_slot(d, sizes):
    """Newest save slot whose 14 sectors all pass this version's checksums, as {id: sector}."""
    best = None
    for s in (0, 1):
        secs = {}; cnt = None; ok = True
        for i in range(14):
            off = (s * 14 + i) * 0x1000
            sid, chk, sig, c = struct.unpack('<HHII', d[off + 0xFF4:off + 0x1000])
            if sig != SIGNATURE or sid not in sizes or chk != checksum(d[off:off + sizes[sid]]): ok = False; break
            secs[sid] = d[off:off + 0x1000]; cnt = c
        if ok and len(secs) == 14 and (best is None or cnt > best[0]): best = (cnt, secs)
    return best[1] if best else None
def join(secs, ids, size): return b''.join(secs[i][:size] for i in ids)

# ---------- constant maps ----------
C1 = data('consts_v1.json'); C2 = data('consts_v2.json')
def names_by_val(C,pfx,lo=0,hi=1<<30):
    r={}
    for k,v in C.items():
        if k.startswith(pfx) and lo<=v<hi: r.setdefault(v,[]).append(k)
    return r
def flag_map():
    """v1 flag index -> v2 flag index (or None), with reason"""
    n1=names_by_val(C1,'FLAG_'); t1=names_by_val(C1,'TRAINER_',0,2000)
    m={}
    for i in range(300*8):
        cands=list(n1.get(i,[]))
        if 1280<=i<2143: cands+= ['T:'+n for n in t1.get(i-1280,[])]
        tgt=None;src=None
        for c in cands:
            if c.startswith('T:'):
                n=c[2:]
                for nn in (n+'_HNS',n):
                    if nn in C2 and 0<C2[nn]<2143-1280: tgt=1280+C2[nn];src=c;break
                if tgt is not None: break
            elif c in C2 and C2[c]<304*8: tgt=C2[c];src=c;break
        m[i]=(tgt,src or (cands[0] if cands else None))
    return m
def var_map():
    n1=names_by_val(C1,'VAR_',0x4000,0x4100); m={}
    for i in range(256):
        tgt=None;src=None
        for c in n1.get(0x4000+i,[]):
            if c in C2 and 0x4000<=C2[c]<0x4100: tgt=C2[c]-0x4000;src=c;break
        m[i]=(tgt,src or (n1.get(0x4000+i,[None])[0]))
    return m
def id_map(pfx,maxv=1<<16, special={}):
    n1=names_by_val(C1,pfx,0,maxv); m={}
    for v,ns in n1.items():
        for n in ns:
            n=special.get(n,n)
            if n in C2: m[v]=C2[n];break
    return m,n1

if len(sys.argv) != 4:
    sys.exit(__doc__)
OLD, FRESH, OUT = sys.argv[1:4]
B1 = data('bits_v1.json'); B2 = data('bits_v2.json')
POCKET = data('pockets_v2.json')
report = []

# ---------- layout (from probe.c / probe2.c, compiled with the games' own flags) ----------
V1 = dict(sec=4084, sb1=15800, sb2=3920, st=36156, key=188, pos=0, loc=4, cont=12, dyn=20, heal=28, esc=36,
          pcount=564, party=568, money=1168, regitem=1174, pcitems=1176, flags=4964, nflags=300, vars=5264,
          stats=5776, roamer=13008, bag=[1376, 1736, 1856, 1920, 2176], bagn=[90, 30, 16, 64, 46],
          dex=28, boxes=4, boxnames=36004, wall=36139, nboxes=15, rival=3909)
V2 = dict(sec=3968, sb1=15760, sb2=3892, st=34144, key=172, pos=4, loc=8, cont=16, dyn=24, heal=32, esc=40,
          pcount=568, party=572, money=1172, regitem=1178, pcitems=1180, flags=6540, nflags=304, vars=6844,
          stats=7356, roamer=14588, dexseen=14784, dexcaught=14975, dexbytes=136,
          bag=dict(POCKET_ITEMS=(1380, 236), POCKET_KEY_ITEMS=(2324, 60), POCKET_POKE_BALLS=(2564, 39),
                   POCKET_TM_HM=(2720, 160), POCKET_BERRIES=(3360, 66), POCKET_MEDICINE=(3624, 92)),
          dex=24, boxes=4, boxnames=33604, wall=33730, nboxes=14, rival=3884, magic=4320)
SAVE_VERSION_V2 = 5; SAVE_VERSION_MAGIC = 0xE8F828BC
BOXMON = 80; MON = 100; NBOX = 30

def u16(b, o): return struct.unpack_from('<H', b, o)[0]
def u32(b, o): return struct.unpack_from('<I', b, o)[0]
def p16(b, o, v): struct.pack_into('<H', b, o, v & 0xFFFF)
def p32(b, o, v): struct.pack_into('<I', b, o, v & 0xFFFFFFFF)

# ---------- read both saves ----------
old = open(OLD, 'rb').read()
if len(old) < 0x20000: sys.exit(f'{OLD}: expected a 128 KB flash save')
s1 = newest_slot(old, sector_sizes(V1['sec'], V1['sb2'], V1['sb1'], V1['st']))
if not s1: sys.exit(f'{OLD}: no valid Heart & Soul 1.x save slot (wrong version, or corrupted)')
o_sb2 = s1[0][:V1['sec']]; o_sb1 = join(s1, range(1, 5), V1['sec']); o_st = join(s1, range(5, 14), V1['sec'])
fresh = bytearray(open(FRESH, 'rb').read())
if len(fresh) < 0x20000: sys.exit(f'{FRESH}: expected a 128 KB flash save')
f_secs = newest_slot(fresh, sector_sizes(V2['sec'], V2['sb2'], V2['sb1'], V2['st']))
if not f_secs: sys.exit(f'{FRESH}: no valid 2.0 save slot. Start a new game in 2.0.6, save once, and use that file.')
sb2 = bytearray(f_secs[0][:V2['sec']])
sb1 = bytearray(join(f_secs, range(1, 5), V2['sec']))
if u16(sb1, 0) != SAVE_VERSION_V2 or u32(sb1, V2['magic']) != SAVE_VERSION_MAGIC:
    sys.exit(f'{FRESH}: save version {u16(sb1, 0)}, expected {SAVE_VERSION_V2} (Heart & Soul 2.0.6)')
st = bytearray(join(f_secs, range(5, 14), V2['sec']))
sb3 = b''.join(f_secs[i][3968:3968 + 116] for i in range(14))
K1 = u32(o_sb2, V1['key']); K2 = u32(sb2, V2['key'])

CHARS = {0: ' ', **{0xA1 + i: c for i, c in enumerate('0123456789!?.-')},
         **{0xBB + i: chr(65 + i) for i in range(26)}, **{0xD5 + i: chr(97 + i) for i in range(26)}}
def game_text(b): return ''.join(CHARS.get(x, '?') for x in bytes(b).split(b'\xff')[0])

# ---------- id maps (by constant name) ----------
def by_name(pfx, rename=lambda n: n):
    n1 = names_by_val(C1, pfx); m = {}
    for v, ns in n1.items():
        for n in ns:
            for cand in (rename(n), n):
                if cand in C2 and cand.startswith(pfx): m[v] = C2[cand]; break
            if v in m: break
    return m, n1
SP, SPN = by_name('SPECIES_'); MV, MVN = by_name('MOVE_'); IT, ITN = by_name('ITEM_')
DEX1 = {v: ns for v, ns in names_by_val(C1, 'NATIONAL_DEX_').items()}
STAT, STATN = by_name('GAME_STAT_')
def item(v, what):
    if v == 0: return 0
    if v in IT: return IT[v]
    report.append(f'dropped {what}: {ITN.get(v, [v])[0]}'); return 0
def ball(v1item):
    n = ITN.get(v1item, [''])[0]
    b = 'BALL_' + n[5:-5] if n.startswith('ITEM_') and n.endswith('_BALL') else None
    if b in C2: return C2[b]
    return C2['BALL_POKE']

# ---------- bitfields ----------
def getb(data, spec):
    start, n = spec; v = int.from_bytes(data, 'little'); return (v >> start) & ((1 << n) - 1)
def setb(buf, spec, val):
    start, n = spec; v = int.from_bytes(buf, 'little')
    v = (v & ~(((1 << n) - 1) << start)) | ((val & ((1 << n) - 1)) << start)
    buf[:] = v.to_bytes(len(buf), 'little')

ORDER = ["GAEM","GAME","GMAE","GMEA","GEAM","GEMA","AGEM","AGME","AEGM","AEMG","AMGE","AMEG",
         "EGAM","EGMA","EAGM","EAMG","EMGA","EMAG","MGAE","MGEA","MAGE","MAEG","MEGA","MEAG"]
def crypt(sec48, key):
    return b''.join(struct.pack('<I', u32(sec48, i) ^ key) for i in range(0, 48, 4))
def subs(boxmon):
    pid, otid = struct.unpack_from('<II', boxmon); dec = crypt(boxmon[32:80], pid ^ otid)
    o = ORDER[pid % 24]; return {c: dec[o.index(c) * 12:o.index(c) * 12 + 12] for c in 'GAEM'}

def convert_box(b):
    """v1 BoxPokemon (80 bytes) -> v2 BoxPokemon (80 bytes), or None if empty."""
    if not any(b): return None
    s = subs(b); G, A, E, M = s['G'], s['A'], s['E'], s['M']
    sp1 = u16(G, 0)
    if sp1 == 0: return None
    pid, otid = struct.unpack_from('<II', b)
    if sp1 not in SP: report.append(f'dropped mon {SPN.get(sp1, [sp1])[0]}'); return None
    nb = bytearray(80); nb[0:8] = b[0:8]; nb[8:18] = b[8:18]
    out = bytearray(nb)
    def set2(field, val):
        start, n = B2['BoxPokemon.' + field]; tmp = bytearray(out); setb(tmp, (start, n), val); out[:] = tmp
    lang = b[18]; set2('language', lang)
    hn1 = getb(G, B1['PokemonSubstruct0.hiddenNature'])
    nature = pid % 25
    set2('hiddenNatureModifier', 0 if hn1 >= 25 else (nature ^ hn1))
    for f in ('isBadEgg', 'hasSpecies', 'isEgg'):
        set2(f, getb(b, B1['BoxPokemon.' + f]))
    out[20:27] = b[20:27]                       # otName
    set2('markings', b[27] & 0xF)
    # substructs (decrypted, v2 layout)
    G2, A2, E2, M2 = bytearray(12), bytearray(12), bytearray(12), bytearray(12)
    S = lambda buf, f, v: setb(buf, B2[f], v)
    S(G2, 'PokemonSubstruct0.species', SP[sp1])
    S(G2, 'PokemonSubstruct0.heldItem', item(u16(G, 2), f'held item of {SPN[sp1][0]}'))
    S(G2, 'PokemonSubstruct0.experience', u32(G, 4))
    S(G2, 'PokemonSubstruct0.nickname11', 0xFF); S(G2, 'PokemonSubstruct0.nickname12', 0xFF)
    S(G2, 'PokemonSubstruct0.ppBonuses', G[8]); S(G2, 'PokemonSubstruct0.friendship', G[9])
    S(G2, 'PokemonSubstruct0.pokeball', ball(getb(M, B1['PokemonSubstruct3.pokeball'])))
    for i in range(4):
        mv = u16(A, 2 * i); pp = A[8 + i]
        if mv and mv not in MV: report.append(f'dropped move {MVN.get(mv,[mv])[0]} from {SPN[sp1][0]}'); mv, pp = 0, 0
        S(A2, f'PokemonSubstruct1.move{i+1}', MV.get(mv, 0)); S(A2, f'PokemonSubstruct1.pp{i+1}', pp)
    E2[:] = E
    for f in ('pokerus', 'metLocation', 'metLevel', 'metGame', 'otGender', 'hpIV', 'attackIV', 'defenseIV',
              'speedIV', 'spAttackIV', 'spDefenseIV', 'isEgg', 'coolRibbon', 'beautyRibbon', 'cuteRibbon',
              'smartRibbon', 'toughRibbon', 'championRibbon', 'winningRibbon', 'victoryRibbon', 'artistRibbon',
              'effortRibbon', 'marineRibbon', 'landRibbon', 'skyRibbon', 'countryRibbon', 'nationalRibbon',
              'earthRibbon', 'worldRibbon', 'abilityNum', 'modernFatefulEncounter'):
        S(M2, 'PokemonSubstruct3.' + f, getb(M, B1['PokemonSubstruct3.' + f]))
    plain = {'G': bytes(G2), 'A': bytes(A2), 'E': bytes(E2), 'M': bytes(M2)}
    o = ORDER[pid % 24]; dec = b''.join(plain[c] for c in o)
    chk = sum(struct.unpack('<24H', dec)) & 0xFFFF
    p16(out, 28, chk)
    out[30:32] = b'\0\0'                        # hpLost 0, shinyModifier 0 (same shiny formula/odds)
    out[32:80] = crypt(dec, pid ^ otid)
    return bytes(out), SPN[sp1][0]

# ---------- SaveBlock2 ----------
sb2[0:19] = o_sb2[0:19]                       # name, gender, special warp flags, trainer id, play time
sb2[9] |= 1                                    # CONTINUE_GAME_WARP: load via the continue warp
sb2[V2['dex']:V2['dex'] + 16] = o_sb2[V1['dex']:V1['dex'] + 16]   # dex order/mode/national magic/unown/spinda
sb2[V2['rival']:V2['rival'] + 8] = o_sb2[V1['rival']:V1['rival'] + 8]

# ---------- SaveBlock1 ----------
j1 = data('map_groups_v1.json'); j2 = data('map_groups_v2.json')
m1 = {(gi, ni): n for gi, g in enumerate(j1['group_order']) for ni, n in enumerate(j1[g])}
m2 = {}
for gi, g in enumerate(j2['group_order']):
    for ni, n in enumerate(j2[g]):
        m2.setdefault(n.lower().replace('_hns', ''), {})[n.endswith('_hns')] = (gi, ni)
def map_warp(off1, off2, what):
    g, n, w, x, y = struct.unpack_from('<bbbxhh', o_sb1, off1)
    if g < 0 or n < 0:
        sb1[off2:off2 + 8] = o_sb1[off1:off1 + 8]; return
    name = m1.get((g, n), '')
    cand = m2.get(name.lower())
    if not cand: report.append(f'{what}: map {name} not in 2.0, kept the new-game value'); return
    g2, n2 = cand.get(True) or cand.get(False)
    struct.pack_into('<bbbxhh', sb1, off2, g2, n2, w, x, y)
    report.append(f'{what}: {name} ({g},{n}) -> ({g2},{n2}) at {x},{y}')
sb1[V2['pos']:V2['pos'] + 4] = o_sb1[V1['pos']:V1['pos'] + 4]
for k in ('loc', 'cont', 'dyn', 'heal', 'esc'): map_warp(V1[k], V2[k], k)

# party (box part converted, battle stats copied from 1.2.1; a PC deposit/withdraw recalculates them)
for i in range(6): sb1[V2['party'] + MON * i:V2['party'] + MON * (i + 1)] = bytes(MON)
n = 0; party_names = []
for i in range(o_sb1[V1['pcount']]):
    src = o_sb1[V1['party'] + MON * i:V1['party'] + MON * (i + 1)]
    r = convert_box(src[:80])
    if not r: continue
    dst = V2['party'] + MON * n
    sb1[dst:dst + 80] = r[0]; sb1[dst + 80:dst + 100] = src[80:100]
    party_names.append(r[1]); n += 1
sb1[V2['pcount']] = n

money = u32(o_sb1, V1['money']) ^ K1; coins = u16(o_sb1, V1['money'] + 4) ^ (K1 & 0xFFFF)
p32(sb1, V2['money'], money ^ K2); p16(sb1, V2['money'] + 4, coins ^ (K2 & 0xFFFF))
p16(sb1, V2['regitem'], item(u16(o_sb1, V1['regitem']), 'registered item'))

# PC items (not encrypted)
for i in range(50):
    it, q = struct.unpack_from('<HH', o_sb1, V1['pcitems'] + 4 * i)
    struct.pack_into('<HH', sb1, V2['pcitems'] + 4 * i, item(it, 'PC item') if it else 0, q if it and it in IT else 0)

# bag: every v1 pocket, each item into its 2.0 pocket (quantities encrypted with the key)
for name, (off, cnt) in V2['bag'].items(): sb1[off:off + 4 * cnt] = bytes(4 * cnt)
fill = {k: 0 for k in V2['bag']}
bag_count = 0
for off, cnt in zip(V1['bag'], V1['bagn']):
    for i in range(cnt):
        it, q = struct.unpack_from('<HH', o_sb1, off + 4 * i); q ^= K1 & 0xFFFF
        if not it or not q: continue
        new = item(it, 'bag item')
        if not new: continue
        nm = [k for k, v in C2.items() if v == new and k.startswith('ITEM_') and k in POCKET]
        pocket = POCKET.get(nm[0]) if nm else None
        if pocket is None:
            n2 = [k for k, v in C2.items() if v == new and k.startswith('ITEM_')][0]
            pocket = 'POCKET_TM_HM' if n2.startswith(('ITEM_TM', 'ITEM_HM')) else 'POCKET_ITEMS'
        pocket = {'POCKET_TREASURES': 'POCKET_ITEMS', 'POCKET_BATTLE_ITEMS': 'POCKET_MEDICINE'}.get(pocket, pocket)
        poff, pcnt = V2['bag'][pocket]
        if fill[pocket] >= pcnt: report.append(f'pocket {pocket} full, dropped {ITN[it][0]}'); continue
        struct.pack_into('<HH', sb1, poff + 4 * fill[pocket], new, q ^ (K2 & 0xFFFF)); fill[pocket] += 1; bag_count += 1

# flags and vars, by name; 2.0-only flags/vars keep their new-game values
fm = flag_map(); fset = fclr = 0
for i in range(V1['nflags'] * 8):
    tgt = fm[i][0]
    if tgt is None or tgt < 0x20: continue      # skip unmapped and temp flags
    bit = o_sb1[V1['flags'] + (i >> 3)] >> (i & 7) & 1
    byte = V2['flags'] + (tgt >> 3)
    if bit: sb1[byte] |= 1 << (tgt & 7); fset += 1
    else: sb1[byte] &= ~(1 << (tgt & 7)) & 0xFF; fclr += 1
vm = var_map(); vcount = 0
for i in range(256):
    tgt = vm[i][0]
    if tgt is None or tgt < 0x10: continue      # skip temp vars
    p16(sb1, V2['vars'] + 2 * tgt, u16(o_sb1, V1['vars'] + 2 * i)); vcount += 1

# game stats (encrypted with the key)
for i in range(64):
    if i in STAT and STAT[i] < 64:
        p32(sb1, V2['stats'] + 4 * STAT[i], (u32(o_sb1, V1['stats'] + 4 * i) ^ K1) ^ K2)

# pokedex: 1.2.1 numbers its dex its own way; map each entry by name
dex2 = names_by_val(C2, 'NATIONAL_DEX_')
dname2 = {n: v for v, ns in dex2.items() for n in ns}
sb1[V2['dexseen']:V2['dexseen'] + V2['dexbytes']] = bytes(V2['dexbytes'])     # drop the new game's starter entries
sb1[V2['dexcaught']:V2['dexcaught'] + V2['dexbytes']] = bytes(V2['dexbytes'])
seen = caught = 0
for off1, off2, kind in ((V1['dex'] + 0x10, V2['dexcaught'], 'caught'), (V1['dex'] + 0x44, V2['dexseen'], 'seen')):
    for i in range(58 * 8):
        if not (o_sb2[off1 + (i >> 3)] >> (i & 7) & 1): continue
        num = i + 1; names = DEX1.get(num, [])
        tgt = next((dname2[n] for n in names if n in dname2), None)
        if not tgt: report.append(f'dex {kind}: no match for #{num} {names}'); continue
        j = tgt - 1; sb1[off2 + (j >> 3)] |= 1 << (j & 7)
        if kind == 'seen': seen += 1
        else: caught += 1

# roamer (Entei etc.): 1.2.1 has one slot, 2.0 has four; table 0 = Johto
for i in range(4): sb1[V2['roamer'] + 28 * i:V2['roamer'] + 28 * (i + 1)] = bytes(28)
r1 = o_sb1[V1['roamer']:V1['roamer'] + 28]
if r1[19] and u16(r1, 8) in SP:
    r2 = bytearray(28); r2[0:8] = r1[0:8]; p16(r2, 8, SP[u16(r1, 8)]); r2[10:20] = r1[10:20]
    r2[0x16] = 0  # ROAMER_LOC_TABLE_JOHTO
    sb1[V2['roamer']:V2['roamer'] + 28] = r2
    report.append(f'roamer: {SPN[u16(r1, 8)][0]} lv{r1[12]} still roaming Johto')

# ---------- PC storage ----------
st[0] = min(o_st[0], V2['nboxes'] - 1)
for i in range(V2['nboxes'] * NBOX): st[V2['boxes'] + 80 * i:V2['boxes'] + 80 * (i + 1)] = bytes(80)
placed = 0; free = []
for bx in range(V1['nboxes']):
    for sl in range(NBOX):
        k = bx * NBOX + sl
        r = convert_box(o_st[V1['boxes'] + 80 * k:V1['boxes'] + 80 * (k + 1)])
        if not r: continue
        tgt = k if bx < V2['nboxes'] else None
        if tgt is None or any(st[V2['boxes'] + 80 * tgt:V2['boxes'] + 80 * tgt + 8]):
            tgt = next(i for i in range(V2['nboxes'] * NBOX) if not any(st[V2['boxes'] + 80 * i:V2['boxes'] + 80 * i + 8]))
        st[V2['boxes'] + 80 * tgt:V2['boxes'] + 80 * (tgt + 1)] = r[0]; placed += 1
for bx in range(V2['nboxes']):
    st[V2['boxnames'] + 9 * bx:V2['boxnames'] + 9 * (bx + 1)] = o_st[V1['boxnames'] + 9 * bx:V1['boxnames'] + 9 * (bx + 1)]
    st[V2['wall'] + bx] = o_st[V1['wall'] + bx]

# ---------- write: both slots, fresh sectors 28-31 kept except Hall of Fame (old format) ----------
chunks = {0: (sb2, 0, V2['sb2'])}
for i in range(4): chunks[1 + i] = (sb1, i * 3968, min(3968, V2['sb1'] - i * 3968))
for i in range(9): chunks[5 + i] = (st, i * 3968, min(3968, V2['st'] - i * 3968))
out = bytearray(fresh)
base = max(u32(fresh, s * 14 * 0x1000 + 0xFFC) for s in (0, 1)) + 1
for s in (0, 1):
    counter = base + s
    for sid in range(14):
        buf, off, size = chunks[sid]
        data = bytes(buf[off:off + size]) + bytes(3968 - size)
        sec = bytearray(0x1000); sec[:3968] = data
        sec[3968:3968 + 116] = sb3[sid * 116:(sid + 1) * 116]
        struct.pack_into('<HHII', sec, 0xFF4, sid, checksum(data[:size + (-size % 4)]), 0x08012025, counter)
        phys = (s * 14 + (sid + counter) % 14) * 0x1000
        out[phys:phys + 0x1000] = sec
for sec in (28, 29): out[sec * 0x1000:(sec + 1) * 0x1000] = bytes(0x1000)
open(OUT, 'wb').write(out)

print(f'player {game_text(o_sb2[0:8])}  play time {u16(o_sb2,14)}:{o_sb2[16]:02}:{o_sb2[17]:02}  money {money}  coins {coins}')
print(f'party: {party_names}')
print(f'PC: {placed} Pokémon   bag: {bag_count} item stacks {fill}')
print(f'flags: {fset} set / {fclr} cleared by name   vars: {vcount}   dex: {seen} seen, {caught} caught')
print('\n'.join(sorted(set(report))))
