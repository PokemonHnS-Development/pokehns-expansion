"""Write ~/emu/p21/new_objects.json: every object on a map that 2.1 added or
moved since BASE (default: where hoenn-2.1 left hoenn).  python3 new_objects.py [BASE]"""
import json, os, subprocess, sys
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
base = sys.argv[1] if len(sys.argv) > 1 else subprocess.run(
    ["git", "merge-base", "origin/hoenn", "HEAD"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
files = subprocess.run(["git", "diff", "--name-only", base, "HEAD", "--", "data/maps/*/map.json"],
                       cwd=ROOT, capture_output=True, text=True).stdout.split()
new = []
for f in files:
    cur = json.load(open(os.path.join(ROOT, f)))
    r = subprocess.run(["git", "show", f"{base}:{f}"], cwd=ROOT, capture_output=True, text=True)
    old = json.loads(r.stdout) if r.returncode == 0 else {}
    seen = {(o["script"], o["x"], o["y"]) for o in old.get("object_events") or []}
    for o in cur.get("object_events") or []:
        if (o["script"], o["x"], o["y"]) not in seen:
            new.append((f.split("/")[2], o["script"], o["x"], o["y"], o.get("flag"), o["graphics_id"]))
out = os.path.expanduser("~/emu/p21/new_objects.json")
os.makedirs(os.path.dirname(out), exist_ok=True)
json.dump(new, open(out, "w"), indent=0)
print(len(new), "objects on", len({m for m, *_ in new}), "maps ->", out)
