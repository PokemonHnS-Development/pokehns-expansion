"""New game for the full playtest: options CUSTOM + LEVEL CAP NORMAL, player GOLD,
clock accepted, calendar SUNDAY, Mom, Elm, CYNDAQUIL (no nickname). Ends in Elm's lab
(full/start.ss) and sets the time to 10:00."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fp import *
P = lambda k, n=1, g=40: [f"press {k} 4", f"wait {g}"] * n
c = ["wait 300", "mash START 6 40", "mash A 2 60", "wait 120"] + P("A", 29) + P("A", 6, 50)
for x in ["B", "DOWN", "A", "DOWN", "RIGHT", "RIGHT", "A", "UP", "RIGHT", "RIGHT", "RIGHT", "A", "UP", "LEFT", "LEFT", "A"]:
    c += [f"press {x} 4", "wait 12"]
c += ["press START 4", "wait 30", "press A 4", "wait 60"] + P("A", 13, 50)
c += ["press RIGHT 4", "wait 20"] + P("R", 4, 30) + ["press DOWN 4", "wait 15", "press RIGHT 4", "wait 15"] + P("R", 2, 30)
c += ["press A 4", "wait 60"] + P("A", 26, 60) + ["wait 200"]
c += walk("RRUR", 0) + walk("RRRUUU", 0) + ["wait 60"] + P("A", 16, 70)              # bedroom -> clock
c += ["press B 4", "wait 30", "press A 4", "wait 30", "press UP 4", "wait 20", "press A 4", "wait 60"] + P("A", 12, 70)
c += ["press B 4", "wait 30"] + walk("L", 0) + ["wait 90"] + P("A", 30, 60)
c += ["press B 4", "wait 10", "press LEFT 20", "wait 100"] + P("A", 30, 60)
c += walk("DL", 0) + P("A", 36, 60) + ["press B 4", "wait 20"] + walk("LDDDD", 0) + ["wait 90"]
c += walk("D" + "L" * 10 + "UUU", 0) + ["wait 90"] + P("A", 40, 60)
run(None, c + ["shot full/ng_a.png"], "full/ng_a.ss")
print(E.where("full/ng_a.ss"))
