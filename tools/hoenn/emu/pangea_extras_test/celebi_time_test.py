"""2.2-32 emulator test: THE HEART's CELEBI flips PANGEA between day and night.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_extras_test/celebi_time_test.py OUT_DIR

Needs the debug ROM and mkbase.sh save (pt/base.ss). Starting at 1 PM, then at
10 PM: warp below CELEBI (21,18), talk, answer YES, and check after the reload
that VAR_HOENN_PANGEA_TIME is set, gTimeOfDay is the other half of the day and
FLAG_DAY_POKEMON / FLAG_NIGHT_POKEMON swapped (so the other groups stream in);
talk again and check it's back to the clock. Then flip once more and warp to
ILEX FOREST: the flip must be gone there. Screenshots go to OUT_DIR.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = sys.argv[1]
sys.path.insert(0, os.path.join(HERE, ".."))
import pt

EMU = os.path.expanduser("~/emu")
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
VAR_TIME = 0x7130
NIGHT = 3
C = pt.resolve("FLAG_DAY_POKEMON", "FLAG_NIGHT_POKEMON")
DAYF, NIGHTF = C["FLAG_DAY_POKEMON"], C["FLAG_NIGHT_POKEMON"]
HG, HN = pt.map_id("MAP_PANGEA_HEART_HOENN")
IG, IN = pt.map_id("MAP_ILEX_FOREST_HNS")


def state(s):
    tod = int(e.run([f"loadstate {s}", "wait 2", f"r8 {e.s('gTimeOfDay'):x}"])[0].split(": ")[1], 16)
    return {"var": e.getvar(s, VAR_TIME), "night": tod == NIGHT,
            "dayflag": e.getflag(s, DAYF), "nightflag": e.getflag(s, NIGHTF)}


def flip(s, out, label):
    texts = e.talk(s, out, face="UP", presses=7, wait=120, shots=f"{OUT}/{label}")
    e.run([f"loadstate {out}", "wait 300", f"savestate {out}", f"shot {OUT}/{label}_after.png"])
    return texts


def main():
    ok = True
    clock = e.start_clock("pt/base.ss", "ct_clk.ss")
    for hour in (13, 22):
        s = e.set_hour(clock, "ct_h.ss", hour)
        s = e.go(s, HG, HN, 21, 19, "ct_go.ss")
        e.run([f"loadstate {s}", "wait 120", f"shot {OUT}/h{hour}_before.png"])
        before = state(s)
        texts = flip(s, "ct_f1.ss", f"h{hour}_flip")
        after = state("ct_f1.ss")
        texts2 = flip("ct_f1.ss", "ct_f2.ss", f"h{hour}_back")
        back = state("ct_f2.ss")
        want = 2 if hour == 13 else 1
        good = (before["var"] == 0 and after["var"] == want and after["night"] != before["night"]
                and after["dayflag"] == before["nightflag"] and back["var"] == 0
                and back["night"] == before["night"])
        print(f"{hour}:00 before {before}\n  after  {after}\n  back   {back}\n  texts {texts}\n  texts2 {texts2}\n  -> {'OK' if good else 'BAD'}")
        ok &= good
    # Flip, then leave PANGEA: the flip is cleared.
    s = e.set_hour(clock, "ct_h.ss", 13)
    s = e.go(s, HG, HN, 21, 19, "ct_go.ss")
    flip(s, "ct_f1.ss", "leave_flip")
    s = e.go("ct_f1.ss", IG, IN, 32, 38, "ct_ilex.ss")
    e.run([f"loadstate {s}", "wait 120", f"shot {OUT}/leave_ilex.png"])
    left = state(s)
    good = left["var"] == 0 and not left["night"]
    print(f"left PANGEA: {left} -> {'OK' if good else 'BAD'}")
    ok &= good
    print("ALL OK" if ok else "FAILED")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
