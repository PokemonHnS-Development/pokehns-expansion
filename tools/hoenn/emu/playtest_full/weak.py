import fp, smart
def battle_weak(s, out, tag, chunks=30):
    E = fp.E; bm = E.s("gBattleMons")
    for k in range(chunks):
        if not fp.in_battle(s): return True
        hp = [int(l.split(": ")[1], 16) for l in E.run([f"loadstate {s}", f"r16 {bm+136+42:x}", f"r16 {bm+136*3+42:x}"])]
        cmds = [f"loadstate {s}"]
        for b, h in zip((1, 3), hp):
            if h > 1: cmds.append(f"w16 {bm+136*b+42:x} 1")
        E.run(cmds + [f"savestate {out}"]); s = out
        smart.battle(s, out, f"{tag}{k:02d}_", max_chunks=1); s = out
    return not fp.in_battle(s)
