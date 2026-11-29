"""Talk to every object 2.1 added (or a filtered subset) and log text + whether the
script ended cleanly.  python3 sweep_objects.py STATE FILTER OUT.json [day hour]"""
import sys, json
from p21lib import *
state, filt, outf = sys.argv[1:4]
if len(sys.argv) > 4:
    state = E.set_weekday(state, "_sw_d.ss", sys.argv[4])
    state = E.set_hour(state, "_sw_h.ss", int(sys.argv[5]))
objs = json.load(open(os.path.join(OUT, "new_objects.json")))
res = []
for m, script, x, y, flag, gfx in objs:
    if filt not in script: continue
    t, st, cb = talk_obj(state, m, x, y)
    r = {"map": m, "script": script, "xy": [x, y], "texts": t, "status": st, "cb2": cb}
    res.append(r)
    ok = st == (2, 0) and cb == "CB2_Overworld"
    print(("OK  " if ok else "BAD ") + f"{m} {script} {x},{y} {st} {cb} :: " + " / ".join((t or ["<no text>"])[:3])[:220], flush=True)
json.dump(res, open(outf, "w"), indent=1)
