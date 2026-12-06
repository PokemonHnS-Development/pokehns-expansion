"""Shared helpers for Claude's 2.1 playtest (2.1-37 prep, Nov 29).
Run from ~/emu (pt.gba/pt.elf = the hoenn-2.1 debug build). See README.md here."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
from pt import Emu, objects, spots_next_to, map_of, bfs_path, resolve

OUT = os.path.expanduser("~/emu/p21")
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
_F = {}
def F(name):
    if name not in _F: _F.update({k: v for k, v in resolve(name).items()})
    return _F[name]

def script_status(state):
    """(script context status, field controls locked): 2/0 = idle."""
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    return (w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF

def late_state(out="p21/late.ss"):
    """Hoenn save after Birch (setup.sh), clock running, every Johto/Kanto/Hoenn
    leader beaten, Wallace + Brendan & May beaten, POKéGEAR with phone/radio/journal."""
    if os.path.exists(out): return out
    s = E.start_clock(E.menu("pt/birch1.ss", "_l0.ss"), "_l1.ss")
    fl = json.load(open(os.path.join(OUT, "flags.json")))
    on = [v for k, v in fl.items() if k not in ("FLAG_DISABLE_TRAINERS",)]
    E.poke(s, out, flags_on=on)
    return out

def talk_obj(state, map_name, x, y, presses=10, keys=None, wait=100, shots=None, out="_to.ss"):
    """Warp next to (x,y) on map_name, face it, press keys; returns
    (texts, (status, locked), callback2) after a few extra B presses."""
    g, n = map_of(map_name)
    for px, py, key in spots_next_to(map_name, x, y):
        try: s = E.go(state, g, n, px, py, "_tw.ss")
        except Exception: continue
        if E.where(s)[1:3] != (px, py): continue
        ks = keys or (["A"] + ["B"] * (presses - 1))
        t = E.talk(s, out, face=key, keys=ks, wait=wait, shots=shots)
        E.steps(out, out, [("B", 4), ("wait", 60)] * 4)
        return t, script_status(out), E.callback2(out)
    return None, None, None

def save_reload(state_in, state_out, sav, shot=None):
    """Save from the START menu into `sav` (flash), boot a fresh emulator from
    that file, CONTINUE, and savestate the result. Proves state survives flash."""
    p = os.path.join(E.cwd, sav)
    if os.path.exists(p): os.remove(p)
    E.run([f"load {sav}", f"loadstate {state_in}", "press B 4", "wait 30", "press START 4", "wait 40"]
          + ["press DOWN 4", "wait 10"] * 4 + ["press A 4", "wait 60", "mash A 10 40", "wait 300"])
    assert os.path.exists(p), "no .sav written"
    E.run([f"load {sav}", "wait 300", "mash START 6 40", "mash A 3 60", "wait 400", "press B 4", "wait 60",
           f"savestate {state_out}"] + ([f"shot {shot}"] if shot else []))
    return state_out

def obj_with(map_name, needle):
    for o in objects(map_name):
        if needle in str(o[4]) or needle == o[5]: return o
