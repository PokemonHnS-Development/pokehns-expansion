"""2.2 fixes (Dec 4) emulator test: the three known 2.2 issues, before and after.

    python3 <repo>/tools/hoenn/emu/pangea_stream_test/fixes_test.py EMU_DIR OUT_DIR

EMU_DIR holds a debug ROM as pt.gba/pt.elf, the harness and mkbase.sh's pt/base.ss
(run it once on a ROM without the fixes and once with them to compare).

  a_diglett  On Pangea_TestB_hoenn by day, stand north of a DIGLETT, send it
             underground (its `invisible` bit) and step DOWN. Fixed: you walk onto
             its tile, and it stays down for the next 300 frames while you stand
             there. Before: the hidden DIGLETT blocked the step.
  b_react    Walk up to the SNORLAX (it reacts: asleep) one press at a time with only
             8 frames between presses. Fixed: every press moves you, so you reach
             (24,45), and the follower is next to you afterwards. Before: the
             reaction locked you, so some presses did nothing.
  c_gate     With FLAG_HOENN_PANGEA_GATE_OPENED set, walk east through the heart's
             doorway on Pangea_Ruins_hoenn (61,28). Fixed: no frame of the walk has
             field controls locked. Before: the doorway trigger ran a script (here
             the "shut" text, since the test sets only the flag, not the eleven
             visits; on a real save it was a short pause with no text).
"""
import os, sys, struct
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu")
import pt
EMU = os.path.abspath(os.path.expanduser(sys.argv[1] if len(sys.argv) > 1 else "~/emu"))
OUT = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else "fixes_shots")
os.makedirs(OUT, exist_ok=True)
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
OBJS = e.s("gObjectEvents")
LOCK = e.s("sLockFieldControls")
LAST = e.s("gHoennPangeaLastReaction")
GATE_FLAG = pt.resolve("FLAG_HOENN_PANGEA_GATE_OPENED")["FLAG_HOENN_PANGEA_GATE_OPENED"]


def objects(state, extra=()):
    """Every live object: (index, graphicsId, x, y, invisible); the player's tile."""
    out = e.run([f"loadstate {state}"] + [f"r32 {OBJS + 4 * k:x}" for k in range(16 * 9)] + list(extra))
    vals = [int(l.split(": ")[1], 16) for l in out if ": " in l]
    b = pt.Emu._bytes(vals[:144])
    objs, player = [], None
    for k in range(16):
        o = b[k * 36:(k + 1) * 36]
        if not o[0] & 1:
            continue
        x, y = struct.unpack_from("<hh", o, 0x10)
        if o[8] == 0xFF:
            player = (x - 7, y - 7)
        else:
            objs.append((k, struct.unpack_from("<H", o, 4)[0], x - 7, y - 7, bool(o[1] & 0x20)))
    return objs, player, vals[144:]


def species_ids(*names):
    return {pt.resolve("SPECIES_" + n)["SPECIES_" + n] for n in names}


def test_diglett():
    """Stand north of a DIGLETT's home tile; watch it every 10 frames until it has
    just gone under there, then step onto it."""
    G, N = pt.map_id("MAP_PANGEA_TESTB_HOENN")
    c = e.start_clock("pt/base.ss", "fx_clk.ss")
    day = e.set_hour(c, "fx_day.ss", 12)
    dig = species_ids("DIGLETT")
    x, y = 10, 56  # DIGLETT_HOLES' first member's home
    s = e.go(day, G, N, x, y - 1, "fx_dig0.ss")
    e.run([f"loadstate {s}", "press UP 2", "wait 4", "press DOWN 2", "wait 30", "savestate fx_dig1.ss"])  # face down
    state, was_up = "fx_dig1.ss", False
    for it in range(120):
        objs, player, _ = objects(state)
        here = [o for o in objs if o[1] & 0x8FFF in dig and (o[2], o[3]) == (x, y)]
        if here and here[0][4] and was_up:
            kk = here[0][0]
            cmds = [f"loadstate {state}", f"shot {OUT}/a_diglett_0_under.png", "press DOWN 16", "wait 20",
                    f"shot {OUT}/a_diglett_1_step.png"]
            for i in range(10):
                cmds += ["wait 30", f"r8 {OBJS + kk * 36 + 1:x}"]
            cmds += [f"shot {OUT}/a_diglett_2_after300.png", "savestate fx_dig3.ss"]
            vals = [int(l.split(": ")[1], 16) for l in e.run(cmds) if ": " in l]
            _, player3, _ = objects("fx_dig3.ss")
            stayed_down = all(v & 0x20 for v in vals)
            ok = player3 == (x, y) and stayed_down
            print(f"a_diglett: DIGLETT went under at ({x},{y}) after {it * 10} frames; you stepped from {player} "
                  f"and ended on {player3}; stayed under you for 300 frames: {stayed_down} -> {'OK' if ok else 'FAIL'}")
            return ok
        was_up = bool(here) and not here[0][4]
        nxt = f"fx_dig_t{it % 2}.ss"
        e.run([f"loadstate {state}", "wait 10", f"savestate {nxt}"])
        state = nxt
    print("a_diglett: the DIGLETT never went under on its home tile -> FAIL")
    return False


def test_react():
    G, N = pt.map_id("MAP_PANGEA_TESTB_HOENN")
    c = e.start_clock("pt/base.ss", "fx_clk.ss")
    day = e.set_hour(c, "fx_day.ss", 12)
    s = e.go(day, G, N, 24, 50, "fx_r0.ss")
    cmds = [f"loadstate {s}", f"w32 {LAST:x} 65535"]
    for i in range(5):
        cmds += ["press UP 16", "wait 8", f"shot {OUT}/b_react_{i}.png"]
    cmds += [f"r32 {LAST:x}", "wait 40", f"shot {OUT}/b_react_after.png", "savestate fx_r1.ss"]
    last = [int(l.split(": ")[1], 16) for l in e.run(cmds) if ": " in l][-1]
    lap = species_ids("LAPRAS")
    objs, player, _ = objects("fx_r1.ss")
    fol = [o for o in objs if o[1] & 0x8FFF in lap]
    near = min((abs(o[2] - player[0]) + abs(o[3] - player[1]) for o in fol), default=99)
    ok = player == (24, 45) and last != 0xFFFF and near == 1
    print(f"b_react: reaction {'none' if last == 0xFFFF else hex(last)}; after 5 presses you're at {player} "
          f"(want (24, 45)); follower {near} tile(s) away -> {'OK' if ok else 'FAIL'}")
    return ok


def test_gate():
    G, N = pt.map_id("MAP_PANGEA_RUINS_HOENN")
    s = e.poke("pt/base.ss", "fx_g0.ss", flags_on=[GATE_FLAG])
    s = e.go(s, G, N, 58, 28, "fx_g1.ss")
    cmds = [f"loadstate {s}"]
    for i in range(4):  # 58 -> 62, through the doorway (61,28); (63,28) is the join into THE HEART
        cmds += ["press RIGHT 16"] + [x for f in range(6) for x in ("wait 3", f"r8 {LOCK:x}")]
        if i == 2:
            cmds.append(f"shot {OUT}/c_gate_doorway.png")
    cmds += ["wait 20", f"shot {OUT}/c_gate_after.png", "savestate fx_g2.ss"]
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds) if ": " in l]
    locked = sum(1 for v in vals if v)
    _, player, _ = objects("fx_g2.ss")
    e.run(["loadstate fx_g2.ss", "press RIGHT 16", "wait 240", f"shot {OUT}/c_gate_heart.png", "savestate fx_g3.ss"])
    mapname = e.where("fx_g3.ss")[0]
    ok = locked == 0 and player == (62, 28) and "Heart" in mapname
    print(f"c_gate: locked in {locked}/{len(vals)} samples; you reached {player} (want (62, 28)); "
          f"one more step: {mapname} -> {'OK' if ok else 'FAIL'}")
    return ok


if __name__ == "__main__":
    r = [test_diglett(), test_react(), test_gate()]
    print("ALL OK" if all(r) else "FAILURES")
