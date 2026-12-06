"""2.2-37 emulator test: the TODAY rows and the PANGEA wallpaper (screenshots).

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_extras_test/journal_wallpaper_test.py OUT_DIR DAY

DAY is a game day count on which some visited biome has a shiny (shiny_test.py
prints them). With every biome visited it opens the POKéGEAR journal on TODAY,
scrolls to the end, and opens PANGEA by night and the shiny row; then, with the
heart's gate open, it opens the PC's wallpaper menu on the HOENN set and puts
PANGEA on a box. Read the screenshots.
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import pt
OUT, DAY = sys.argv[1], int(sys.argv[2])
os.makedirs(OUT, exist_ok=True)
e = pt.Emu(os.path.expanduser("~/emu/pt.gba"), os.path.expanduser("~/emu/pt.elf"), cwd=os.path.expanduser("~/emu"))
F = pt.resolve("FLAG_HOENN_PANGEA_VISITED_FIRST", "FLAG_HIDE_GOLDENROD_ROCKETS", "FLAG_HOENN_GOT_SEEKERS_JOURNAL",
               "FLAG_HOENN_PANGEA_GATE_OPENED")
clock = e.start_clock("pt/base.ss", "jw_clk.ss")
s = e._shift_time(clock, "jw_d.ss", (DAY - e.clock(clock)["days"]) * 86400)
s = e.set_hour(s, "jw_h.ss", 12)
flags = [2194, 582, 606, 771, 2204, F["FLAG_HOENN_GOT_SEEKERS_JOURNAL"], F["FLAG_HIDE_GOLDENROD_ROCKETS"],
         F["FLAG_HOENN_PANGEA_GATE_OPENED"]] + [F["FLAG_HOENN_PANGEA_VISITED_FIRST"] + i for i in range(12)]
s = e.poke(s, "jw_f.ss", flags_on=flags)

def keys(seq, gap=20):
    return sum([[f"press {k} 4", f"wait {gap}"] for k in seq], [])

# Journal: close the debug menu, START, POKéGEAR, JOURNAL.
cmds = [f"loadstate {s}"] + keys(["B", "B", "B"]) + ["wait 30"] + keys(["START", "DOWN", "A"]) + ["wait 150"] + \
       keys(["DOWN"] * 4) + keys(["A"]) + ["wait 120", f"shot {OUT}/journal_today.png"] + \
       keys(["DOWN"] * 40, 8) + ["wait 30", f"shot {OUT}/journal_today_end.png"] + \
       keys(["A"]) + ["wait 60", f"shot {OUT}/journal_shiny.png"] + keys(["B"]) + keys(["UP", "A"]) + \
       ["wait 60", f"shot {OUT}/journal_night.png"]
e.run(cmds, timeout=600)
# Wallpaper: debug menu PC/Bag -> Access PC -> SOMEONE'S PC -> MOVE POKéMON, box title, WALLPAPER.
print("journal shots done; wallpaper: see wallpaper_*.png")
cmds = [f"loadstate {s}", "wait 10", f"shot {OUT}/wallpaper_0.png"]
e.run(cmds)
