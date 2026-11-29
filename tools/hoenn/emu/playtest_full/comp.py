"""Competitive parties and EV reads for the test ROM (Nov 29, the EV pass).

Test ROM (README): Debug Script_7 =
  givemon VAR_0x8004 (species), VAR_0x8005 (level), item=VAR_0x8006, nature=VAR_0x8007,
          abilityNum=VAR_0x8000, hpEv..spDefEv=VAR_TEMP_0..5, all IVs 31,
          move1..4=VAR_0x8008..0x800B
Script_8 = additem VAR_0x8004, VAR_0x8005.

set_full(state_in, state_out, team): team is a list of dicts
  {sp, lv, item, nature, ability (0/1/2), evs (hp, atk, def, spe, spa, spd), moves}
evs(state, slot) -> (hp, atk, def, spe, spa, spd) read from the party.
"""
import struct, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gym
from gym import run, sym, specvar, debug_script, T
from enumval import ev
import mon

def set_full(state_in, state_out, team):
    party = sym("gPlayerParty"); cnt = sym("gPlayerPartyCount")
    c = ["press B 4", "wait 60"] * 4 + [f"w8 {cnt:x} 0"] + [f"w32 {party + i:x} 0" for i in range(0, 600, 4)]
    names = []
    for m in team:
        mv = (list(m["moves"]) + ["MOVE_NONE"] * 4)[:4]
        names += [m["sp"], m.get("item", "ITEM_NONE"), m.get("nature", "NATURE_HARDY")] + mv
    vals = ev(*names)
    sb1 = gym.T.read_words(state_in, sym("gSaveBlock1Ptr"), 1)[0]
    for k, m in enumerate(team):
        v = vals[k * 7:(k + 1) * 7]
        regs = {0x8004: v[0], 0x8005: m["lv"], 0x8006: v[1], 0x8007: v[2], 0x8000: m.get("ability", 0),
                0x8008: v[3], 0x8009: v[4], 0x800A: v[5], 0x800B: v[6]}
        for r, x in regs.items():
            c.append(f"w16 {specvar(r):x} {x}")
        e6 = list(m.get("evs", (0,) * 6))
        for i in range(6):
            c.append(f"w16 {sb1 + VARS_OFF + 2 * i:x} {e6[i]}")
        c += debug_script(7)
    run(state_in, c, state_out)

# offsetof(struct SaveBlock1, vars): VAR_TEMP_0 is vars[0]
VARS_OFF = ev("offsetof(struct SaveBlock1, vars)")[0]

def evs(state, slot):
    base, raw, sec, subs, pers, otid = mon.read_mon(gym.T, state, slot)
    s2 = subs[2]
    return tuple(s2[0:6])  # hp, atk, def, spe, spa, spd
