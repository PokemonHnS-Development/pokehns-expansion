#!/usr/bin/env python3
"""Give the hard fights smart EVs, natures and good held items.

Aidan (Nov 29, full playtest): every late-game boss should have good items
and smart EVs, not only Brendan & May. This tool rewrites the EV, nature and
held-item lines of the trainers listed in data/hoenn/trainer_builds.json, in
the .party files they live in (HnS's src/data/trainers_hns.party for Kanto,
Red and the Kanto Elite Four; data/hoenn/trainer_parties.party for Hoenn).

The scheme is "smart but partial" (382 of 510 EVs), so a player whose own
team has no EVs can still win at the level cap:

  attacker  252 in its attacking stat, 128 Speed if base Speed >= 70,
            otherwise 128 HP; Adamant / Modest (Hasty-style mixed sets: 128/128
            split, Naive)
  support   (two or fewer attacking moves) 252 HP, 128 in its better defence;
            Bold / Impish / Calm / Careful by that defence and its attacks

Items are picked per team, one of each (an item clause), from the moves and
base stats: setup sweepers get Life Orb / Lum Berry, walls Leftovers (Black
Sludge for Poison types), four-attack sets Choice Band/Specs, Assault Vest or
Expert Belt, frail fast Pokémon a Focus Sash, then Sitrus Berry and the type
booster of the first STAB move. A Pokémon whose original item is already a
good one (Leftovers, Life Orb, Light Ball, Eviolite...) keeps it.

A Pokémon that already had EVs before the first run keeps its whole build,
unless its trainer is listed in "rebuild" (Brendan & May's competitive sets).
"overrides" pins an item, EVs or nature for one Pokémon.

Idempotent: data/hoenn/trainer_builds_originals.json (generated, commit it)
keeps every touched Pokémon's original item, EVs and nature, so each run starts
from them. Delete it only on a clean tree.

Usage: tools/hoenn/gen_trainer_builds.py [--report FILE]
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CONFIG = os.path.join(ROOT, "data/hoenn/trainer_builds.json")
ORIGINALS = os.path.join(ROOT, "data/hoenn/trainer_builds_originals.json")

STATS = ["HP", "Atk", "Def", "SpA", "SpD", "Spe"]

SETUP = {"SWORDS_DANCE", "DRAGON_DANCE", "NASTY_PLOT", "CALM_MIND", "QUIVER_DANCE",
         "BULK_UP", "SHELL_SMASH", "AGILITY", "CURSE", "COIL", "SHIFT_GEAR",
         "ROCK_POLISH", "HONE_CLAWS", "WORK_UP", "GROWTH", "TAIL_GLOW", "VICTORY_DANCE",
         "AUTOTOMIZE", "BELLY_DRUM"}
PHYS_SETUP = {"SWORDS_DANCE", "DRAGON_DANCE", "BULK_UP", "CURSE", "HONE_CLAWS", "SHIFT_GEAR",
              "BELLY_DRUM", "COIL", "VICTORY_DANCE"}
SPEC_SETUP = {"NASTY_PLOT", "CALM_MIND", "QUIVER_DANCE", "TAIL_GLOW"}
MOVE_ALIASES = {"SMELLINGSALT": "SMELLING_SALTS", "SMELLING_SALT": "SMELLING_SALTS"}
RECOVERY = {"RECOVER", "ROOST", "SLACK_OFF", "SOFT_BOILED", "MILK_DRINK", "SYNTHESIS",
            "MOONLIGHT", "MORNING_SUN", "REST", "WISH", "SHORE_UP", "STRENGTH_SAP"}
# Status moves that make no sense under a Choice item or an Assault Vest.
GOOD_KEEP = {"Leftovers", "Life Orb", "Choice Band", "Choice Specs", "Choice Scarf",
             "Focus Sash", "Assault Vest", "Expert Belt", "Weakness Policy", "Eviolite",
             "Black Sludge", "Light Ball", "Thick Club", "Leek", "Stick", "Lum Berry",
             "Sitrus Berry", "Flame Orb", "Toxic Orb", "Light Clay", "Rocky Helmet",
             "Heavy-Duty Boots", "Deep Sea Tooth", "Deep Sea Scale", "Metal Powder",
             "Quick Powder", "Lucky Punch", "Soul Dew", "Griseous Orb", "Adamant Orb",
             "Lustrous Orb", "White Herb", "Power Herb", "Mental Herb", "Damp Rock", "Heat Rock",
             "Smooth Rock", "Icy Rock", "Air Balloon", "Booster Energy"}
TYPE_BOOST = {
    "NORMAL": "Silk Scarf", "FIRE": "Charcoal", "WATER": "Mystic Water", "GRASS": "Miracle Seed",
    "ELECTRIC": "Magnet", "ICE": "Never-Melt Ice", "FIGHTING": "Black Belt", "POISON": "Poison Barb",
    "GROUND": "Soft Sand", "FLYING": "Sharp Beak", "PSYCHIC": "Twisted Spoon", "BUG": "Silver Powder",
    "ROCK": "Hard Stone", "GHOST": "Spell Tag", "DRAGON": "Dragon Fang", "DARK": "Black Glasses",
    "STEEL": "Metal Coat", "FAIRY": "Pixie Plate",
}


def const_name(name):
    s = name.upper().replace("É", "E").replace("♀", "_F").replace("♂", "_M")
    s = s.replace("'", "").replace(".", "").replace(":", "")
    s = re.sub(r"[ \-]+", "_", s)
    return re.sub(r"_+", "_", s).strip("_")


def first_number(expr):
    """`P_UPDATED_STATS >= GEN_6 ? 120 : 110` -> 120 (the updated value)."""
    if "?" in expr:
        expr = expr.split("?", 1)[1].split(":", 1)[0]
    m = re.search(r"-?\d+", expr)
    return int(m.group(0)) if m else 0


def load_species():
    species = {}
    folder = os.path.join(ROOT, "src/data/pokemon/species_info")
    for fn in sorted(os.listdir(folder)):
        if not fn.endswith(".h"):
            continue
        cur = None
        for line in open(os.path.join(folder, fn), encoding="utf-8"):
            m = re.match(r"\s*\[SPECIES_(\w+)\]\s*=", line)
            if m:
                cur = {"types": []}
                species[m.group(1)] = cur
                continue
            if cur is None:
                continue
            m = re.match(r"\s*\.base(HP|Attack|Defense|Speed|SpAttack|SpDefense)\s*=\s*(.*),", line)
            if m and m.group(1) not in cur:
                cur[m.group(1)] = first_number(m.group(2))
            m = re.match(r"\s*\.types\s*=\s*MON_TYPES\((.*)\)", line)
            if m and not cur["types"]:
                types = re.findall(r"TYPE_(\w+)", m.group(1).split("?", 1)[-1].split(":", 1)[0]
                                   if "?" in m.group(1) else m.group(1))
                cur["types"] = types
    return species


def load_moves():
    moves = {}
    cur = None
    for line in open(os.path.join(ROOT, "src/data/moves_info.h"), encoding="utf-8"):
        m = re.match(r"\s*\[MOVE_(\w+)\]\s*=", line)
        if m:
            cur = {"power": 0, "category": "STATUS", "type": "NORMAL"}
            moves[m.group(1)] = cur
            continue
        if cur is None:
            continue
        m = re.match(r"\s*\.power\s*=\s*(.*),", line)
        if m:
            cur["power"] = first_number(m.group(1))
        m = re.match(r"\s*\.type\s*=\s*TYPE_(\w+)", line)
        if m:
            cur["type"] = m.group(1)
        m = re.search(r"\.category\s*=\s*DAMAGE_CATEGORY_(\w+)", line)
        if m:
            cur["category"] = m.group(1)
    return moves


def load_items():
    items = set()
    for line in open(os.path.join(ROOT, "include/constants/items.h"), encoding="utf-8"):
        m = re.match(r"\s*ITEM_(\w+)\s*=", line)
        if m:
            items.add(m.group(1))
    return items


# ---------------------------------------------------------------- party files

MON_KEYS = ("Level:", "IVs:", "EVs:", "Ability:", "Nature:", "Ball:", "Shiny:", "Happiness:",
            "Tera Type:", "Dynamax Level:", "Gigantamax:", "- ")


def parse_party(path):
    """Return (lines, trainers): trainers[name] = list of mon blocks, each a dict
    with the line index of its species line and of its EV/nature lines."""
    lines = open(path, encoding="utf-8").read().split("\n")
    trainers = {}
    cur = None
    i = 0
    while i < len(lines):
        line = lines[i]
        m = re.match(r"=== (\w+) ===", line)
        if m:
            cur = []
            trainers[m.group(1)] = cur
            i += 1
            # header until a blank line
            while i < len(lines) and lines[i].strip():
                i += 1
            continue
        if cur is not None and line.strip() and not line.startswith(MON_KEYS) and \
                (i == 0 or not lines[i - 1].strip()):
            mon = {"species_line": i, "end": i}
            j = i + 1
            while j < len(lines) and lines[j].strip():
                mon["end"] = j
                j += 1
            cur.append(mon)
            i = j
            continue
        i += 1
    return lines, trainers


def species_of(line):
    head = line.split("@")[0].strip()
    m = re.search(r"\(([^()]+)\)\s*(\([MF]\))?\s*$", head)
    if m and m.group(1) not in ("M", "F"):
        head = m.group(1)
    head = re.sub(r"\s*\([MF]\)\s*$", "", head)
    return head.strip()


def item_of(line):
    return line.split("@", 1)[1].strip() if "@" in line else None


def mon_lines(lines, mon):
    return lines[mon["species_line"]:mon["end"] + 1]


def mon_field(lines, mon, key):
    for l in mon_lines(lines, mon):
        if l.startswith(key):
            return l[len(key):].strip()
    return None


def mon_moves(lines, mon):
    return [l[2:].strip() for l in mon_lines(lines, mon) if l.startswith("- ")]


# ---------------------------------------------------------------- the scheme

def classify(spname, moves_list, species, movedata, warnings, where):
    sp = species.get(const_name(spname))
    if sp is None:
        warnings.append("%s: unknown species %r (stats assumed even)" % (where, spname))
        sp = {"HP": 80, "Attack": 80, "Defense": 80, "SpAttack": 80, "SpDefense": 80,
              "Speed": 80, "types": []}
    phys = spec = 0
    attacks = []
    status = set()
    for mv in moves_list:
        c = const_name(mv)
        c = MOVE_ALIASES.get(c, c)
        d = movedata.get(c)
        if d is None:
            warnings.append("%s: unknown move %r" % (where, mv))
            continue
        if d["category"] == "STATUS":
            status.add(c)
        else:
            attacks.append((c, d))
            if d["category"] == "PHYSICAL":
                phys += 1
            else:
                spec += 1
    if not moves_list:
        # level-up moves at the scaled level: go by the better attacking stat
        if sp["Attack"] >= sp["SpAttack"]:
            phys = 3
        else:
            spec = 3
        attacks = [("?", None)] * 3
    # Weigh each side by the stat behind it, and count a setup move for its side,
    # so Kabutops (Surf, Ancient Power, Night Slash, Swords Dance) is physical.
    pw = phys + len(status & PHYS_SETUP)
    sw = spec + len(status & SPEC_SETUP)
    ps, ss = pw * sp["Attack"], sw * sp["SpAttack"]
    if phys >= 2 and spec >= 2 and abs(sp["Attack"] - sp["SpAttack"]) <= 15:
        cat = "MIXED"
    elif ps > ss or (ps == ss and sp["Attack"] >= sp["SpAttack"]):
        cat = "PHYSICAL"
    else:
        cat = "SPECIAL"
    # HnS sets are often two attacks and two status moves; that is still an
    # attacker unless it sets up nothing and is built more to take hits.
    offence = max(sp["Attack"], sp["SpAttack"])
    defence = max(sp["Defense"], sp["SpDefense"])
    support = len(moves_list) >= 3 and (len(attacks) <= 1 or (
        len(attacks) == 2 and not (status & SETUP) and defence > offence))
    return {"sp": sp, "cat": cat, "support": support, "attacks": attacks, "status": status,
            "nattacks": len(attacks), "no_moves": not moves_list}


def evs_and_nature(c):
    sp = c["sp"]
    if c["support"]:
        better = "Def" if sp["Defense"] >= sp["SpDefense"] else "SpD"
        evs = {"HP": 252, better: 128}
        if c["cat"] == "SPECIAL":
            nature = "Bold" if better == "Def" else "Calm"
        else:
            nature = "Impish" if better == "Def" else "Careful"
        return evs, nature
    if c["no_moves"] and abs(sp["Attack"] - sp["SpAttack"]) <= 15:
        # Level-up moves at the scaled level could be either kind: split, neutral nature.
        evs = {"Atk": 128, "SpA": 128}
        evs["Spe" if sp["Speed"] >= 70 else "HP"] = 126
        return evs, "Hardy"
    if c["cat"] == "MIXED":
        evs = {"Atk": 128, "SpA": 128}
        evs["Spe" if sp["Speed"] >= 70 else "HP"] = 126
        return evs, "Naive" if sp["Speed"] >= 70 else "Quiet"
    stat = "Atk" if c["cat"] == "PHYSICAL" else "SpA"
    fast = sp["Speed"] >= 70
    evs = {stat: 252, ("Spe" if fast else "HP"): 128}
    if stat == "Atk":
        nature = "Adamant" if fast or sp["Speed"] >= 50 else "Brave"
    else:
        nature = "Modest" if fast or sp["Speed"] >= 50 else "Quiet"
    if "CURSE" in c["status"] or "TRICK_ROOM" in c["status"]:
        nature = "Brave" if stat == "Atk" else "Quiet"
        evs = {stat: 252, "HP": 128}
    return evs, nature


def item_wishes(c):
    sp = c["sp"]
    st = c["status"]
    bulk = sp["HP"] + sp["Defense"] + sp["SpDefense"]
    power = sp["Attack"] if c["cat"] == "PHYSICAL" else sp["SpAttack"]
    w = []
    poison = "POISON" in sp["types"]
    if c["support"] or (st & RECOVERY) or "TOXIC" in st or "LEECH_SEED" in st:
        w += ["Black Sludge"] if poison else []
        w += ["Leftovers", "Sitrus Berry", "Rocky Helmet"]
    if st & SETUP:
        w += ["Life Orb", "Lum Berry", "Weakness Policy", "Sitrus Berry"]
    if c["nattacks"] >= 4 and not c["no_moves"]:
        if power >= 110 and not st:
            w += ["Choice Specs" if c["cat"] == "SPECIAL" else "Choice Band"]
        if sp["Speed"] < 70 and bulk >= 230:
            w += ["Assault Vest"]
        w += ["Expert Belt", "Life Orb"]
    if sp["Speed"] >= 100 and bulk < 220:
        w += ["Focus Sash", "Life Orb"]
    if power >= 100:
        w += ["Life Orb"]
    w += ["Sitrus Berry"]
    # the type booster of its first STAB move, then of its first attack
    for code, d in c["attacks"]:
        if d and d["type"] in sp["types"] and d["type"] in TYPE_BOOST:
            w.append(TYPE_BOOST[d["type"]])
            break
    for t in sp["types"]:
        if t in TYPE_BOOST:
            w.append(TYPE_BOOST[t])
    w += ["Leftovers", "Expert Belt", "Shell Bell", "Lum Berry", "Quick Claw", "Scope Lens",
          "Kings Rock", "Wide Lens", "Bright Powder", "Mental Herb"]
    return w


def fmt_evs(evs):
    return "EVs: " + " / ".join("%d %s" % (evs[s], s) for s in STATS if evs.get(s))


def main():
    report_path = None
    if "--report" in sys.argv:
        report_path = sys.argv[sys.argv.index("--report") + 1]
    cfg = json.load(open(CONFIG, encoding="utf-8"))
    originals = json.load(open(ORIGINALS, encoding="utf-8")) if os.path.exists(ORIGINALS) else {}
    species = load_species()
    movedata = load_moves()
    items = load_items()
    rebuild = set(cfg.get("rebuild", []))
    overrides = cfg.get("overrides", {})
    warnings = []
    report = []

    for relpath, names in cfg["trainers"].items():
        path = os.path.join(ROOT, relpath)
        lines, trainers = parse_party(path)
        for tname in names:
            if tname not in trainers:
                sys.exit("%s: %s not found" % (relpath, tname))
            team = trainers[tname]
            used = set()
            orig_team = originals.setdefault(tname, {})
            plans = []
            for idx, mon in enumerate(team):
                key = str(idx)
                cur_item = item_of(lines[mon["species_line"]])
                if key not in orig_team:
                    orig_team[key] = {"item": cur_item,
                                      "evs": mon_field(lines, mon, "EVs:"),
                                      "nature": mon_field(lines, mon, "Nature:")}
                plans.append((idx, mon, orig_team[key]))
            # Keep-as-is Pokémon reserve their items first.
            for idx, mon, orig in plans:
                if orig["evs"] and tname not in rebuild and orig["item"]:
                    used.add(orig["item"])
            for idx, mon, orig in plans:
                spname = species_of(lines[mon["species_line"]])
                where = "%s #%d %s" % (tname, idx + 1, spname)
                ov = overrides.get(tname, {}).get(spname, {})
                if orig["evs"] and tname not in rebuild and not ov:
                    report.append((tname, spname, orig["item"], orig["evs"], orig["nature"], "kept"))
                    continue
                c = classify(spname, mon_moves(lines, mon), species, movedata, warnings, where)
                evs, nature = evs_and_nature(c)
                if "evs" in ov:
                    evs = dict((s, v) for s, v in ((p.split()[1], int(p.split()[0]))
                                                   for p in ov["evs"].split("/")))
                nature = ov.get("nature", nature)
                item = ov.get("item")
                if item is None and orig["item"] in GOOD_KEEP and orig["item"] not in used and \
                        tname not in rebuild:
                    item = orig["item"]
                if item is None:
                    for cand in item_wishes(c):
                        if cand in used:
                            continue
                        if const_name(cand) not in items:
                            warnings.append("%s: item %r not in items.h" % (where, cand))
                            continue
                        if cand.startswith("Choice") and c["status"]:
                            continue
                        if cand == "Assault Vest" and c["status"]:
                            continue
                        item = cand
                        break
                used.add(item)
                # rewrite the species line, then EVs and nature
                sl = lines[mon["species_line"]].split("@")[0].rstrip()
                lines[mon["species_line"]] = "%s @ %s" % (sl, item)
                block = mon_lines(lines, mon)
                new_block = [block[0]]
                for l in block[1:]:
                    if l.startswith("EVs:") or l.startswith("Nature:"):
                        continue
                    new_block.append(l)
                # after Level: (or the species line)
                at = 1
                for k, l in enumerate(new_block):
                    if l.startswith("Level:") or l.startswith("Ability:"):
                        at = k + 1
                new_block[at:at] = ["Nature: " + nature, fmt_evs(evs)]
                delta = len(new_block) - len(block)
                lines[mon["species_line"]:mon["end"] + 1] = new_block
                mon["end"] += delta
                # shift later blocks of every trainer in this file
                for t2 in trainers.values():
                    for m2 in t2:
                        if m2["species_line"] > mon["species_line"]:
                            m2["species_line"] += delta
                            m2["end"] += delta
                report.append((tname, spname, item, fmt_evs(evs)[5:], nature, "set"))
        open(path, "w", encoding="utf-8").write("\n".join(lines))

    json.dump(originals, open(ORIGINALS, "w", encoding="utf-8"), indent=1, sort_keys=True)
    for w in sorted(set(warnings)):
        print("warning:", w, file=sys.stderr)
    if report_path:
        with open(report_path, "w", encoding="utf-8") as f:
            f.write("# Trainer builds\n\nGenerated by `tools/hoenn/gen_trainer_builds.py` from "
                    "`data/hoenn/trainer_builds.json`. \"kept\" = the Pokémon already had EVs.\n\n")
            last = None
            for tname, spname, item, evs, nature, how in report:
                if tname != last:
                    f.write("\n## %s\n\n| Pokémon | Item | EVs | Nature | |\n|---|---|---|---|---|\n" % tname)
                    last = tname
                f.write("| %s | %s | %s | %s | %s |\n" % (spname, item or "", evs or "", nature or "", how))
    print("%d Pokémon in %d trainers" % (len(report), len(set(r[0] for r in report))))


if __name__ == "__main__":
    main()
