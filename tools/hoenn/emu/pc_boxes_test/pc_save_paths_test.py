# 2.1-36d review: every save path against the save stream (see README.md).
# Run from ~/emu with the test-only pctest.gba/.elf: python3 .../pc_save_paths_test.py
#
# For each way the game writes a save (src/save.c), starting from a normal save
# of PC "A": fill PC "B" and mark a SaveBlock1 byte, save that way, reload from
# flash in a new emulator run. Full saves must bring back B and the mark; link
# saves (SaveBlocks 1 and 2 only) must bring back the mark and still A, whole:
# the PC lives on its own sectors, so a link save can't mix two PCs.
import os
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'pc_boxes_test.py')).read()
exec(src.split('# 1. Fill')[0])

MARK = 0x198C + 0x1F0  # a SaveBlock1 flags byte (temp flags are cleared on load, these aren't)
MODES = {0: ('SAVE_NORMAL', True), 1: ('trade incremental', True), 2: ('SAVE_LINK', False),
         3: ('record mixing (SB2 + SB1 sectors)', False), 4: ('SAVE_HALL_OF_FAME', True)}
SCRIPT7 = ['press DOWN 4', 'wait 10'] * 5 + ['press A 4', 'wait 30'] + ['press DOWN 4', 'wait 10'] * 6 + ['press A 4', 'wait 200']
SCRIPT8 = ['press DOWN 4', 'wait 10'] * 5 + ['press A 4', 'wait 30'] + ['press DOWN 4', 'wait 10'] * 7 + ['press A 4', 'wait 900']  # flash writes take a while

def slots_match(want, got):
    """every slot of got is what packing want should give back"""
    bad = []
    for i, (b, a) in enumerate(zip(want['mons'], got['mons'])):
        flat_a, ok = canonical(a)
        if not ok or [f & m for f, m in zip(flat_a, KEEP)] != expected(b): bad.append(i)
    return bad

all_ok = True
for mode, (label, full) in MODES.items():
    sav = f'pt/pc_mode{mode}.sav'
    if os.path.exists(os.path.join(EMU, sav)): os.remove(os.path.join(EMU, sav))
    # PC A, saved normally
    E.run([f'load {sav}', 'loadstate pt/pc_m.ss', f'w32 {T:x} 1111', f'w8 {T + 9:x} 0', f'w8 {T + 10:x} 0']
          + SCRIPT7 + ['savestate pt/pc_a.ss'])
    a = dump('pt/pc_a.ss')
    E.menu('pt/pc_a.ss', 'pt/pc_am.ss')
    E.run([f'load {sav}', 'loadstate pt/pc_am.ss'] + SCRIPT8 + ['savestate pt/pc_asaved.ss'])
    # PC B and the mark, saved this way
    E.menu('pt/pc_asaved.ss', 'pt/pc_asm.ss')
    sb1, _ = E.ptrs('pt/pc_asm.ss')  # the save blocks move on every save
    E.run([f'load {sav}', 'loadstate pt/pc_asm.ss', f'w32 {T:x} {2222 + mode}', f'w8 {sb1 + MARK:x} 165'] + SCRIPT7
          + ['savestate pt/pc_b.ss'])
    b = dump('pt/pc_b.ss')
    E.menu('pt/pc_b.ss', 'pt/pc_bm.ss')
    E.run([f'load {sav}', 'loadstate pt/pc_bm.ss', f'w8 {T + 10:x} {mode}'] + SCRIPT8 + ['savestate pt/pc_bsaved.ss'])
    done = E.read_words('pt/pc_bsaved.ss', T + 8, 1)[0] & 0xFF
    # reload in a new run
    E.run([f'load {sav}', 'wait 300', 'mash START 6 40', 'mash A 2 60', 'wait 400', 'savestate pt/pc_r.ss'])
    r = dump('pt/pc_r.ss')
    sb1r, _ = E.ptrs('pt/pc_r.ss')
    mark = E._bytes(E.read_words('pt/pc_r.ss', (sb1r + MARK) & ~3, 1))[(sb1r + MARK) & 3]
    want = b if full else a
    bad = slots_match(want, r)
    other = slots_match(a if full else b, r)
    hdr = (r['current'], r['names'], r['wallpapers']) == (want['current'], want['names'], want['wallpapers'])
    ok = done == 2 and not bad and hdr and mark == 0xA5 and r['sb2_name'] == a['sb2_name']
    all_ok &= ok
    print(f'{mode} {label:36} saved={done == 2} PC={"B" if full else "A"}: {540 - len(bad)}/540 slots,'
          f' header {hdr}, mark {mark:#x}, other PC matches {540 - len(other)}/540 -> {"OK" if ok else "FAIL"}')
print('PASS' if all_ok else 'FAIL')
