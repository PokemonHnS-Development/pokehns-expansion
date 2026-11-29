import sys, os, subprocess, json
sys.path.insert(0, "/home/user/hoenn-and-seek/tools/hoenn/emu/playtest_full")
import fp
from pt import map_of
from PIL import Image, ImageDraw
CASES = [
 ("EverGrandeCity", (33,45), (29,10), "ALTARIA on the waterfall cliff"),
 ("FallarborTown", (13,2), None, "SKARMORY and SPINDA on the north cliff"),
 ("JaggedPass", (9,40), (25,21), "CAMERUPT on a treetop"),
 ("FortreeCity", (14,7), None, "SWABLU in a tree trunk"),
 ("Route104", (12,5), None, "MIGHTYENA on a treetop"),
 ("LavaridgeTown", (2,2), None, "SLUGMA on the cliff corner"),
 ("Route119", (33,33), (33,137), "ARIADOS and LINOONE on treetops"),
 ("PetalburgWoods", (31,16), None, "BEAUTIFLY on a treetop"),
 ("Route120", (15,57), (13,46), "MIGHTYENA on a treetop"),
 ("GraniteCave_B1F", (16,23), (15,17), "AGGRON on a ridge wall"),
 ("MtPyre_Exterior", (32,5), (2,39), "DUSCLOPS and PELIPPER on a cliff face"),
 ("Route114", (34,52), (35,28), "ALTARIA on a rock face"),
]
def jobs(rom, which):
    c = []; files = []
    for i,(m,old,new,cap) in enumerate(CASES):
        g,n = map_of(m)
        for tag,pos in (("old",old),("new",new)):
            if pos is None: continue
            f = f"full/ba/{i:02d}_{which}_{tag}.png"
            c += fp.warp_cmds(g, n, pos[0], pos[1]+2, f, 280)
    out = ["loadstate full/late_day.ss"] + c
    subprocess.run(["./harness", rom], input="\n".join(out)+"\n", capture_output=True, text=True, timeout=1200)
jobs("before.gba", "before"); jobs("pt.gba", "after")
