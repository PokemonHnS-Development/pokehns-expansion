#!/usr/bin/env bash
# Hoenn & Seek (lane setup, Nov 27): re-run every Hoenn generator, in the order
# their inputs and outputs need.
#
# Why: two builders now work in parallel (hoenn-docs/lanes/README.md). When a
# merge of `hoenn` into your branch conflicts in a generated file (a map.json's
# objects, hoenn_hints.inc, hoenn_flags.h, a composed layout, ...), don't
# resolve it by hand: take hoenn's side of the generated file, keep both sides
# of the hand-written inputs (the JSON files in data/hoenn/, the scripts), then
# run this script and rebuild. Every generator is deterministic and idempotent,
# so on a clean tree this script changes nothing (`--check` proves it).
#
# The order (each line's notes are in CLAUDE.md):
#   lists → mapsecs → wild tables (+ item upgrades) → weather cycles → weather
#   tables → strait → base entrances → base spots → Pangea mockups → composed maps → gym rugs → trainers →
#   IDs → gyms, new-game state → battle backgrounds and art → overworld
#   Pokémon → trainer followers → buildings → hints → light paths → Unown
#   tiles → radio segments, then the living dex check.
#
# Usage: tools/hoenn/regen_all.sh           run everything
#        tools/hoenn/regen_all.sh --check   run, then fail if the tree changed
#                                           (run it on a clean tree)
set -euo pipefail
cd "$(dirname "$0")/../.."

GENERATORS=(
    gen_hoenn_lists          # data/hoenn/{maps,layouts}.json from exclude.json
    gen_hoenn_mapsecs        # Hoenn map sections
    gen_hoenn_wild           # Hoenn wild tables, item-ball upgrades
    gen_hoenn_weather        # weather-cycle routes
    gen_hoenn_weather_wild   # special-weather wild tables (after wild + weather)
    gen_hoenn_strait         # Tidal Strait maps, Route 41 rocks
    gen_hoenn_base_entrances # Johto/Kanto base entrance metatiles (before spots)
    gen_hoenn_base_spots     # secret base spots, chamber-bases
    gen_pangea_metatiles     # 2.2 extra metatiles for Pangea maps (before the composed maps that draw them)
    gen_pangea_mockups       # 2.2 biome mockups (their .bin is the base of each Pangea map; before composed maps)
    gen_hoenn_interiors      # 2.3 P4 rooms from the P3 mockups (layouts + tileset metatiles; before buildings)
    gen_hoenn_composed_maps  # maps and patches painted from other layouts
    gen_pangea_joins         # edge triggers between Pangea maps (2.2-13; after the composed maps)
    gen_hoenn_gym_rugs       # leaders' rooms: side-by-side pairs on rugs (2.1-25; before followers)
    gen_hoenn_trainers       # trainer curation (before gen_hoenn_ids)
    gen_hoenn_ids            # Hoenn flag/var/trainer IDs
    gen_hoenn_gyms           # gym trainer table (after IDs)
    gen_hoenn_newgame        # new-game flags and overrides (after IDs)
    gen_hoenn_battle_bgs     # battle environments per map
    gen_hoenn_battle_art     # battle background art
    gen_hoenn_jenny          # OFFICER JENNY: case table, texts, her objects and the leads (2.3 P11; before ow mons)
    ow_sheets                # sprite sheet sizes per species (2.2-03; check_screens' tile budget)
    gen_hoenn_ow_mons        # overworld Pokémon (after map objects change)
    gen_hoenn_weekends       # leaders' weekend spots, gym/Dojo flags (2.1-18; before followers)
    gen_hoenn_chains         # fan-favorite chains: tables and pool texts (2.1-21; after weekends)
    gen_hoenn_followers      # trainer followers (after trainers + ow mons)
    gen_hoenn_buildings      # opened buildings (before hints)
    gen_hoenn_peoples_pokemon # people's Pokémon in towns and rooms (2.1-28; after objects move, before hints)
    gen_hoenn_hints          # hint NPC wrappers (after everything that moves objects)
    gen_hoenn_swarms         # daily swarm table (2.1-07)
    gen_hoenn_journal        # SEEKER'S JOURNAL table (2.1-05; after hints, reads their order)
    gen_hoenn_lights         # follow-the-lights paths (after layouts and objects)
    gen_hoenn_unown_tiles    # Ruins of Alph braille + glowing Unown blocks (2.0 part 27a)
    gen_hoenn_dan            # DAN's episodes: table and texts (2.1-31)
    gen_hoenn_wallpapers     # box wallpapers: pictures and tables (2.1-33)
    gen_hoenn_radio          # radio segments (2.1-02)
    gen_hoenn_pangea         # Pangea vignettes + streamed maps' pools (2.2-07; after ow_sheets)
    gen_hoenn_credits        # Hoenn & Seek's credits pages (2.2-30)
    gen_hoenn_mon_lines      # Pokémon voice lines (2.2-35; after everything that places Pokémon)
)

# What changed, by content: `git status` also lists the battle-art .pal files
# whenever they're rewritten (stored with LF, checked out as CRLF by
# .gitattributes), even when nothing in them changed, so ask `git diff`.
tree_changes() {
    { git diff --name-only 2>/dev/null; git diff --cached --name-only; git ls-files --others --exclude-standard; } | sort -u
}

check=0
[[ "${1:-}" == "--check" ]] && check=1
if (( check )) && [[ -n "$(tree_changes)" ]]; then
    echo "regen_all.sh --check needs a clean tree (commit or stash first)" >&2
    exit 1
fi

for g in "${GENERATORS[@]}"; do
    echo "== $g"
    python3 "tools/hoenn/$g.py"
done

# Not a generator of game data, a check (2.0 part 33): every species in scope
# still has a source and the one-of-a-kind ones only have their event. It
# rewrites hoenn-docs/living-dex.md and stops the run if the check fails.
echo "== living_dex"
python3 tools/hoenn/living_dex.py --report hoenn-docs/living-dex.md --scope-header src/data/hoenn_pangea_dex_scope.h

# 2.2-04: Pangea's species groups. Reads the in-scope list living_dex.py just
# wrote, so it runs after it; stops the run if a species is missing or doubled.
echo "== gen_hoenn_pangea_groups"
python3 tools/hoenn/gen_hoenn_pangea_groups.py

# 2.2-31 (sweep): every in-scope species is in some PANGEA vignette, in its
# group's biome, at its group's time, with a line, where you can walk up to it.
# Stops the run if not.
echo "== check_pangea_coverage"
python3 tools/hoenn/check_pangea_coverage.py

# Part 38: every Hoenn & Seek text fits the message box (216 px) and no box ends
# on a one-word line. Stops the run if anything is found.
echo "== text_audit"
python3 tools/hoenn/text_audit.py

# Also a check (2.1-03): no screen gets more objects or sprite palettes than
# the engine can load (the generators above run it too). Rewrites
# hoenn-docs/screens.md.
echo "== check_screens"
python3 tools/hoenn/check_screens.py --report hoenn-docs/screens.md

# 2.1.1: no Pokémon object we placed stands where you'd use a PC, shelf, TV,
# sign or person (Bryan found one in front of Violet's PC). Stops the run.
echo "== check_blockers"
python3 tools/hoenn/check_blockers.py

# And the key-item pocket (2.1-04): fails when the key items a player can hold
# come within 5 slots of the pocket's size. Rewrites hoenn-docs/key-items.md.
echo "== key_item_audit"
python3 tools/hoenn/key_item_audit.py --report hoenn-docs/key-items.md

# Two generators rewrite files that come out byte-different but identical in
# content: gen_hoenn_base_entrances.py and gen_hoenn_battle_art.py re-encode
# their PNGs (same pixels and palette, other zlib settings), and .pal files can
# differ only in line endings. Put those back so a re-run shows no noise.
python3 - <<'PY'
import io, os, subprocess
from PIL import Image
changed = subprocess.check_output(["git", "diff", "--name-only"], text=True, stderr=subprocess.DEVNULL).split()
for f in changed:
    if not os.path.isfile(f):  # deleted in the working tree: not ours to judge
        continue
    try:
        old = subprocess.check_output(["git", "show", "HEAD:" + f])
    except subprocess.CalledProcessError:
        continue
    new = open(f, "rb").read()
    same = False
    if f.endswith(".png"):
        a, b = Image.open(io.BytesIO(old)), Image.open(io.BytesIO(new))
        same = (a.mode, a.size, a.getpalette(), a.tobytes()) == (b.mode, b.size, b.getpalette(), b.tobytes())
    elif f.endswith(".pal"):
        same = old.replace(b"\r\n", b"\n") == new.replace(b"\r\n", b"\n")
    if same:
        subprocess.check_call(["git", "checkout", "-q", "--", f])
PY

if (( check )); then
    if [[ -n "$(tree_changes)" ]]; then
        echo "regen_all.sh --check: the generators changed these files:" >&2
        tree_changes >&2
        exit 1
    fi
    echo "regen_all.sh --check: no changes"
fi
