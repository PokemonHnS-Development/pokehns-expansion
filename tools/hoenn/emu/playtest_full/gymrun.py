import sys, json
from gym import *
def gym(prev, tag, team, mapname, x, y, extra_flags=(), vars_=None, talkn=8):
    d = f"full/gym/{tag}"
    T.poke(prev, f"{d}_p.ss", flags_on=[2406] + list(extra_flags), vars_=vars_ or {})
    set_party(f"{d}_p.ss", f"{d}_party.ss", team)
    print("party", fp.party(f"{d}_party.ss"))
    print("at", warp(f"{d}_party.ss", f"{d}_in.ss", mapname, x, y + 1))
    run(f"{d}_in.ss", [f"shot {d}_00in.png"])
    talk_up(f"{d}_in.ss", f"{d}_talk.ss", f"{d}_t", n=talkn)
    ok = mash_until_battle(f"{d}_talk.ss", d)
    print("battle", ok)
    if not ok: return
    import smart
    s = f"{d}_talk.ss"
    for k in range(3):
        won, texts = smart.battle(s, f"{d}_after.ss", tag=f"gym/{tag}b{k}", max_chunks=40)
        s = f"{d}_after.ss"
        if not fp.in_battle(s): break
    print("won", won)
    print("\n".join(texts[-30:]))
    print("party after", fp.party(f"{d}_after.ss"))
    c = []
    for i in range(16): c += ["press A 4", "wait 70", f"shot {d}z_{i:02d}.png"]
    run(f"{d}_after.ss", c, f"{d}_done.ss")
    print("where", T.where(f"{d}_done.ss"))
