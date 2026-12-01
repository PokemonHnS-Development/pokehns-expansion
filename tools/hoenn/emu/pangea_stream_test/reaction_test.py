"""2.2-10 emulator test: your follower reacts to Pangea's vignettes, on Pangea_TestB_hoenn.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_stream_test/reaction_test.py OUT_DIR

Needs the debug ROM and mkbase.sh save (lead LAPRAS, which follows you outdoors).
Each case warps a few tiles from a vignette, walks toward it a tile at a time and,
after every step, reads `gHoennPangeaLastReaction` (src/hoenn_pangea_reactions.c: the
vignette and kind of the last reaction) and resets it. Checks:

  LAPRAS -> the LAPRAS ferry    family (once), then the MAGIKARP     type
  LAPRAS -> the SNORLAX          generic
  PIKACHU (lead rewritten) -> PLUSLE and MINUN    pair
  walking back past a vignette that already reacted: no second reaction

A screenshot 30 frames after each step goes to OUT_DIR.
"""
import os, sys, struct
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu")
import pt, mon
EMU = os.path.expanduser("~/emu")
OUT = sys.argv[1] if len(sys.argv) > 1 else "reaction_shots"
os.makedirs(OUT, exist_ok=True)
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
G, N = pt.map_id("MAP_PANGEA_TESTB_HOENN")
KINDS = ["family", "pair", "legend", "type", "generic"]
H = open(ROOT + "/src/data/hoenn_pangea_vignettes.h").read()
VIGS = __import__("re").findall(r"// (\w+)\n", H.split("sPangeaVignettes_Pangea_TestB[]")[1].split("};")[0])
KEY = {"U": "UP", "D": "DOWN", "L": "LEFT", "R": "RIGHT"}

def set_species(state_in, state_out, slot, species):
    base, raw, sec, subs, pers, otid = mon.read_mon(e, state_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    w = struct.unpack_from("<H", sec, i0)[0]
    struct.pack_into("<H", sec, i0, (w & ~0x7FF) | species)
    chk = 0
    for i in range(12):
        v = struct.unpack_from("<I", sec, i * 4)[0]
        chk += v + (v >> 16)
    key = pers ^ otid
    cmds = [f"loadstate {state_in}", f"w16 {base + 28:x} {chk & 0xFFFF}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {struct.unpack_from('<I', sec, i * 4)[0] ^ key}" for i in range(12)]
    e.run(cmds + [f"savestate {state_out}"])
    return state_out

def walk_watch(state, path, label, state_out=None):
    """Walk `path` a tile at a time; after each step (and the reaction, if any, is
    over), the reactions that happened during it: (vignette key, kind)."""
    last = e.s("gHoennPangeaLastReaction")
    cmds = [f"loadstate {state}", f"w32 {last:x} 65535"]
    for i, c in enumerate(path):
        cmds += [f"press {KEY[c]} 16", "wait 30", f"shot {OUT}/{label}_{i:02d}.png", "wait 150",
                 f"r32 {last:x}", f"w32 {last:x} 65535"]
    if state_out:
        cmds.append(f"savestate {state_out}")
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds, timeout=900) if ": " in l]
    return [[] if v == 0xFFFF else [(VIGS[v >> 8], KINDS[v & 0xFF])] for v in vals]

def find(state, names):
    """Tiles of the live Pokémon objects of these species, and the player's."""
    ids = [pt.resolve("SPECIES_" + n)["SPECIES_" + n] for n in names]
    objs = e.s("gObjectEvents")
    v = [int(l.split(": ")[1], 16) for l in e.run([f"loadstate {state}"] + [f"r32 {objs + 4 * k:x}" for k in range(16 * 9)]) if ": " in l]
    b = pt.Emu._bytes(v)
    tiles, player = [], None
    for k in range(16):
        o = b[k * 36:(k + 1) * 36]
        if not o[0] & 1:
            continue
        x, y = struct.unpack_from("<hh", o, 0x10)
        if o[8] == 0xFF:
            player = (x - 7, y - 7)
        elif struct.unpack_from("<H", o, 4)[0] & 0x8FFF in ids:
            tiles.append((x - 7, y - 7))
    return player, tiles

def chase(state, names, label, rounds=8):
    """Walk toward the nearest of these Pokémon (they move: look again every 3 steps)."""
    got = []
    for r in range(rounds):
        player, tiles = find(state, names)
        paths = [p for p in (pt.bfs_path("Pangea_TestB_hoenn", player, t) for t in tiles) if p]
        if not paths:
            path = "U"
        else:
            path = min(paths, key=len)[:-1][:3] or "U"
        nxt = f"rt_{label}_{r}.ss"
        got += walk_watch(state, path, f"{label}_{r}", nxt)
        state = nxt
        if any(got):
            break
    return got

def report(label, got, want):
    seen = [k for step in got for _, k in step]
    ok = seen == want
    print(f"{label}: reactions {seen} (want {want}) -> {'OK' if ok else 'FAIL'}")
    for i, s in enumerate(got):
        if s:
            print(f"   step {i}: {s} (shot {label}_{i:02d}.png)")
    return ok

if __name__ == "__main__":
    c = e.start_clock("pt/base.ss", "rt_clk.ss")
    day = e.set_hour(c, "rt_day.ss", 12)
    results = []
    # 1. Along the shore: the ferry (family), the MAGIKARP (type), then back (nothing new).
    s = e.go(day, G, N, 24, 15, "rt_shore.ss")
    results.append(report("a_shore", walk_watch(s, "LLLLLLLLLL" + "RRRRRR", "a_shore"), ["family", "type"]))
    # 2. Up to the SNORLAX: generic.
    s = e.go(day, G, N, 24, 50, "rt_snorlax.ss")
    results.append(report("b_snorlax", walk_watch(s, "UUU", "b_snorlax"), ["generic"]))
    # 3. PIKACHU in the lead, to PLUSLE and MINUN: pair.
    pika = pt.resolve("SPECIES_PIKACHU")["SPECIES_PIKACHU"]
    s = set_species(day, "rt_pika.ss", 0, pika)
    s = e.go(s, G, N, 20, 91, "rt_play.ss")
    results.append(report("c_pair", chase(s, ("PLUSLE", "MINUN"), "c_pair"), ["pair"]))
    print("ALL OK" if all(results) else "FAILURES")
