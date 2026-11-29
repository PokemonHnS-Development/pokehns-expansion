"""Talk to a trainer until the battle starts and print the foe's species/levels,
then auto-win.  python3 battle_levels.py STATE MAP X Y TAG"""
import sys
from p21lib import *
state, M, x, y, tag = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
g, n = map_of(M)
for px, py, key in spots_next_to(M, x, y):
    s = E.go(E.heal(state, "_bl_h.ss"), g, n, px, py, "_bl_w.ss")
    if E.where(s)[1:3] != (px, py): continue
    t = E.talk(s, f"p21/{tag}_pre.ss", face=key, keys=["A"] * 8, wait=90, shots=f"p21/{tag}_pre")
    if not E.where(f"p21/{tag}_pre.ss")[3]: continue
    ep = E.s("gEnemyParty")
    raw = E.run([f"loadstate p21/{tag}_pre.ss"] + [f"r8 {ep + i * 100 + 0x54:x}" for i in range(6)])
    print(tag, "texts:", [x[:100] for x in t])
    print(tag, "levels:", [int(l.split(': ')[1], 16) for l in raw])
    E.steps(f"p21/{tag}_pre.ss", "_bl_s.ss", [("wait", 200), ("shot", f"p21/{tag}_battle.png")])
    st = f"p21/{tag}_pre.ss"
    for k in range(30):
        ft, still = E.fight(st, "_bl_f.ss", rounds=6); st = "_bl_f.ss"; E.unstick_party(st)
        if not still: break
    t2 = E.talk(st, f"p21/{tag}_post.ss", keys=["A"] * 8, wait=100, shots=f"p21/{tag}_post")
    print(tag, "after:", [x[:120] for x in t2], E.where(f"p21/{tag}_post.ss"), script_status(f"p21/{tag}_post.ss"))
    break
