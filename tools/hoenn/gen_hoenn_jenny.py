#!/usr/bin/env python3
"""Hoenn & Seek 2.3 P11: OFFICER JENNY's city cases.

Reads data/hoenn/jenny_cases.json (its comment explains the format) and writes:
  - src/data/hoenn_jenny.h: the region and case tables src/hoenn_jenny.c reads;
  - data/scripts/hoenn_jenny_cases.inc: every text, and one script per case lead
    (a lost Pokémon to find, a suspect to beat, a culprit to catch), included from
    data/scripts/hoenn_jenny.inc;
  - her objects and the lead objects in each map.json. They're found by local ID
    (LOCALID_HOENN_JENNY_<KEY> for her, LOCALID_HOENN_JENNY_LEAD_<KEY>;
    local IDs are global names, so one per case): updated in place
    if there, appended if not, and removed from maps the data no longer names. So
    re-runs are idempotent and moving a case moves its objects.
Checks: every text a case can reach exists, no map holds two of one region's
JENNYs or leads (they share one hide flag per region).
P11b: a city may name an existing object ("local_id": only its script, flag and
graphics change) and a script of its own ("script"); a lead may have "appears"
conditions (out only while they hold).
Dec 6 (Brock): any text may be a list of variants, [{"if": [...], "text": ...}, ...,
{"text": fallback}] (the first that holds wins; the old wait-only form, now for every
text), so she can say the city she's off to was already cleared of TEAM ROCKET. Her
call from a city rings only near it: on the city or a map connected to it (from
map.json), or the maps in the case's "call_near" (a city indoors, like GOLDENROD's
UNDERGROUND entrance, has no connections of its own).
Deterministic; regen_all.sh runs it. Re-run after editing the JSON, then rebuild.
"""
import glob, json, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_hoenn_hints import wrap, conds_c  # same wrapping and conditions as the hint lines

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
KEY_RE = re.compile(r"^[A-Z0-9_]+$")
KINDS = {"talk": "JENNY_LEAD_TALK", "trainer": "JENNY_LEAD_TRAINER", "wild": "JENNY_LEAD_WILD", "event": "JENNY_LEAD_EVENT"}
# HOENN_JENNY_TEXT_* order (constants/hoenn_events_2_1.h); wait and done are kept elsewhere.
TEXT_SLOTS = ["wait", "brief", "remind", "report", "move", "done", "already", "call"]
FACING = {"down": "MOVEMENT_TYPE_FACE_DOWN", "up": "MOVEMENT_TYPE_FACE_UP",
          "left": "MOVEMENT_TYPE_FACE_LEFT", "right": "MOVEMENT_TYPE_FACE_RIGHT"}
LOCAL_PREFIX = "LOCALID_HOENN_JENNY"


def map_id(name):
    path = P("data/maps", name, "map.json")
    if not os.path.exists(path):
        sys.exit(f"jenny_cases.json: no map {name}")
    return json.load(open(path))["id"]


def label(key, slot):
    return "HoennSeek_Text_Jenny_%s_%s" % (key, "".join(w.capitalize() for w in slot.split("_")))


def text_block(lbl, text):
    return ["%s::" % lbl, '\t.string "%s$"' % wrap(text), ""]


def map_connections(name):
    """MAP_* of every map joined to `name` at its edges."""
    d = json.load(open(P("data/maps", name, "map.json")))
    return [c["map"] for c in (d.get("connections") or [])]


def call_maps(c):
    """Where her call from this case's city may ring (Brock, Dec 6: once you're near it)."""
    if "call_near" in c:
        return [map_id(m) for m in c["call_near"]]
    near = [map_id(c["city"]["map"])] + map_connections(c["city"]["map"])
    if len(near) == 1:
        sys.exit(f"{c['key']}: {c['city']['map']} has no connections; give the case a \"call_near\" list")
    return near


def variants(key, slot, value):
    """(fallback text, [(conditions, text)]) of one text: a string or list of strings, or
    [{"if": [...], "text": ...}, ..., {"text": fallback}]."""
    if not (isinstance(value, list) and value and isinstance(value[0], dict)):
        return value, []
    if "if" in value[-1]:
        sys.exit(f"{key}: the last {slot!r} variant is the fallback; give it no \"if\"")
    for v in value[:-1]:
        if not v.get("if"):
            sys.exit(f"{key}: every {slot!r} variant but the last needs an \"if\"")
    return value[-1]["text"], [(v["if"], v["text"]) for v in value[:-1]]


def map_elevation(name):
    """The elevation most of the map's objects use (HnS maps mostly 0, Emerald's 3)."""
    objs = json.load(open(P("data/maps", name, "map.json"))).get("object_events") or []
    elev = [o["elevation"] for o in objs if not str(o.get("local_id", "")).startswith(LOCAL_PREFIX)]
    return max(set(elev), key=elev.count) if elev else 3


def obj(local_id, gfx, x, y, facing, script, flag, elevation):
    return {"local_id": local_id, "graphics_id": gfx, "x": x, "y": y, "elevation": elevation,
            "movement_type": FACING[facing], "movement_range_x": 0, "movement_range_y": 0,
            "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
            "script": script, "flag": flag}


def lead_script(c, region, key):
    """The lead object's script: the scene, then HoennSeek_EventScript_JennyLeadDone."""
    lead, t = c["lead"], c["texts"]
    name = "HoennSeek_EventScript_JennyLead_%s" % key
    out = ["%s::" % name, "\tlock", "\tfaceplayer"]
    cry = lead.get("species")
    if lead["kind"] == "talk":
        if cry:
            out += ["\tplaymoncry SPECIES_%s, CRY_MODE_NORMAL" % cry]
        out += ["\tmsgbox %s, MSGBOX_DEFAULT" % label(key, "lead")]
        if cry:
            out += ["\twaitmoncry"]
    elif lead["kind"] == "trainer":
        out += ["\tmsgbox %s, MSGBOX_DEFAULT" % label(key, "lead"),
                "\ttrainerbattle_no_intro %s, %s" % (lead["trainer"], label(key, "lead_won")),
                "\tmsgbox %s, MSGBOX_DEFAULT" % label(key, "lead_after")]
    elif lead["kind"] == "wild":
        fled = name + "_Fled"
        out += ["\tplaymoncry SPECIES_%s, CRY_MODE_ENCOUNTER" % lead["species"],
                "\tmsgbox %s, MSGBOX_DEFAULT" % label(key, "lead"), "\twaitmoncry",
                "\tsetwildbattle SPECIES_%s, %d" % (lead["species"], lead["level"]),
                "\tdowildbattle",
                "\tspecialvar VAR_RESULT, GetBattleOutcome",
                "\tgoto_if_eq VAR_RESULT, B_OUTCOME_RAN, %s" % fled,
                "\tgoto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, %s" % fled,
                "\tgoto_if_eq VAR_RESULT, B_OUTCOME_MON_FLED, %s" % fled,
                "\tmsgbox %s, MSGBOX_DEFAULT" % label(key, "lead_after")]
    out += ["\tsetvar VAR_0x8004, HOENN_JENNY_%s" % region, "\tgoto HoennSeek_EventScript_JennyLeadDone", ""]
    if lead["kind"] == "wild":
        out += ["%s:" % fled, "\tmsgbox %s, MSGBOX_DEFAULT" % label(key, "lead_fled"), "\trelease", "\tend", ""]
    return name, out


def needed_texts(c, first):
    kind = c["lead"]["kind"]
    need = ["brief", "remind", "report", "move"]
    if c["gate"]:
        need.append("wait")
    if not first:
        need.append("call")
    if kind == "event":
        need.append("already")
    else:
        need.append("lead")
    if kind == "trainer":
        need += ["lead_won", "lead_after"]
    if kind == "wild":
        need += ["lead_after", "lead_fled"]
    return need


def main():
    spec = json.load(open(P("data/hoenn/jenny_cases.json")))
    regions = spec["regions"]
    rkeys = [r["key"] for r in regions]
    cases = spec["cases"]
    keys = set()
    for c in cases:
        if not KEY_RE.match(c["key"]) or c["key"] in keys:
            sys.exit(f"jenny_cases.json: case key {c['key']!r} is not a unique [A-Z0-9_] name")
        keys.add(c["key"])
        if c["region"] not in rkeys:
            sys.exit(f"{c['key']}: no region {c['region']}")
        if c["lead"]["kind"] not in KINDS:
            sys.exit(f"{c['key']}: lead kind is one of {list(KINDS)}")
    # A region's cases must be together, in order (the tracker counts them).
    order = sorted(range(len(cases)), key=lambda i: (rkeys.index(cases[i]["region"]), i))
    if order != list(range(len(cases))):
        sys.exit("jenny_cases.json: list each region's cases together, regions in order")

    head = ["// Generated by tools/hoenn/gen_hoenn_jenny.py from data/hoenn/jenny_cases.json. Do not edit.", ""]
    inc = ["@ Generated by tools/hoenn/gen_hoenn_jenny.py from data/hoenn/jenny_cases.json. Do not edit.",
           "@ OFFICER JENNY's case texts and lead scripts (src/hoenn_jenny.c, data/scripts/hoenn_jenny.inc).", ""]
    tables, rows, placements = [], [], {}  # placements: map -> [objects]
    texts_out = []

    def place(m, o):
        for other in placements.setdefault(m, []):
            if other["local_id"] == o["local_id"] or other["flag"] == o["flag"]:
                sys.exit(f"{m}: two objects with {o['local_id']} / {o['flag']} (one per region per map)")
        placements[m].append(o)

    region_rows = []
    for r in regions:
        rc = [c for c in cases if c["region"] == r["key"]]
        first = cases.index(rc[0]) if rc else 0
        done = "HoennSeek_Text_Jenny_%s_Done" % r["key"]
        head.append("extern const u8 %s[];" % done)
        texts_out += text_block(done, r["done"])
        region_rows.append("    [HOENN_JENNY_%s] = {%s, %s, %s, %d, %d, %s},"
                           % (r["key"], r["var"], r["hide"], r["lead_flag"], first, len(rc), done))
        for n, c in enumerate(rc):
            key, t, lead = c["key"], c["texts"], c["lead"]
            for need in needed_texts(c, n == 0):
                if need not in t:
                    sys.exit(f"{key}: needs a {need!r} text")
            # Each text, and its variants (Dec 6) in a table checked before it.
            vrows = []
            for slot, value in t.items():
                fallback, vs = variants(key, slot, value)
                lbl = label(key, slot)
                head.append("extern const u8 %s[];" % lbl)
                texts_out += text_block(lbl, fallback)
                if vs and slot not in TEXT_SLOTS:
                    sys.exit(f"{key}: only {TEXT_SLOTS} texts can have variants, not {slot!r}")
                for i, (conds, text) in enumerate(vs, 1):
                    vlbl = "%s%d" % (lbl, i)
                    head.append("extern const u8 %s[];" % vlbl)
                    texts_out += text_block(vlbl, text)
                    cond, count = conds_c(conds).rsplit(", ", 1)
                    vrows.append("    {HOENN_JENNY_TEXT_%s, %s, %s, %s}," % (slot.upper(), count, cond, vlbl))
            if vrows:
                tables += ["static const struct HoennJennyVariant sJennyVariants_%s[] = {" % key] + vrows + ["};", ""]
            # Her call from this city (every case but the region's first) rings near it.
            near = "NULL, 0"
            if n > 0:
                cm = call_maps(c)
                prev = map_id(rc[n - 1]["city"]["map"])
                if prev in cm:
                    sys.exit(f"{key}: the last city, {rc[n - 1]['city']['map']}, is near this one, so the call "
                             "would ring right after the report; give it a \"call_near\" without it")
                tables += ["static const u16 sJennyCallMaps_%s[] = {%s};" % (key, ", ".join(cm)), ""]
                near = "sJennyCallMaps_%s, %d" % (key, len(cm))
            slots = ", ".join("[HOENN_JENNY_TEXT_%s] = %s" % (s.upper(), label(key, s))
                              for s in TEXT_SLOTS if s in t and s != "done")
            city = c["city"]
            lead_map = map_id(lead["map"]) if lead["kind"] != "event" else "MAP_UNDEFINED"
            # A lead on her own map (P11b: PETREL behind the GAME CORNER) comes out after the
            # brief: HoennJennyBriefed re-runs HoennUpdateJenny, and the object spawns
            # once you move. Put it out of her sight so it doesn't pop in on screen.
            reward = c.get("reward") or ["ITEM_NONE", 0]
            rows.append("    {%s, %s, %s, %d, %s, %s, %s, %s, %s, %s, %d, %s, {%s}},  // %s %d: %s"
                        % (map_id(city["map"]), lead_map, KINDS[lead["kind"]], reward[1], reward[0],
                           conds_c(c.get("appears", [])), conds_c(c["gate"]), conds_c(lead.get("done", [])),
                           conds_c(lead.get("appears", [])),
                           "sJennyVariants_%s" % key if vrows else "NULL", len(vrows), near,
                           slots, r["key"], n + 1, key))
            script = city.get("script", "HoennSeek_EventScript_Jenny_%s" % r["key"])
            if "local_id" in city:
                # P11b: an object the map already has becomes her (VERMILION's officer):
                # only its script, flag and graphics change.
                place(city["map"], {"existing": city["local_id"], "local_id": city["local_id"],
                                    "graphics_id": r["gfx"], "script": script, "flag": r["hide"]})
            else:
                place(city["map"], obj("%s_%s" % (LOCAL_PREFIX, key), r["gfx"], city["x"], city["y"], city["facing"],
                                       script, r["hide"], map_elevation(city["map"])))
            # Story NPCs' one-time lines once this case is solved (tracker >= (n + 1) * 4).
            for i, m in enumerate(c.get("mentions", [])):
                lbl = "HoennSeek_Text_JennyMention_%s_%d" % (key, i)
                texts_out += text_block(lbl, m["text"])
                inc += ["@ %s" % m["by"],
                        "HoennSeek_EventScript_JennyMention_%s_%d::" % (key, i),
                        "\tgoto_if_set %s, HoennSeek_EventScript_JennyMentionReturn" % m["flag"],
                        "\tgoto_if_lt %s, %d, HoennSeek_EventScript_JennyMentionReturn" % (r["var"], (n + 1) * 4),
                        "\tlock", "\tfaceplayer",
                        "\tmsgbox %s, MSGBOX_DEFAULT" % lbl,
                        "\tsetflag %s" % m["flag"],
                        "\tclosemessage", "\treturn", ""]
            if lead["kind"] != "event":
                name, scr = lead_script(c, r["key"], key)
                inc += scr
                place(lead["map"], obj("%s_LEAD_%s" % (LOCAL_PREFIX, key), lead["gfx"], lead["x"], lead["y"],
                                       lead.get("facing", "down"), name, r["lead_flag"], map_elevation(lead["map"])))

    head += [""] + tables
    head += ["static const struct HoennJennyCase sJennyCases[] = {"] + rows + ["};", ""]
    head += ["static const struct HoennJennyRegion sJennyRegions[] = {"] + region_rows + ["};", ""]
    open(P("src/data/hoenn_jenny.h"), "w").write("\n".join(head))
    open(P("data/scripts/hoenn_jenny_cases.inc"), "w").write("\n".join(inc + ["@ ---------------- texts", ""] + texts_out))

    # Place the objects: update/append ours, drop ours from maps that no longer have them.
    changed = 0
    for path in sorted(glob.glob(P("data/maps/*/map.json"))):
        m = os.path.basename(os.path.dirname(path))
        d = json.load(open(path))
        objs = d.get("object_events") or []
        want = placements.get(m, [])
        kept = [o for o in objs if not str(o.get("local_id", "")).startswith(LOCAL_PREFIX)
                or any(w["local_id"] == o["local_id"] for w in want)]
        for w in want:
            for i, o in enumerate(kept):
                if o.get("local_id") == w["local_id"]:
                    if "existing" in w:
                        kept[i] = dict(o, **{k: v for k, v in w.items() if k != "existing"})
                    else:
                        kept[i] = w
                    break
            else:
                if "existing" in w:
                    sys.exit(f"{m}: no object {w['existing']} to make JENNY")
                kept.append(w)
        if kept != objs:
            d["object_events"] = kept
            with open(path, "w") as f:
                json.dump(d, f, indent=2)
                f.write("\n")
            changed += 1
    print("jenny: %d regions, %d cases, %d maps placed, %d map.json files changed"
          % (len(regions), len(cases), len(placements), changed))


if __name__ == "__main__":
    main()
