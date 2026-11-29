"""Full playtest helpers (Nov 29). Import from ~/emu: sys.path has tools/hoenn/emu.

run(state_in, cmds, state_out=None, tag=None): run harness commands from a state; if tag,
'shot' commands without a name get numbered names full/<tag>_NN.png.
A(n, gap, tag): n A presses with a screenshot after each.
"""
import os, re, subprocess, sys
EMU_TOOLS = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, EMU_TOOLS)
from pt import Emu, decode  # noqa
E = Emu("pt.gba", "pt.elf")
SH = []

def run(state_in, cmds, state_out=None, tag=None):
    out, k = [], 0
    if state_in: out.append(f"loadstate {state_in}")
    for c in cmds:
        if c == "shot":
            k += 1; f = f"full/{tag}_{k:02d}.png"; SH.append(f); out.append(f"shot {f}")
        else: out.append(c)
    if state_out: out.append(f"savestate {state_out}")
    r = subprocess.run(["./harness", "pt.gba"], input="\n".join(out) + "\n", capture_output=True, text=True, timeout=1200)
    return r.stdout

def presses(keys, gap=40, shot=True):
    c = []
    for k in keys:
        if k.startswith("w"): c.append(f"wait {k[1:]}"); continue
        hold = 16 if k in ("UP", "DOWN", "LEFT", "RIGHT") else 4
        c += [f"press {k} {hold}", f"wait {gap}"] + (["shot"] if shot else [])
    return c

def montage(out, files, cols=5):
    subprocess.run(["python3", os.path.join(os.path.dirname(os.path.abspath(__file__)), "montage.py"), out, str(cols)] + files)

M = {"U": "UP", "D": "DOWN", "L": "LEFT", "R": "RIGHT"}
def walk(path, every=1):
    """'UURR' -> commands, a numbered shot every `every` steps."""
    c = []
    for i, ch in enumerate(path):
        c += [f"press {M[ch]} 16", "wait 4"]
        if every and (i + 1) % every == 0: c.append("shot")
    return c

def amash(n, gap=60, every=1, key="A"):
    c = []
    for i in range(n):
        c += [f"press {key} 4", f"wait {gap}"]
        if every and (i + 1) % every == 0: c.append("shot")
    return c

def step(tag, state_in, cmds, state_out, cols=6, show=True):
    SH.clear()
    run(state_in, cmds, state_out, tag)
    if show: montage(f"/tmp/{tag}.png", list(SH), cols)
    return E.where(state_out)
