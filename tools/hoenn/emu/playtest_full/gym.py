import sys, os, subprocess, json
sys.path.insert(0, "/home/user/hoenn-and-seek/tools/hoenn/emu/playtest_full")
sys.path.insert(0, "/home/user/hoenn-and-seek/tools/hoenn/emu")
import fp
from pt import Emu, map_of
from enumval import ev
import os
R = os.environ.get("PTROM", "ptt")
T = Emu(R + ".gba", R + ".elf")
fp.E = T
fp.ROM = R + ".gba"
def sym(n): return T.s(n)
def run(state_in, cmds, state_out=None):
    out = []
    if state_in: out.append(f"loadstate {state_in}")
    out += cmds
    if state_out: out.append(f"savestate {state_out}")
    r = subprocess.run(["./harness", R + ".gba"], input="\n".join(out) + "\n", capture_output=True, text=True, timeout=1200)
    return r.stdout
fp.run_rom = R + ".gba"
def debug_script(n):
    # R+START opens the debug menu; main item 6 = Scripts; then Script n
    return ["press B 4", "wait 20", "press R+START 6", "wait 60"] + ["press DOWN 2", "wait 6"] * 5 + ["press A 4", "wait 30"] + \
           ["press DOWN 2", "wait 6"] * (n - 1) + ["press A 4", "wait 60"]
def set_party(state_in, state_out, team):
    """team: [(species, level, item, [moves])]"""
    party = sym("gPlayerParty"); cnt = sym("gPlayerPartyCount"); sv = sym("gSpecialVar_0x8004")
    c = ["press B 4", "wait 60"] * 4 + [f"w8 {cnt:x} 0"] + [f"w32 {party + i:x} 0" for i in range(0, 600, 4)]
    for sp, lv, item, moves in team:
        mv = (list(moves) + ["MOVE_NONE"] * 4)[:4]
        vals = ev(sp, item, *mv)
        # 0x8000 abilityNum, 0x8007 nature (0 = HARDY), VAR_TEMP_0..5 EVs: the Nov 29 Script_7 (comp.py) reads them
        regs = {0x8000: 0, 0x8004: vals[0], 0x8005: lv, 0x8006: vals[1], 0x8007: 0, 0x8008: vals[2], 0x8009: vals[3], 0x800A: vals[4], 0x800B: vals[5]}
        for v, x in regs.items():
            c.append(f"w16 {specvar(v):x} {x}")
        sb1 = T.read_words(state_in, sym("gSaveBlock1Ptr"), 1)[0]
        c += [f"w16 {sb1 + VARS_OFF + 2 * i:x} 0" for i in range(6)]
        c += debug_script(7)
    run(state_in, c, state_out)
VARS_OFF = ev("offsetof(struct SaveBlock1, vars)")[0]
def specvar(v):
    return sym(f"gSpecialVar_0x{v:04X}")

def warp(state_in, state_out, mapname, x, y, settle=280):
    g, n = map_of(mapname)
    run(state_in, fp.warp_cmds(g, n, x, y, None, settle), state_out)
    return T.where(state_out)

def talk_up(state_in, state_out, shots=None, n=8, gap=60):
    c = ["press UP 3", "wait 10"]
    for i in range(n):
        c += ["press A 4", f"wait {gap}"]
        if shots: c.append(f"shot {shots}_{i:02d}.png")
    run(state_in, c, state_out)

def mash_until_battle(state, shots, maxn=25):
    for i in range(maxn):
        if fp.in_battle(state): return True
        run(state, ["press A 4", "wait 50", f"shot {shots}_m{i:02d}.png"], state)
    return fp.in_battle(state)
