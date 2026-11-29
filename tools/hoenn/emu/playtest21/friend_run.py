"""A friend trainer over four days: first meeting + win (wallpaper news), the
same day again, a RUN (forfeit, no whiteout), a loss (whiteout), a second win
(no second news).  python3 friend_run.py Route111 Bridgette"""
import sys, json
from p21lib import *
M, who = sys.argv[1], sys.argv[2]
o = obj_with(M, f"Friend{who}")
P = f"p21/fr{who}"
s = E.set_battle_style(E.set_hour("p21/late.ss", f"{P}_h.ss", 12), f"{P}_0.ss")
log = []
def rec(tag, t, extra=""):
    print(f"== {tag} {extra}"); [print("   ", x[:180]) for x in (t or [])]
    log.append({"tag": tag, "texts": t, "extra": extra})

# 1. first meeting + win
t, won = pt.battle_npc(E, s, M, o[2], o[3], f"{P}_1.ss", pre=14, post=12, shots=f"{P}_first")
rec("first", t, f"won={won}")
# 2. same day
t, st, cb = talk_obj(f"{P}_1.ss", M, o[2], o[3], presses=8, out=f"{P}_2.ss"); rec("same day", t, f"{st} {cb}")
# 3. next day: accept, then RUN
def next_day(si, so):
    c = E.clock(si); s1 = E._shift_time(si, so, 86400 - c["hour"] * 3600 + 12 * 3600)
    return E.go(s1, *map_of("Route2_hns"), 8, 52, so)
s3 = next_day(f"{P}_2.ss", f"{P}_3a.ss")
g, n = map_of(M)
for px, py, key in spots_next_to(M, o[2], o[3]):
    sw = E.go(s3, g, n, px, py, f"{P}_3b.ss")
    if E.where(sw)[1:3] == (px, py): break
t = E.talk(sw, f"{P}_3c.ss", face=key, keys=["A"] * 8, wait=90)
inb = E.where(f"{P}_3c.ss")[3]
# battle menu: RUN is bottom-right
t2 = E.talk(f"{P}_3c.ss", f"{P}_3d.ss", keys=["wait"] if False else ["B", "B", "DOWN", "RIGHT", "A", "A", "A", "A", "A", "B", "B"], wait=90)
rec("next day + RUN", t + t2, f"in_battle_before={inb} after={E.where(f'{P}_3d.ss')} cb2={E.callback2(f'{P}_3d.ss')}")
# 4. next day: lose -> whiteout
s4 = next_day(f"{P}_3d.ss", f"{P}_4a.ss")
sw = E.go(s4, g, n, px, py, f"{P}_4b.ss")
t = E.talk(sw, f"{P}_4c.ss", face=key, keys=["A"] * 8, wait=90)
p = E.s("gPlayerParty"); bm = E.s("gBattleMons")
cmds = [f"loadstate {P}_4c.ss"] + [f"w16 {p + 100 * i + 86:x} 0" for i in range(1, 6)]
for r in range(40):
    cmds += [f"w16 {bm + 42:x} 1", f"w16 {bm + 136 + 2:x} 400", f"w16 {bm + 136 + 8:x} 400", "press A 4", "wait 60"]
cmds += ["mash B 30 40", "wait 600", f"savestate {P}_4d.ss", f"shot {P}_lost.png"]
E.run(cmds)
rec("next day + LOSS", t, f"after={E.where(f'{P}_4d.ss')} cb2={E.callback2(f'{P}_4d.ss')}")
# 5. heal, next day, win again (no second wallpaper news)
s5 = next_day(E.heal(f"{P}_4d.ss", f"{P}_5h.ss"), f"{P}_5a.ss")
t, won = pt.battle_npc(E, s5, M, o[2], o[3], f"{P}_5.ss", pre=10, post=12)
rec("second win", t, f"won={won}")
json.dump(log, open(f"{P}.json", "w"), indent=1)
