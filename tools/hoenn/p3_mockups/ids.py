import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from mt import *
from PIL import ImageDraw
def idmap(layout, x0,y0,x1,y1, out, s=3):
    p=pair_of(layout); b,_=blocks(layout)
    rows=[r[x0:x1] for r in b[y0:y1]]
    im=p.grid(rows).resize(((x1-x0)*16*s,(y1-y0)*16*s),0); d=ImageDraw.Draw(im)
    for y,r in enumerate(rows):
        for x,m in enumerate(r):
            d.rectangle((x*16*s,y*16*s,x*16*s+30,y*16*s+10),fill=(0,0,0)); d.text((x*16*s+1,y*16*s),str(m),fill=(255,255,0))
    for x in range(x1-x0): d.text((x*16*s+20,(y1-y0)*16*s-12),str(x0+x),fill=(255,0,255))
    for y in range(y1-y0): d.text((2,y*16*s+30),str(y0+y),fill=(0,255,255))
    im.save(out)
if __name__=='__main__':
    a=sys.argv; idmap(a[1],*map(int,a[2:6]),a[6])
