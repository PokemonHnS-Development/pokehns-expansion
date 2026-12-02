"""2.2-31 emulator test: your follower keeps its eyes on a nearby legend.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_extras_test/stare_test.py OUT_DIR

Needs the debug ROM and mkbase.sh save (lead LAPRAS follows you outdoors). For a
few legendary members it warps next to their spot, takes one step so the
follower comes out, then stands still and samples every 40 frames: while the
legend is within 7 tiles of you (and the 2.2-10 reaction, if any, is over), the
follower must face it (the way src/hoenn_pangea_behaviour.c's DirectionToward
picks). A screenshot of the first and last sample goes to OUT_DIR.
"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = sys.argv[1]
sys.argv = [sys.argv[0], OUT]
sys.path.insert(0, os.path.join(HERE, "..", "pangea_stream_test"))
import vignette_test as vt
import pt
e = vt.e
DIRS = {1: "S", 2: "N", 3: "W", 4: "E"}
CASES = [("FROST", "ARTICUNO", 12), ("HIGHLANDS", "ZAPDOS", 12), ("EMBER", "ENTEI", 22), ("HEART", "MEW", 12)]


def toward(fx, fy, tx, ty):
    dx, dy = tx - fx, ty - fy
    if abs(dx) >= abs(dy):
        return 4 if dx > 0 else 3
    return 1 if dy > 0 else 2


def sample(state, species, label, n=8):
    objs = e.s("gObjectEvents")
    cmds = [f"loadstate {state}"]
    for i in range(n):
        cmds += ["wait 40"] + [f"r32 {objs + 4 * k:x}" for k in range(16 * 9)]
        if i in (0, n - 1):
            cmds.append(f"shot {OUT}/stare_{label}_{i}.png")
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds) if ": " in l]
    rows = []
    for i in range(n):
        b = pt.Emu._bytes(vals[i * 144:(i + 1) * 144])
        player = fol = leg = None
        for k in range(16):
            o = b[k * 36:(k + 1) * 36]
            if not o[0] & 1:
                continue
            x, y = struct.unpack_from("<hh", o, 0x10)
            if o[8] == 0xFF:
                player = (x - 7, y - 7)
            elif o[8] == 0xFE:
                fol = (x - 7, y - 7, o[0x18] & 0xF)
            elif struct.unpack_from("<H", o, 4)[0] & 0xFFF == species:
                leg = (x - 7, y - 7)
        rows.append((player, fol, leg))
    return rows


def main():
    clock = e.start_clock("pt/base.ss", "st_clk.ss")
    ok = True
    for biome, name, hour in CASES:
        mapname = vt.lay.MAPS[biome]
        G, N = pt.map_id("MAP_" + mapname.upper())
        members, vigs = vt.load(mapname)
        m = next(mm for mm in members if mm["species"] == name)
        species = pt.resolve("SPECIES_" + name)["SPECIES_" + name]
        s = e.set_hour(clock, "st_h.ss", hour)
        at = vt.stand_tile(mapname, vigs[m["vig"]]["area"], members)
        s = e.go(s, G, N, at[0], at[1], "st_go.ss")
        # One step south and back, so the follower is out next to you.
        e.run([f"loadstate {s}", "press DOWN 16", "wait 30", "press UP 16", "wait 200", "savestate st_step.ss"])
        rows = sample("st_step.ss", species, biome.lower())
        checked, bad = 0, 0
        for player, fol, leg in rows:
            if not (player and fol and leg):
                continue
            if abs(leg[0] - player[0]) + abs(leg[1] - player[1]) > 7:
                continue
            checked += 1
            if fol[2] != toward(fol[0], fol[1], *leg):
                bad += 1
        good = checked >= 3 and bad == 0
        ok &= good
        print(f"{biome} {name} at {at}: " + " ".join(
            f"[fol {f[:2] if f else None} {DIRS.get(f[2]) if f else ''} leg {l}]" for _, f, l in rows) +
            f" -> {checked} close samples, {bad} not facing it -> {'OK' if good else 'FAIL'}")
    print("ALL OK" if ok else "FAILURES")


main()
