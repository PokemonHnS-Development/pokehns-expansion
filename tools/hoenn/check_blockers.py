#!/usr/bin/env python3
"""Hoenn & Seek 2.1.1: does any Pokémon object we placed block something you use?

Bryan found a pet in front of the Violet Pokémon Center's PC (Nov 29). The pet
generators checked people and signs (object and bg events) but not the furniture
you interact with through its metatile (PCs, region maps, TVs, bookshelves, trash
cans, shop shelves...: every behavior GetInteractedMetatileScript reacts to).

For every map with Pokémon objects this tool placed (people's pets, house pets,
trainer followers, Hoenn scenery Pokémon), it compares what the player can reach
and use with and without them: tiles reachable from the warps (and the edges
outdoors), and the targets you can face from a free reachable tile (or across a
counter). A target that is usable without our Pokémon and not with them is a
finding. Exit 1 on any finding.

INTERACT_MB is also what the pet and follower generators keep clear (they block
the tiles around these metatiles), so a re-run never puts one back.

  check_blockers.py            check every map
  check_blockers.py MAP...     only these map folders
"""
import json, os, sys, glob

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_hoenn_followers as F  # noqa: E402  (grid, behaviors)

ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))

# GetInteractedMetatileScript (src/field_control_avatar.c): every behavior it reacts to.
INTERACT_MB = {F.MB[n] for n in (
    "MB_ADVERTISING_POSTER", "MB_BATTLE_RECORDS", "MB_BLINKING_LIGHTS", "MB_BLUEPRINT", "MB_BLUEPRINTS",
    "MB_BOOKSHELF", "MB_BOOKSHELF_GREEN", "MB_BURGLARY", "MB_CABINET", "MB_CABLE_BOX_RESULTS_1",
    "MB_CABLE_BOX_RESULTS_2", "MB_CABLE_CLUB_WIRELESS_MONITOR", "MB_CLOSED_SOOTOPOLIS_DOOR", "MB_COMPUTER",
    "MB_CUP", "MB_DRESSER", "MB_FOOD", "MB_FOOD_SMELLS_TASTY", "MB_IMPRESSIVE_MACHINE",
    "MB_INDIGO_PLATEAU_SIGN_1", "MB_INDIGO_PLATEAU_SIGN_2", "MB_KITCHEN", "MB_NEATLY_LINED_UP_TOOLS",
    "MB_PAINTING", "MB_PC", "MB_PICTURE_BOOK_SHELF", "MB_POKEBLOCK_FEEDER", "MB_POKEMART_SIGN",
    "MB_POKEMON_CENTER_BOOKSHELF", "MB_POKEMON_CENTER_SIGN", "MB_POWER_PLANT_MACHINE", "MB_QUESTIONNAIRE",
    "MB_REGION_MAP", "MB_RUNNING_SHOES_INSTRUCTION", "MB_SECRET_BASE_PC", "MB_SECRET_BASE_REGISTER_PC",
    "MB_SHOP_SHELF", "MB_SHOP_SHELF_DEPARTMENT", "MB_SHOP_SHELF_DEPARTMENT_FORWARD",
    "MB_SKY_PILLAR_CLOSED_DOOR", "MB_SNACKS", "MB_TELEPHONE", "MB_TELEVISION", "MB_TRAINER_HILL_TIMER",
    "MB_TRAINER_TOWER_MONITOR", "MB_TRASH_CAN", "MB_TRICK_HOUSE_PUZZLE_DOOR", "MB_VASE", "MB_VIDEO_GAME",
    "MB_WIRELESS_BOX_RESULTS") if n in F.MB}

OURS = {"HoennSeek_EventScript_PeoplesPet", "HoennSeek_EventScript_HousePet",
        "HoennSeek_EventScript_TrainerFollower", "HoennSeek_EventScript_OWMon"}
DIRS = list(F.DIRS.values())


def interact_tiles(cells):
    """Metatiles you use by facing them."""
    return {xy for xy, c in cells.items() if c[2] in INTERACT_MB}


def keep_clear(cells):
    """Tiles a placed Pokémon must not stand on: the sides of interactive metatiles."""
    out = set()
    for x, y in interact_tiles(cells):
        for dx, dy in DIRS:
            out.add((x + dx, y + dy))
    return out


def reach(m, cells, objs, w, h):
    stops = {(int(o["x"]), int(o["y"])) for o in objs}
    seeds = [(e["x"], e["y"]) for e in m.get("warp_events", [])]
    if m.get("map_type") != "MAP_TYPE_INDOOR":
        seeds += [xy for xy in cells if (xy[0] in (0, w - 1) or xy[1] in (0, h - 1)) and not cells[xy][0]]
    seen, todo = set(), list(seeds)
    while todo:
        xy = todo.pop()
        if xy in seen or xy not in cells:
            continue
        seen.add(xy)
        if xy in stops:
            continue
        for dx, dy in DIRS:
            n = (xy[0] + dx, xy[1] + dy)
            if n in cells and not cells[n][0] and n not in seen:
                todo.append(n)
    return seen


def usable(m, cells, objs, all_objs, w, h):
    r = reach(m, cells, objs, w, h)
    free = r - {(int(o["x"]), int(o["y"])) for o in objs}
    targets = [("object %s (%d,%d)" % (o.get("local_id") or o["graphics_id"].split("_GFX_")[-1], int(o["x"]), int(o["y"])),
                int(o["x"]), int(o["y"])) for o in all_objs if o.get("script") not in OURS]
    targets += [("sign (%d,%d)" % (e["x"], e["y"]), e["x"], e["y"]) for e in m.get("bg_events", [])]
    inv = {v: k for k, v in F.MB.items()}
    targets += [("%s (%d,%d)" % (inv[cells[xy][2]][3:], xy[0], xy[1]), xy[0], xy[1]) for xy in interact_tiles(cells)]
    out = set()
    for key, x, y in targets:
        for dx, dy in DIRS:
            if (x + dx, y + dy) in free:
                out.add(key)
                break
            mid = cells.get((x + dx, y + dy))
            if mid and mid[2] == F.MB["MB_COUNTER"] and (x + 2 * dx, y + 2 * dy) in free:
                out.add(key)
                break
    return out


def check(folder):
    path = os.path.join(ROOT, "data/maps", folder, "map.json")
    m = json.load(open(path))
    objs = [o for o in m.get("object_events", []) if "graphics_id" in o and o.get("type") != "clone"]
    ours = [o for o in objs if o.get("script") in OURS]
    if not ours or m.get("layout") not in F.LAYOUTS:
        return []
    lay = F.LAYOUTS[m["layout"]]
    cells = F.grid(m["layout"])
    others = [o for o in objs if o.get("script") not in OURS]
    before = usable(m, cells, others, objs, lay["width"], lay["height"])
    after = usable(m, cells, objs, objs, lay["width"], lay["height"])
    return ["%s: %s can't be used any more" % (folder, t) for t in sorted(before - after)]


def main():
    folders = sys.argv[1:] or sorted(os.path.basename(os.path.dirname(p))
                                     for p in glob.glob(os.path.join(ROOT, "data/maps/*/map.json")))
    bad = []
    for f in folders:
        bad += check(f)
    for b in bad:
        print(b)
    print("check_blockers: %d finding(s)" % len(bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
