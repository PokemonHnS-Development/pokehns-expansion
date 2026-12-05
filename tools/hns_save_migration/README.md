# Heart & Soul 1.x → 2.0 save migration

2.0 moved to pokeemerald-expansion, so a v1.x save can't be loaded (the game reports it as corrupted).
This tool rebuilds a v2.0.6 save from a v1.2.1 save.

## Use

Needs Python 3, nothing else.

1. In 2.0.6, start a new game and save once (anywhere). The tool takes the 2.0-only data from it:
   SaveBlock3, options, challenge settings and save version.
2. Run:

   ```bash
   python3 migrate_1x_to_2x.py "old v1.2.1.sav" "new game v2.0.6.sav" "migrated.sav"
   python3 verify_2x_save.py "migrated.sav"     # optional: reads it back
   ```

3. Load `migrated.sav` in place of the new-game save. Keep your v1 save as a backup.

Both inputs are 128 KB flash saves (`.sav`). Each must pass its own version's sector checksums; the
tool refuses a save from the wrong version or with no valid slot.

## What carries over

- Player name, gender, trainer ID, play time, rival name, money, coins.
- Party and PC boxes: species, moves and PP, held items, EXP, IVs, EVs, contest stats, friendship,
  nature (mints too), ability slot, Poké Ball, OT, met data, ribbons, Pokérus, markings, nicknames.
  1.x has 15 boxes and 2.0 has 14; a Pokémon in box 15 moves to the first free slot.
- Bag (each item into its 2.0 pocket), PC items, registered item.
- Pokédex seen/caught. 1.x numbers its dex its own way; entries are matched by species name.
- Story flags, vars, defeated trainers and game stats, matched by constant name (trainers also
  as `TRAINER_X` → `TRAINER_X_HNS`). On a 16-badge save, 695 of 711 set flags matched; the rest were
  a few renamed item-ball flags and unused flags. Temp flags/vars are skipped.
- The roaming legendary (as a Johto roamer).
- Continue location (map group/number matched by map name), and the continue warp is used on load.

## What doesn't

- Content new in 2.0 starts in its new-game state (it simply becomes available).
- Hall of Fame records are cleared (2.0 stores them in a different format).
- Party battle stats are copied as they were in 1.x; depositing and withdrawing a Pokémon at the PC
  makes 2.0 recalculate them. Box Pokémon are recalculated when withdrawn anyway.
- Day Care Pokémon, mail, berry trees, secret bases, TV shows and record-mixing data are not copied.
- Only v1.2.1 → v2.0.6 has been tested. Older 1.x releases may differ in layout.

## How it works

Struct offsets, constants and bitfield positions were not guessed: they were produced by compiling
the headers of `Release-v1.2.1` (pokemonHnS) and `Release-v2.0.6` (this repo) with devkitARM using the
game's flags. See `regen/` to reproduce `data/`.
