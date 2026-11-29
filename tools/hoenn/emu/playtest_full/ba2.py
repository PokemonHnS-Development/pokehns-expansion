import sys, subprocess
sys.path.insert(0, "/home/user/hoenn-and-seek/tools/hoenn/emu/playtest_full")
import fp
from pt import map_of
from PIL import Image, ImageDraw, ImageFont
CASES=[("MeteorFalls_1F_1R",(23,3),"Meteor Falls: CROBAT against the north wall"),
       ("ShoalCave_LowTideEntranceRoom",(24,3),"Shoal Cave: CROBAT against the rock wall"),
       ("Route112",(11,13),"Route 112: CAMERUPT on the volcano's slope"),
       ("Route112",(29,18),"Route 112: CAMERUPT on the cliff stripes"),
       ("Route120",(13,46),"Route 120: MIGHTYENA half on the cliff edge"),
       ("LavaridgeTown",(13,2),"Lavaridge Town: NUMEL on the cliff edge")]
NEW=[("MeteorFalls_1F_1R",(23,7),"Meteor Falls: CROBAT now on open floor"),
     ("ShoalCave_LowTideEntranceRoom",(25,6),"Shoal Cave: CROBAT on a ledge top"),
     ("Route112",(14,13),"Route 112: CAMERUPT on flat rock"),
     ("Route120",(34,78),"Route 120: MIGHTYENA on the cliff top")]
def go(rom, lst, tag):
    c=["loadstate full/late_day_nt.ss"]
    for i,(m,(x,y),_) in enumerate(lst):
        g,n=map_of(m); c+=fp.warp_cmds(g,n,x,y+2,f"full/ba/f2_{tag}_{i}.png",280)
    subprocess.run(["./harness",rom],input="\n".join(c)+"\n",capture_output=True,text=True)
go("before2.gba",CASES,"before"); go("pt.gba",CASES,"after"); go("pt.gba",NEW,"new")
F=ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",22); f2=ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",18)
S=2; rowh=160*S+40; P="/mnt/project-files/hoenn-2.1/full-playtest/"
W=Image.new("RGB",(240*S*2+30,70+rowh*len(CASES)),(250,250,250)); d=ImageDraw.Draw(W)
d.text((10,10),"Pokémon whose top half covered a wall or cliff face",fill=(0,0,0),font=F)
d.text((10+120*S-40,42),"BEFORE",fill=(190,0,0),font=f2); d.text((20+240*S+120*S-30,42),"AFTER",fill=(0,130,0),font=f2)
for k,(m,_,cap) in enumerate(CASES):
    y=70+k*rowh; d.text((10,y+8),cap,fill=(0,0,0),font=f2)
    for j,w in enumerate(("before","after")):
        W.paste(Image.open(f"full/ba/f2_{w}_{k}.png").resize((240*S,160*S),Image.NEAREST),(10+j*(240*S+10),y+36))
W.save(P+"fix2_wall_overlap_before_after.png")
W=Image.new("RGB",(2*(240*S+10)+10,60+rowh*2),(250,250,250)); d=ImageDraw.Draw(W)
d.text((10,10),"Where some of them stand now",fill=(0,0,0),font=F)
for k,(m,_,cap) in enumerate(NEW):
    x=10+(k%2)*(240*S+10); y=50+(k//2)*rowh; d.text((x,y+8),cap,fill=(0,0,0),font=f2)
    W.paste(Image.open(f"full/ba/f2_new_{k}.png").resize((240*S,160*S),Image.NEAREST),(x,y+36))
W.save(P+"fix2_wall_overlap_new_spots.png")
