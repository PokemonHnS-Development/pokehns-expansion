# 2.1-36d harness test for the packed PC save (see README.md). Run from ~/emu
# with the test-only pctest.gba/.elf:  python3 <repo>/tools/hoenn/emu/pc_boxes_test/pc_boxes_test.py [seed]
#
# Fills all 540 slots (random-bit Pokémon with a right checksum, real ones made
# with CreateBoxMon, bad eggs, empty slots), saves, reloads from flash in a new
# emulator run, and checks every slot bit by bit against what packing should
# keep. The kept bits are written out here by hand from include/pokemon.h,
# independently of src/hoenn_save_stream.c's sKeepMask.
import os, sys, struct
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt

EMU = os.path.expanduser('~/emu')
E = pt.Emu('pctest.gba', 'pctest.elf', cwd=EMU)
T = E.s('gHoennPcTest')
SEED = int(sys.argv[1]) if len(sys.argv) > 1 else 1234
N, BOXES = 540, 18
SAV = 'pt/pc.sav'

# Substruct type t of a Pokémon with personality p sits at ORDER[t][p % 24] (src/pokemon.c).
ORDER = [[0,0,0,0,0,0,1,1,2,3,2,3,1,1,2,3,2,3,1,1,2,3,2,3],
         [1,1,2,3,2,3,0,0,0,0,0,0,2,3,1,1,3,2,2,3,1,1,3,2],
         [2,3,1,1,3,2,2,3,1,1,3,2,0,0,0,0,0,0,3,2,3,2,1,1],
         [3,2,3,2,1,1,3,2,3,2,1,1,3,2,3,2,1,1,0,0,0,0,0,0]]

def bits(*ranges):
    m = 0
    for lo, hi in ranges:
        m |= ((1 << (hi - lo + 1)) - 1) << lo
    return m

# Kept bits per word of the decrypted Pokémon, substructs in type order (20 words).
KEEP = [0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,       # personality, otId, nickname 0-7
        bits((0, 15), (16, 23), (24, 26), (28, 30)),            # nickname 8-9 | language+nature | badEgg, hasSpecies, isEgg, (blockBoxRS), days, (unused_13)
        0xFFFFFFFF,                                             # otName 0-3
        bits((0, 23), (24, 31)),                                # otName 4-6 | markings+status
        bits((16, 30)),                                         # (checksum) | hpLost, shiny, (unused_1E)
        # substruct 0: species, (tera), heldItem, (unused) | exp, nick11, (unused) | ppBonuses, friendship, ball, nick12, (unused)
        bits((0, 10), (16, 25)), bits((0, 28)), bits((0, 29)),
        # substruct 1: moves 1-2 + evo trackers | move3, (unused), move4, (unused, hyper HP/Atk) | pp1-4 (hyper training bits dropped)
        0xFFFFFFFF, bits((0, 10), (16, 26)), bits((0, 6), (8, 14), (16, 22), (24, 30)),
        # substruct 2: EVs and contest stats
        0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
        # substruct 3: pokerus, metLocation, metLevel, metGame, (dynamax), otGender | IVs, isEgg, (gmax)
        #              | 5 contest ribbons, 5 ribbons, (marine, land, sky), 4 ribbons, (shadow, unused), abilityNum, fateful
        bits((0, 26), (31, 31)), bits((0, 30)), bits((0, 19), (23, 26), (29, 31))]
assert sum(bin(m).count('1') for m in KEEP) == 581

def checksum(sec):
    s = 0
    for d in sec: s += d + (d >> 16)
    return s & 0xFFFF

def canonical(raw):
    """(decrypted words in type order, checksum ok)"""
    w = list(struct.unpack('<20I', raw))
    key = w[0] ^ w[1]
    sec = [x ^ key for x in w[8:]]
    ok = checksum(sec) == (w[7] & 0xFFFF)
    order = w[0] % 24
    flat = w[:8]
    for t in range(4):
        p = ORDER[t][order]
        flat += sec[p * 3:p * 3 + 3]
    return flat, ok

def expected(raw):
    flat, ok = canonical(raw)
    if not ok:  # saved as a bad egg: isBadEgg, isEgg, substruct 3's isEgg
        flat[4] |= (1 << 24) | (1 << 26)
        flat[18] |= 1 << 30
    return [f & m for f, m in zip(flat, KEEP)]

def read_bytes(state, addr, n):
    return E._bytes(E.read_words(state, addr, (n + 3) // 4))[:n]

def dump(state):
    sp = E.read_words(state, E.s('gPokemonStoragePtr'), 1)[0]
    raw = read_bytes(state, sp, 4 + N * 80 + BOXES * 9 + BOXES)
    sb1, _ = E.ptrs(state)
    sb2 = E.read_words(state, E.s('gSaveBlock2Ptr'), 1)[0]
    return dict(current=raw[0], mons=[raw[4 + i * 80:4 + i * 80 + 80] for i in range(N)],
                names=raw[4 + N * 80:4 + N * 80 + BOXES * 9], wallpapers=raw[4 + N * 80 + BOXES * 9:],
                sb2_name=read_bytes(state, sb2, 8), money_etc=read_bytes(state, sb1 + 0x490, 64))

# 1. Fill (debug menu: Scripts → Script 7), then save (Script 8: special SaveGame).
if os.path.exists(os.path.join(EMU, SAV)): os.remove(os.path.join(EMU, SAV))
E.menu('pt/pc_base.ss', 'pt/pc_m.ss')
E.run(['loadstate pt/pc_m.ss', f'w32 {T:x} {SEED}', f'w8 {T + 8:x} 0']
      + ['press DOWN 4', 'wait 10'] * 5 + ['press A 4', 'wait 30'] + ['press DOWN 4', 'wait 10'] * 6
      + ['press A 4', 'wait 200', 'savestate pt/pc_filled.ss'])
w = E.read_words('pt/pc_filled.ss', T, 7)
assert w[2] & 0xFF == 1, 'fill did not run'
print('packed bits:', w[1], '| kinds (random, game, bad egg, empty):', w[3:7])
before = dump('pt/pc_filled.ss')
E.menu('pt/pc_filled.ss', 'pt/pc_filled_m.ss')
E.run([f'load {SAV}', 'loadstate pt/pc_filled_m.ss'] + ['press DOWN 4', 'wait 10'] * 5 + ['press A 4', 'wait 30']
      + ['press DOWN 4', 'wait 10'] * 7 + ['press A 4', 'wait 60', 'mash A 10 40', 'wait 300'])
print('save file:', os.path.getsize(os.path.join(EMU, SAV)), 'bytes')

# 2. A new emulator run: load the save from flash and CONTINUE.
E.run([f'load {SAV}', 'wait 300', 'mash START 6 40', 'mash A 2 60', 'wait 400', 'savestate pt/pc_reload.ss',
       'shot /tmp/pc_reload.png'])
after = dump('pt/pc_reload.ss')

# 3. Every slot, bit by bit.
bad, dropped_set, bad_sum, extra_bits = [], 0, 0, set()
for i, (b, a) in enumerate(zip(before['mons'], after['mons'])):
    flat_a, ok_a = canonical(a)
    if not ok_a: bad_sum += 1
    if [f & m for f, m in zip(flat_a, KEEP)] != expected(b): bad.append(i)
    extra = [f & ~m & 0xFFFFFFFF for f, m in zip(flat_a, KEEP)]
    extra[7] &= 0xFFFF0000  # the checksum is recomputed, not dropped
    if any(extra): dropped_set += 1; extra_bits.update(f'{w}:{x:08x}' for w, x in enumerate(extra) if x)
print('slots that differ:', len(bad), bad[:10])
print('slots whose checksum is wrong after loading:', bad_sum)
print('slots with dropped bits still set:', dropped_set, sorted(extra_bits)[:8])
print('current box:', before['current'], after['current'], before['current'] == after['current'])
print('box names equal:', before['names'] == after['names'], pt.decode(after['names'][-9:]))
print('wallpapers equal:', before['wallpapers'] == after['wallpapers'])
print('player name equal:', before['sb2_name'] == after['sb2_name'], pt.decode(after['sb2_name']))
ok = not bad and not bad_sum and not dropped_set and before['names'] == after['names'] \
     and before['wallpapers'] == after['wallpapers'] and before['current'] == after['current'] \
     and before['sb2_name'] == after['sb2_name'] and w[1] == 581
print('PASS' if ok else 'FAIL')
