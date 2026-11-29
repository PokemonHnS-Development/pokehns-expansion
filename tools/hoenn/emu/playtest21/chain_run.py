"""Play a leader's weekend chain end to end, one step per weekend, with a
save + reload from flash after step 2.  python3 chain_run.py MISTY"""
import sys, json
from p21lib import *
K = sys.argv[1]
ch = next(c for c in json.load(open(os.path.join(pt.ROOT, "data/hoenn/fan_chains.json")))["chains"] if c["key"] == K)
lw = next(l for l in json.load(open(os.path.join(pt.ROOT, "data/hoenn/leader_weekends.json")))["leaders"] if l["key"] == K)
spot = lw["spot"]
spot_map = spot["map"] if isinstance(spot, dict) else spot
spot_obj = obj_with(spot_map, f"Weekend_{K}")
places = []
for st in ch["steps"]:
    if st == "spot": places.append((spot_map, spot_obj))
    else:
        m = next((mm for mm, sc, x, y, fl, g in json.load(open(os.path.join(OUT, "new_objects.json"))) if fl == st), None)
        places.append((m, obj_with(m, st)))
s = "p21/late.ss"
log = []
for i, (m, o) in enumerate(places):
    s = E.next_week(s, f"p21/ch{K}_{i}a.ss"); s = E.go(s, *map_of("Route2_hns"), 8, 52, f"p21/ch{K}_{i}b.ss")
    s = E.set_weekday(s, f"p21/ch{K}_{i}c.ss", "SAT"); s = E.set_hour(s, f"p21/ch{K}_{i}d.ss", 12)
    t, st, cb = talk_obj(s, m, o[2], o[3], keys=["A"] * 22, wait=90, shots=f"p21/ch{K}_{i}", out=f"p21/ch{K}_{i}e.ss")
    sv = E.getvar(f"p21/ch{K}_{i}e.ss", resolve(ch["stage_var"])[ch["stage_var"]])
    print(f"step {i} {m} {o[2]},{o[3]} stage->{sv} {st} {cb}")
    for x in t or []: print("   ", x[:200])
    log.append({"step": i, "map": m, "texts": t, "stage": sv, "status": st, "cb2": cb})
    s = f"p21/ch{K}_{i}e.ss"
    if i == 1:
        s = save_reload(s, f"p21/ch{K}_reload.ss", f"p21/ch{K}.sav", shot=f"p21/ch{K}_reload.png")
        print("after reload: stage", E.getvar(s, resolve(ch["stage_var"])[ch["stage_var"]]), E.where(s))
json.dump(log, open(f"p21/chain_{K}.json", "w"), indent=1)
