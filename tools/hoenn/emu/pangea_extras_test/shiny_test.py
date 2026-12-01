"""2.2-31 emulator test: each biome's shiny of the day.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/pangea_extras_test/shiny_test.py OUT_DIR [DAYS]

For the next DAYS days (default 24) it works out, as src/hoenn_pangea_stream.c
does, which biomes have a shiny and which member it is; for each of the first
few it moves the clock to that day (noon, or 22:00 for a night member), warps
next to the member's spot and checks that its slot's template and its live
object carry the shiny bit and that no other slot does, and that sprite tile
memory stays under 1,024. A screenshot of each goes to OUT_DIR.
"""
import os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = sys.argv[1]
DAYS = int(sys.argv[2]) if len(sys.argv) > 2 else 24
sys.argv = [sys.argv[0], OUT]
sys.path.insert(0, os.path.join(HERE, "..", "pangea_stream_test"))
import vignette_test as vt  # its Emu, map parsing and stand tile
import pt
e, ROOT, H = vt.e, vt.ROOT, vt.H
import gen_pangea_vignette_layout as lay
import json

M32 = 0xFFFFFFFF


def shiny_member(days, map_id, shinies):
    if not shinies:
        return None
    h = ((days * 2654435761) & M32) ^ ((map_id * 40503) & M32)
    h ^= h >> 15
    h = (h * 2246822519) & M32
    h ^= h >> 13
    if h % 8:
        return None
    return shinies[(h // 8) % len(shinies)]


def shinies_of(mapname):
    sym = mapname.replace("_hoenn", "")
    sect = H.split(f"sPangeaShinies_{sym}[]")[1].split("};")[0]
    return [int(x) for x in re.findall(r"\d+", sect)]


def check(state, nslots, label, want_member):
    sb1, _ = e.ptrs(state)
    objs, bm = e.s("gObjectEvents"), e.s("sSpriteTileAllocBitmap")
    cmds = [f"loadstate {state}", "wait 240", f"shot {OUT}/{label}.png"] + \
           [f"r32 {sb1 + vt.TMPL + 4 * k:x}" for k in range(nslots * 6)] + \
           [f"r32 {objs + 4 * k:x}" for k in range(16 * 9)] + [f"r32 {bm + 4 * k:x}" for k in range(32)]
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds) if ": " in l]
    tb = pt.Emu._bytes(vals[:nslots * 6])
    shiny_slots, local_of = [], {}
    for i in range(nslots):
        t = tb[i * 24:(i + 1) * 24]
        gfx = struct.unpack_from("<H", t, 1)[0]
        filler = struct.unpack_from("<H", t, 0x16)[0]
        if filler and gfx & 0x2000:
            shiny_slots.append(filler - 1)
        if filler:
            local_of[t[0]] = filler - 1
    ob = pt.Emu._bytes(vals[nslots * 6:nslots * 6 + 144])
    live = []
    for k in range(16):
        o = ob[k * 36:(k + 1) * 36]
        if o[0] & 1 and o[8] in local_of and struct.unpack_from("<H", o, 4)[0] & 0x2000:
            live.append(local_of[o[8]])
    tiles = sum(bin(v).count("1") for v in vals[-32:])
    return shiny_slots, live, tiles


def main():
    clock = e.start_clock("pt/base.ss", "sh_clk.ss")
    today = e.clock(clock)["days"]
    found = []
    for d in range(today, today + DAYS):
        for biome, mapname in lay.MAPS.items():
            G, N = pt.map_id("MAP_" + mapname.upper())
            sm = shiny_member(d, (G << 8) | N, shinies_of(mapname))
            if sm is not None:
                found.append((d, biome, mapname, sm))
    print(f"{len(found)} biome-days with a shiny in {DAYS} days x {len(lay.MAPS)} biomes (expected about {DAYS * len(lay.MAPS) / 8:.0f})")
    ok = True
    for d, biome, mapname, sm in found[:4]:
        G, N = pt.map_id("MAP_" + mapname.upper())
        members, vigs = vt.load(mapname)
        m = members[sm]
        hour = 22 if m["flag"] == "FLAG_NIGHT_POKEMON" else 12
        nslots = len(json.load(open(f"{ROOT}/data/maps/{mapname}/map.json"))["object_events"])
        s = e._shift_time(clock, "sh_d.ss", (d - today) * 86400)
        s = e.set_hour(s, "sh_h.ss", hour)
        at = vt.stand_tile(mapname, vigs[m["vig"]]["area"], members)
        s = e.go(s, G, N, at[0], at[1], "sh_go.ss")
        label = f"shiny_{biome.lower()}_{m['species'].lower()}"
        slots, live, tiles = check(s, nslots, label, sm)
        good = slots == [sm] and live == [sm] and tiles < 1024
        ok &= good
        print(f"day {d} {biome}: {m['species']} (member {sm}, {'night' if hour == 22 else 'day'}) at {at}:"
              f" shiny templates {slots}, shiny objects {live}, {tiles} tiles -> {'OK' if good else 'FAIL'}")
    print("ALL OK" if ok else "FAILURES")


main()
