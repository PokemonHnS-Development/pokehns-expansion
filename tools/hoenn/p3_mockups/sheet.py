import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from room import *
from PIL import ImageFont
F = lambda n, b=False: ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans%s.ttf" % ("-Bold" if b else ""), n)
_full = {}
def exterior(layout, box, margin=2):
    """box = (x, y, w, h) of the building in map tiles. Returns a crop with grid + outline (1x)."""
    if layout not in _full:
        from render_layout import render_image
        lid = LAYOUTS[layout]["id"]; _full[layout] = render_image(lid)
    im = _full[layout]; x, y, w, h = box
    x0, y0 = max(0, x-margin), max(0, y-margin)
    x1, y1 = min(im.width//16, x+w+margin), min(im.height//16, y+h+margin)
    c = im.crop((x0*16, y0*16, x1*16, y1*16)).convert("RGB")
    return c, (x-x0, y-y0, w, h)
def gridify(im, s, box=None, color=(255,0,255)):
    im = im.resize((im.width*s, im.height*s), Image.NEAREST)
    d = ImageDraw.Draw(im, "RGBA")
    for gx in range(0, im.width, 16*s): d.line((gx, 0, gx, im.height), fill=(255,255,255,45))
    for gy in range(0, im.height, 16*s): d.line((0, gy, im.width, gy), fill=(255,255,255,45))
    if box:
        x, y, w, h = box
        for k in range(3): d.rectangle((x*16*s-k, y*16*s-k, (x+w)*16*s+k-1, (y+h)*16*s+k-1), outline=color)
    return im
def panel(img, title, sub, s=2):
    W = max(img.width, 10)
    out = Image.new("RGB", (W, img.height + 46), (24,24,28)); d = ImageDraw.Draw(out)
    d.text((0, 2), title, font=F(15, True), fill=(255,255,255))
    d.text((0, 22), sub, font=F(12), fill=(190,190,200))
    out.paste(img, (0, 46)); return out
def labels(im, room, s):
    d = ImageDraw.Draw(im, "RGBA")
    for (x, y, t, col) in room.marks:
        f = F(11, True); tw = d.textlength(t, font=f)
        cx, cy = x*16*s + 8*s, y*16*s + 8*s
        d.rounded_rectangle((cx-tw/2-4, cy-8, cx+tw/2+4, cy+8), 4, fill=col+(220,))
        d.text((cx-tw/2, cy-7), t, font=f, fill=(255,255,255))
    return im
def row(panels, gap=24, bg=(24,24,28)):
    W = sum(p.width for p in panels) + gap*(len(panels)-1); H = max(p.height for p in panels)
    o = Image.new("RGB", (W, H), bg); x = 0
    for p in panels: o.paste(p, (x, 0)); x += p.width + gap
    return o
def column(imgs, gap=28, pad=24, bg=(24,24,28), header=None):
    W = max(i.width for i in imgs) + pad*2
    hh = 0
    if header:
        dd = ImageDraw.Draw(Image.new("RGB", (1, 1))); lines = []
        for para in header[1].split("\n"):
            cur = ""
            for w in para.split():
                if dd.textlength(cur + " " + w, font=F(13)) > W - 2*pad: lines.append(cur); cur = w
                else: cur = (cur + " " + w).strip()
            lines.append(cur)
        header = (header[0], "\n".join(lines))
        while dd.textlength(header[0], font=F(24, True)) > W - 2*pad and len(header[0]) > 10: header = (header[0].replace(" (2.3 P3 mockup,", "\n(2.3 P3 mockup,", 1), header[1]); break
        hh = 30 + 18*len(lines) + 12 + (30 if "\n" in header[0] else 0)
    H = sum(i.height for i in imgs) + gap*(len(imgs)-1) + pad*2 + hh
    o = Image.new("RGB", (W, H), bg); d = ImageDraw.Draw(o); y = pad
    if header:
        d.multiline_text((pad, pad), header[0], font=F(24, True), fill=(255,255,255))
        d.multiline_text((pad, pad+34+(30 if "\n" in header[0] else 0)), header[1], font=F(13), fill=(200,200,210), spacing=4); y += hh
    for i in imgs:
        o.paste(i, (pad, y)); y += i.height + gap
        if i is not imgs[-1]: d.line((pad, y-gap//2, W-pad, y-gap//2), fill=(60,60,70), width=2)
    return o
def building(layout, box, title, purpose, floors, s=2):
    """floors = [(name, Room)]."""
    ext, b = exterior(layout, box)
    ps = [panel(gridify(ext, s, b), "Outside", "%d x %d tiles (outlined)" % (box[2], box[3]))]
    for name, r in floors:
        ps.append(panel(labels(gridify(r.image(), s), r, s), name, "%d x %d tiles" % (r.w, r.h)))
    body = row(ps)
    out = Image.new("RGB", (body.width, body.height + 52), (24,24,28)); d = ImageDraw.Draw(out)
    d.text((0, 0), title, font=F(20, True), fill=(255,214,90))
    import textwrap
    lines = []
    for para in purpose.split("\n"):
        cur = ""
        for w in para.split():
            if d.textlength(cur + " " + w, font=F(13)) > max(body.width, 620): lines.append(cur); cur = w
            else: cur = (cur + " " + w).strip()
        lines.append(cur)
    th = 18 * len(lines)
    out2 = Image.new("RGB", (max(body.width, 620), body.height + 34 + th), (24,24,28)); d2 = ImageDraw.Draw(out2)
    d2.text((0, 0), title, font=F(20, True), fill=(255,214,90))
    d2.multiline_text((0, 27), "\n".join(lines), font=F(13), fill=(220,220,230), spacing=5)
    out2.paste(body, (0, 34 + th)); return out2
