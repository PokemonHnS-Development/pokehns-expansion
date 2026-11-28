# More PC boxes: 18–20? (exploration, Nov 28)

Bryan asked what it would take to raise the PC from 14 boxes to 18–20. Not built; this is the estimate. Section 13 of `2.1-plan.md` has the first look (16 boxes) and the save layout; this note adds the 18–20 question.

## The numbers

- **One box = 2,410 B** in the save and in EWRAM (30 × 80 B `struct BoxPokemon`, a 9-byte name, a wallpaper byte).
- 18 boxes need **43,381 B**, 20 boxes **48,201 B**. Today the PC has 9 sectors, **35,712 B**, and uses 34,144.
- **Free per save copy now: ~2,128 B**, in four pieces (SaveBlock2 76, SaveBlock1 112, PC 1,568, SaveBlock3 372). SaveBlock3 dropped from 676 to 372 free with 2.1-02 (2.1 flags, 192 B) and 2.1-04 (key pocket, 80 B + padding). The SaveBlock1/2 figures are the plan's measurement; 2.1 parts only added to SaveBlock3.
- The save chip is full size (128 KB): 14 sectors per copy, two copies, plus 4 single-copy sectors (Hall of Fame ×2, Trainer Hill, recorded battle). **Nothing can be added; room only comes from shrinking something.**
- **ROM is not the limit** (606 KB free; this is mostly code). **EWRAM is the second limit:** 95.18 % at the last measurement, ~12 KB free, and the whole PC lives in EWRAM, so every box also costs 2.4 KB of RAM.

## What each count takes

| Boxes | How | Size | Verdict |
|---|---|---|---|
| **16** | The plan's clean way: drop other players' record-mixed secret bases (19 × 160 B) and TV shows (20 × 36 B) and the fusion slots; SaveBlock1 fits in 3 sectors, the PC gets 10 (39,680 B). | **L** | Safe. ~1.1 KB spare in the PC block. |
| 17 | 16 plus SaveBlock3's spare and the Ranking Hall's mixed records. | L | Possible, but leaves no save room for 2.2's flags. Not worth one box. |
| **18** | 16's sector move **plus a packed box format**: boxed Pokémon stored in ~72 B instead of 80 by dropping what the save repeats or never uses (the per-mon checksum, 22 unused bits, Tera type, Dynamax/Gigantamax, Shadow, 7 ribbons nothing gives out). 540 × 72 + 181 = 39,061 B in 10 sectors. | **XL** (two parts) | Feasible, the real ceiling. |
| 20 | Needs ~65 B per Pokémon. The lossless cuts stop at ~72, so it takes a lossy trick (OT names in a shared table instead of 7 B per Pokémon) or putting boxes in the single-copy sectors (a power cut mid-save can lose them; Trainer Hill or recorded battles go). | XL+ | Not recommended. |

**Max box count: 18** without risking saves; 16 is the cheap safe step.

## Where the work is

- **Save layout** (`include/save.h`, `src/save.c`'s sector table): SaveBlock1 to 3 sectors, PC to 10, static asserts. Removing the mixed bases/TV changes record mixing (`src/record_mixing.c`, TV code), so their slots must be skipped there, not just deleted.
- **Old saves:** both options change SaveBlock1's and the PC's layout, so a new save version (9) needs a migration that reads a version-8 save's sectors and moves the data (there's no RAM for a second 35 KB copy, so it moves in place). Without it, current 2.0/2.1 saves won't load. This is most of the risk and most of the testing: both save copies, a cut mid-save, upgrade from versions 6–8.
- **Packed format (18 only):** the hard part. `GetBoxedMonPtr` hands out a pointer that 26 call sites in 13 files read and write through, and `src/pokemon_storage_system.c` indexes `boxes[][]` directly 29 times. With packing, every box access becomes copy-out / copy-back through a converter, so each of those sites changes. HnS-specific checks first: that Tera type, hyper training and language really are unused in Hoenn & Seek before their bits go.
- **PC screens:** `TOTAL_BOXES_COUNT` drives the box list, box-jump menu, names (`BOX15`…) and wallpapers, so they follow the constant. The box title scroll and jump menu need an emulator check at 16/18; the PokéNav/condition lists scale (heap, 4 B per slot).
- **Wallpapers (2.1-33, lane A, WIP branch `v2.1-33-wallpapers`):** no conflict in data: wallpaper IDs stay one byte per box, and new boxes just get a default. It edits `src/pokemon_storage_system.c` (wallpaper menu), so build the box change after 33 merges to avoid a merge fight.
- **Anamaria (2.1-32, merged):** her sorter already loops over `TOTAL_BOXES_COUNT` and allocates keys per slot (fine up to 18 in the heap). Two hard limits: `VAR_HOENN_ORGANIZER_NAMED` is a u16 bitmask (16 boxes max; 18 needs a second var) and her "boxes to leave alone" picker lists 0–13 in `data/scripts/hoenn_organizer.inc`. BY TYPE gets better: with 18 boxes each of the 18 types can have its own box.

## Other ways to 18 (Bryan's follow-up)

It's the **save chip** first and **EWRAM** second, not ROM: ROM can't be written while the game runs, so save data can't live there. 18 unpacked boxes need the PC in 11 of the 14 sectors, so SaveBlock1 + SaveBlock2 (19.6 KB used now) must fit in 3 (11.9 KB): about 7.7 KB has to go. EWRAM: 18 unpacked boxes cost +9.2 KB of the ~12 KB free; the packed format costs less RAM.

| Option | Frees | Cost | Risk |
|---|---|---|---|
| Drop all record-mixing data: other players' bases (3,040), TV (720), Ranking Hall records (`FREE_RECORD_MIXING_HALL_RECORDS`, 1,032), trainer name records (240) | ~5.0 KB | M | Link-cable mixing stops bringing anything in. |
| Turn on the remaining `include/config/save.h` frees: Union Room chat (212), link battle records (88), e-Reader Battle Tower (188), extra SaveBlock2 seen flags (108), Trainer Hill (28), Pokémon Jump (16) | ~0.6 KB | S each | Each one's feature has to be checked unused in HnS first. Mystery Gift, Mystery Event and the Enigma Berry are already freed. |
| Rebuild the 64 object templates from ROM on load and save only their moved coordinates | ~1.2 KB | M | Lane code rewrites templates in RAM (Lugia cameo, Ampharos, Silver's starter), and every one of those needs checking. |
| Move low-value data (contest winners 832, Dewford trends, Old Man, Lilycove Lady, Gabby & Ty…) to the recorded-battle sector, which is single copy | ~1.5 KB | M | Frontier battle recordings go; that data can be lost to a power cut mid-save. |
| Put 2–4 boxes in single-copy sectors (recorded battle, a smaller Hall of Fame) | 4–8 KB | M | **A power cut mid-save can wipe those boxes.** No. |
| LZ-compress the save | — | — | Size varies per save, so a full PC could stop fitting; Pokémon data is encrypted and barely compresses. No. |

**Without packing,** 18 takes the first four rows together (~8.3 KB, just over the 7.7 KB), all with a save migration: about **L+**, with no slack left in SaveBlock1/2 and EWRAM nearly full. **With packing** (the table above) it's XL but leaves room. Both drop record mixing.

**Old saves (Bryan, Nov 28): not needed.** No migration: the save version goes up and older saves are refused as a new layout. That takes the riskiest work out, so 16 is about **M+** and 18 with packing about **L** (one long part plus heavy PC testing).

**Cutting Gen 4+ species (Bryan's follow-up):** frees ~8.2 MB of ROM (plan section 1) but almost no save space or EWRAM. Each boxed Pokémon is a fixed 80 B whatever the species count. The species ID is 11 bits of that, and ~450 species would need 9, so a packed record saves 2 bits per Pokémon. The Pokédex flags are padded to a fixed 191 B each; dropping the padding would free ~0.3 KB. It doesn't change the box options above.

## Recommendation

Do **16 boxes** as one L part after 2.1-33 merges (480 slots: a living dex of 416 plus 64 spare). Only go to **18** if Bryan really wants it, as a second XL part (packed format) built on top of 16, since that one touches every piece of box code and every Pokémon in the PC. Skip 20. Either way, decide first whether current saves must keep loading: that's what the migration cost is for.
