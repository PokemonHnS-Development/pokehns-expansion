"""DAN at the Pewter Museum over seven weeks: every installment of every
episode, the WAIT answer (and its replay menu) mid-week, DONE at the end, and a
save + reload in the middle of an episode."""
from p21lib import *
M = "PewterCity_Museum_2F_hns"
o = obj_with(M, "EventScript_Dan")
VE, VP = [resolve(v)[v] for v in ("VAR_HOENN_DAN_EPISODE", "VAR_HOENN_DAN_PART")]
s = E.set_hour("p21/late.ss", "p21/dan_0.ss", 12)
for week in range(8):
    if week:
        s = E.next_week(s, f"p21/dan_w{week}a.ss"); s = E.go(s, *map_of("Route2_hns"), 8, 52, f"p21/dan_w{week}b.ss")
        s = E.set_hour(s, f"p21/dan_w{week}c.ss", 12)
    for talk in range(9):
        t, st, cb = talk_obj(s, M, o[2], o[3], keys=["A"] * 16 + ["B"] * 4, wait=80, out=f"p21/dan_{week}_{talk}.ss")
        s = f"p21/dan_{week}_{talk}.ss"
        ep, part = E.getvar(s, VE), E.getvar(s, VP)
        head = (t or ["<none>"])[0][:90]
        print(f"week {week} talk {talk}: ep {ep} part {part} {st} {cb} | {head} ... {(t or [''])[-1][:90]}", flush=True)
        if st != (2, 0): print("  !! script not idle", t)
        if any("next week" in x.lower() or "come back" in x.lower() or "replay" in x.lower() or "again" in x.lower() for x in (t or [])[:2]) and talk: break
    if week == 2:
        s = save_reload(s, "p21/dan_reload.ss", "p21/dan.sav"); print("reload:", E.getvar(s, VE), E.getvar(s, VP))
