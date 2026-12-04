#!/usr/bin/env python3
"""Hoenn & Seek 2.2-35: Pokémon voice lines.

Reads data/hoenn/mon_voice_lines.txt (its header explains the format) and writes
src/data/hoenn_mon_lines.h, the table src/hoenn_specials.c's talk code reads.

Every Pokémon object in the overworld talks (2.1.1: "PIDGEY: Gey! Gey!", built from
its name). Species with written lines say those instead: five lines that take
turns, plus one line for each weather the species can be seen in, shown every other
talk while that weather is out.

What this does:
- Splits each line at " | " into its sound and its narration (2.2-40: two boxes, the
  sound labeled "NAME: " as HnS's Pokémon talk, the narration on its own as HGSS's
  follower lines).
- Wraps each part to the field message box (216 px of FONT_NORMAL, measured like
  text_audit.py), the sound with the species name in front ("PIDGEY: "), at most
  three rows each: the first break is \\n, later ones \\l (scroll). A last row of one
  word pulls a word down (CLAUDE.md: no one-word last lines).
- Packs a species' lines into one string, separated by EOS ('$' in charmap.txt), so
  each species costs one pointer: each line is two strings, its sound then its
  narration (empty for a sound-only line); the five lines first, then its weather
  lines in WEATHER_BITS order. The C side walks to the 2Nth string.
- Checks the lines against where each species is placed: it scans every map in the
  HnS build (game_version hns, or a kept Hoenn map) for Pokémon objects, and each
  map's weather (header, daily cycle in weather_cycles.json, weather zones, map
  scripts' setweather), plus PANGEA's streamed Pokémon from data/hoenn/pangea/vignettes
  with their map's weather (2.2-35b). It warns about placed species with no lines, weathers a
  species is seen in without a line, and weather lines for weathers it's never in.
  --strict turns those warnings into errors.

Usage: tools/hoenn/gen_hoenn_mon_lines.py [--strict] [--report FILE]
"""
import argparse, glob, json, os, re, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
P = lambda *a: os.path.join(ROOT, *a)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from text_audit import glyph_widths, charmap, line_px  # noqa: E402

SRC = P("data/hoenn/mon_voice_lines.txt")
OUT = P("src/data/hoenn_mon_lines.h")
LINES_PER_SPECIES = 5
# Bit order = the order weather lines are packed in. Keep in sync with
# HOENN_MON_WEATHER_* in src/hoenn_specials.c.
WEATHER_BITS = ["rain", "storm", "fog", "snow", "sand", "sun", "ash"]
BOX_PX = 216
MAX_ROWS = 3
MAX_BYTES = 150          # a sound after the name, or a narration; each buffer is 176 bytes
EMOJI = {"{NOTE}": "{EMOJI_NOTE}", "{HEART}": "{EMOJI_HEART}", "{MOON}": "{EMOJI_MOON}"}
EMOJI_PX = 10            # the emoji glyphs are about this wide

# Map weathers (header, cycle, zone, setweather) → the weather a line is for.
WEATHER_OF = {
    "RAIN": ["rain"], "DOWNPOUR": ["rain"], "RAIN_THUNDERSTORM": ["storm"],
    "ROUTE119_CYCLE": ["rain", "storm"], "ROUTE123_CYCLE": ["rain"],
    "SNOW": ["snow"], "FOG_HORIZONTAL": ["fog"], "FOG_DIAGONAL": ["fog"], "FOG": ["fog"],
    "SANDSTORM": ["sand"], "DROUGHT": ["sun"], "VOLCANIC_ASH": ["ash"],
}
# Heart & Soul / Emerald object graphics that show a Pokémon (ObjectSpecies in
# src/hoenn_specials.c, sEmeraldMonGfx).
EMERALD_MON_GFX = {
    "ZIGZAGOON_1": "ZIGZAGOON", "ZIGZAGOON_2": "ZIGZAGOON", "SKITTY": "SKITTY",
    "WINGULL": "WINGULL", "AZURILL": "AZURILL", "AZUMARILL": "AZUMARILL",
    "KECLEON": "KECLEON", "PIKACHU": "PIKACHU", "POOCHYENA": "POOCHYENA",
    "KIRLIA": "KIRLIA", "DUSCLOPS": "DUSCLOPS",
}


def die(msg):
    sys.exit("gen_hoenn_mon_lines: " + msg)


def parse():
    """{set name: {"lines": [...], "weather": {w: line}}}, [(pattern, set name)]."""
    sets, forms, cur, order = {}, [], None, []
    for n, raw in enumerate(open(SRC, encoding="utf-8"), 1):
        line = raw.rstrip("\n").strip()
        if not line or line.startswith("#"):
            if not line:
                cur = None
            continue
        if line.startswith("forms:"):
            m = re.match(r"forms:\s*(\w+\*?)\s*=\s*(\w+)$", line)
            if not m:
                die("line %d: bad forms line" % n)
            forms.append((m.group(1), m.group(2)))
            continue
        if cur is None:
            if not re.match(r"^[A-Z0-9_]+$", line):
                die("line %d: expected a species name, got %r" % (n, line))
            if line in sets:
                die("line %d: %s listed twice" % (n, line))
            cur = line
            sets[cur] = {"lines": [], "weather": {}, "at": n}
            order.append(cur)
            continue
        m = re.match(r"^([a-z]+):\s*(.+)$", line)
        if m and m.group(1) in WEATHER_BITS:
            if m.group(1) in sets[cur]["weather"]:
                die("line %d: %s has two %s lines" % (n, cur, m.group(1)))
            sets[cur]["weather"][m.group(1)] = m.group(2)
        elif m and re.match(r"^[a-z]+$", m.group(1)) and len(m.group(1)) < 8:
            die("line %d: unknown weather %r (use %s)" % (n, m.group(1), ", ".join(WEATHER_BITS)))
        else:
            sets[cur]["lines"].append(line)
    for name, s in sets.items():
        if len(s["lines"]) != LINES_PER_SPECIES:
            die("%s (line %d) has %d lines, not %d" % (name, s["at"], len(s["lines"]), LINES_PER_SPECIES))
    return sets, forms


def species_constants():
    """Every SPECIES_* constant name in include/constants/species.h."""
    txt = open(P("include/constants/species.h")).read()
    return set(re.findall(r"#define SPECIES_(\w+)\s", txt))


def species_names():
    """SPECIES_X → its in-game name, from the species_info tables."""
    names = {}
    for f in glob.glob(P("src/data/pokemon/species_info/*.h")):
        txt = open(f, encoding="utf-8").read()
        for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\{(.*?)\n    \},", txt, re.S):
            n = re.search(r'\.speciesName\s*=\s*_\("([^"]*)"\)', m.group(2))
            if n:
                names[m.group(1)] = n.group(1)
    return names


def placements():
    """{species: {"count": n, "weather": set()}} for every Pokémon object in the HnS build."""
    kept = set(json.load(open(P("data/hoenn/maps.json")))["items"])
    cycles = {}
    for g in json.load(open(P("data/hoenn/weather_cycles.json")))["groups"]:
        for m in g["maps"]:
            cycles[m] = g["weather"]
    found, weathers = {}, {}
    for f in sorted(glob.glob(P("data/maps/*/map.json"))):
        d = json.load(open(f))
        name = os.path.basename(os.path.dirname(f))
        if d.get("game_version") != "hns" and name not in kept:
            continue
        ws = set(WEATHER_OF.get(d.get("weather", "").replace("WEATHER_", ""), []))
        ws |= set(WEATHER_OF.get(cycles.get(name, ""), []))
        for c in d.get("coord_events") or []:
            if c.get("type") == "weather":
                ws |= set(WEATHER_OF.get(c.get("weather", "").replace("COORD_EVENT_WEATHER_", ""), []))
        sc = os.path.join(os.path.dirname(f), "scripts.inc")
        if os.path.exists(sc):
            for w in re.findall(r"^\s*setweather WEATHER_(\w+)", open(sc).read(), re.M):
                ws |= set(WEATHER_OF.get(w, []))
        for o in d.get("object_events") or []:
            g = o.get("graphics_id", "")
            m = re.match(r"OBJ_EVENT_GFX_MON_BASE\s*\+\s*SPECIES_(\w+?)(\s*\+.*)?$", g)
            sp = m.group(1) if m else EMERALD_MON_GFX.get(g.replace("OBJ_EVENT_GFX_", ""))
            if not sp or sp == "NONE":
                continue
            e = found.setdefault(sp, {"count": 0, "weather": set()})
            e["count"] += 1
            e["weather"] |= ws
        weathers[name] = ws
    # 2.2-35b: Pangea's streamed Pokémon aren't map.json objects (they fill pool slots
    # at run time), so they're read from the vignette files, with their map's weather.
    for f in sorted(glob.glob(P("data/hoenn/pangea/vignettes/*.json"))):
        d = json.load(open(f))
        if d["map"].startswith("Pangea_Test"):
            continue  # the streaming test maps, not reachable in a real game
        for v in d["vignettes"]:
            for mem in v["members"]:
                sp = mem["species"].replace("SPECIES_", "")
                e = found.setdefault(sp, {"count": 0, "weather": set()})
                e["count"] += 1
                e["weather"] |= weathers.get(d["map"], set())
    return found


def wrap(name, text, widths, codes):
    """Rows of `text` after "NAME: " (no prefix if name is None), each within BOX_PX;
    the first row includes the name."""
    prefix_px = line_px(name + ": ", widths, codes) if name is not None else 0
    words, rows, row = text.split(" "), [], []

    def px(ws, first):
        s = " ".join(ws)
        w = line_px(re.sub(r"\{EMOJI_\w+\}", "", s), widths, codes) + EMOJI_PX * len(re.findall(r"\{EMOJI_\w+\}", s))
        return w + (prefix_px if first else 0)

    for w in words:
        if row and px(row + [w], not rows) > BOX_PX:
            rows.append(row)
            row = []
        row.append(w)
    rows.append(row)
    # No one-word last row: pull a word down from the row above.
    if len(rows) > 1 and len(rows[-1]) == 1 and len(rows[-2]) > 2:
        rows[-1].insert(0, rows[-2].pop())
    return [" ".join(r) for r in rows]


def c_string(rows):
    s = rows[0]
    for i, r in enumerate(rows[1:]):
        s += ("\\n" if i == 0 else "\\l") + r
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--strict", action="store_true", help="placement warnings are errors")
    ap.add_argument("--report", help="also write a review list (every line as shown) to this file")
    args = ap.parse_args()

    sets, forms = parse()
    consts, names = species_constants(), species_names()
    widths, codes = glyph_widths(), charmap()

    # Which species constants use which set: the set's own name, plus form patterns.
    members = {}
    for s in sets:
        # A set named after no species constant only serves forms (TAUROS_PALDEA).
        members[s] = [s] if s in consts else []
    for pat, target in forms:
        if target not in sets:
            die("forms: %s has no lines" % target)
        rx = re.compile("^" + re.escape(pat).replace("\\*", ".*") + "$")
        for c in sorted(consts):
            if rx.match(c) and c not in sets and c not in members[target] and not c.endswith("_START") \
                    and not c.endswith("_END") and not c.endswith("_COUNT"):
                members[target].append(c)

    for s in sets:
        if not members[s]:
            die("%s is neither a species constant nor a forms: target" % s)
    out = ["// Generated by tools/hoenn/gen_hoenn_mon_lines.py from data/hoenn/mon_voice_lines.txt.",
           "// Do not edit by hand. Included by src/hoenn_specials.c (2.2-35).",
           "//",
           "// Each species' lines are one string: 5 lines, then one per weather bit set in",
           "// .weathers (HOENN_MON_WEATHER_* order), each line two strings (its sound, then its",
           "// narration, empty for a sound-only line), all separated by EOS. Sounds are",
           "// pre-wrapped for \"NAME: \" in front, narrations for a box of their own (2.2-40).",
           ""]
    report, warnings, total_rows = [], [], 0
    for s in sorted(sets):
        longest = max((names.get(m, s) for m in members[s]), key=lambda n: line_px(n, widths, codes))
        texts = list(sets[s]["lines"]) + [sets[s]["weather"][w] for w in WEATHER_BITS if w in sets[s]["weather"]]
        tags = ["%d" % (i + 1) for i in range(LINES_PER_SPECIES)] + [w for w in WEATHER_BITS if w in sets[s]["weather"]]
        packed = []
        report.append(s)
        for tag, t in zip(tags, texts):
            for k, v in EMOJI.items():
                t = t.replace(k, v)
            if "$" in t or '"' in t:
                die("%s: lines can't contain $ or \"" % s)
            sound, _, narration = (p.strip() for p in t.partition(" | "))
            if not sound:
                die("%s: line %s has no sound before \" | \"" % (s, tag))
            if " | " in narration:
                die("%s: line %s has two \" | \"" % (s, tag))
            for part, prefix in ((sound, longest), (narration, None)):
                if not part:
                    packed.append("")
                    continue
                rows = wrap(prefix, part, widths, codes)
                if len(rows) > MAX_ROWS:
                    die("%s: line %s is %d rows: %s" % (s, tag, len(rows), part))
                if len(part.encode("utf-8")) > MAX_BYTES:
                    die("%s: line %s is too long" % (s, tag))
                total_rows += len(rows)
                packed.append(c_string(rows))
            report.append("  %-5s %s: %s" % (tag, longest, " / ".join(wrap(longest, sound, widths, codes))))
            if narration:
                report.append("        %s" % " / ".join(wrap(None, narration, widths, codes)))
        out.append('static const u8 sHoennMonLines_%s[] = _("%s");' % (s, "$".join(packed)))
    out += ["", "static const struct HoennMonLines sHoennMonLines[] =", "{"]
    for s in sorted(sets):
        bits = " | ".join("HOENN_MON_WEATHER_%s" % w.upper() for w in WEATHER_BITS if w in sets[s]["weather"]) or "0"
        for m in members[s]:
            out.append("    { SPECIES_%-28s %-60s sHoennMonLines_%s }," % (m + ",", bits + ",", s))
    out += ["};", ""]
    open(OUT, "w").write("\n".join(out))

    # Placement checks.
    placed = placements()
    covered = {m: s for s in sets for m in members[s]}
    for sp in sorted(placed):
        if sp not in covered:
            warnings.append("%s (%d placed) has no lines: it keeps the built ones" % (sp, placed[sp]["count"]))
            continue
        have = set(sets[covered[sp]]["weather"])
        for w in sorted(placed[sp]["weather"] - have):
            warnings.append("%s is placed where it can %s but has no %s line" % (sp, w, w))
    for s in sorted(sets):
        seen = set()
        for m in members[s]:
            seen |= placed.get(m, {}).get("weather", set())
        if not any(m in placed for m in members[s]):
            warnings.append("%s has lines but isn't placed anywhere" % s)
        for w in sorted(set(sets[s]["weather"]) - seen):
            warnings.append("%s has a %s line but is never placed in %s" % (s, w, w))
    for w in warnings:
        print("warning: " + w)
    n_weather = sum(len(s["weather"]) for s in sets.values())
    print("%d species line sets (%d species constants), %d lines + %d weather lines, %d rows; %d warning(s)"
          % (len(sets), sum(len(v) for v in members.values()), len(sets) * LINES_PER_SPECIES, n_weather,
             total_rows, len(warnings)))
    if args.report:
        open(args.report, "w").write("\n".join(report) + "\n")
    if args.strict and warnings:
        sys.exit(1)


if __name__ == "__main__":
    main()
