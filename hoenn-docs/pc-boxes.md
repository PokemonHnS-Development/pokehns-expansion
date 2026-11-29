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

Measured with `sizeof` (arm-none-eabi-gcc, this tree, Nov 28): SaveBlock1 15,760, SaveBlock2 3,892, SaveBlock3 1,252, PC 34,144 B.

| Data | Bytes | What it is | Emulator (mGBA) |
|---|---|---|---|
| **Record mixing** | | | |
| Other players' secret bases (19 of 20) | 3,040 | Friends' bases appear in your world | Needs two linked copies of the game |
| Other players' Battle Tower trainers | 1,180 | Their tower teams show up in your tower | Same |
| Ranking Hall records | 1,032 | Their Frontier streaks next to yours | Same |
| Other players' TV shows (20 of 25) | 720 | Their shows air on your TV | Same |
| Trainer name records | 240 | Who you've mixed with | Same |
| Mixing gift | 16 | Leftover Mystery Gift mixing slot | Same |
| **Small switches** | | | |
| Union Room chat phrases | 210 | Wireless Union Room chat | Can't: mGBA has no wireless adapter |
| e-Reader Battle Tower trainer | 188 | A trainer scanned from an e-Reader card | Cards were Japan-only |
| Pokédex padding (2 × 55) | 110 | Unused room after the dex flags | Nothing visible |
| Extra SaveBlock2 seen flags | 108 | Unused copy of the dex flags | Nothing visible |
| Link battle records | 88 | Link win/loss table | Works over a link cable |
| Trainer Hill | 28 | The Hill's times and progress | Works solo, so keep it |
| Pokémon Jump, Dodrio Berry Picking, Berry Crush records | 16 each | Wireless minigame records | Can't: wireless only |
| **Other** | | | |
| Object templates (64 × 24) | 1,536 (~1,280 freed) | Where map objects stand; could be rebuilt from ROM, saving only moved coordinates | Not a feature. Lane code that moves templates needs checking |
| Contest winners | 416 | Contest hall winners, museum paintings | Works solo |
| Mauville Old Man, Lilycove Lady | 64 each | Their stories/quizzes/favors | Works solo |
| Dewford trend | 40 | The trendy phrase | Works solo |
| Gabby & Ty | 12 | Their TV interviews | Works solo |
| Frontier battle recording | its own sector | Rewatching a recorded battle | Works solo |

**Adding up for 18 without packing** (about 7,750 B must go): record mixing 6,228 + the small switches except Trainer Hill ~770 = ~7,000, still ~750 short. Rebuilding the object templates from ROM (~1,280) closes the gap with ~500 B spare. Or moving the solo-play items (contest winners … Gabby & Ty, ~600) into the recorded-battle sector (single copy, and recordings go) plus a little more. Putting boxes in single-copy sectors (a power cut mid-save can wipe them) and LZ-compressing the save (a full PC might not fit) are still not recommended.

**Without packing,** 18 takes record mixing, the small switches and the object-template rebuild together: about **L** (no migration, since old saves don't need to load), with ~0.5 KB of slack in SaveBlock1/2 and EWRAM nearly full (+9.2 KB of ~12 KB). **With packing** it's L too, leaves room in both, and only needs record mixing gone.

**Keeping 5 secret bases (Bryan's idea):** `SECRET_BASES_COUNT` 20 → 5 (yours + 4 mixed in) frees 2,400 B instead of 3,040. Fine with the packed format (it needs ~3.8 KB freed); without packing it leaves 18 ~140 B short unless the solo extras (~600 B) move to the recorded-battle sector.

**Bryan's cut list (Nov 28, 2:54 PM CT):** secret bases 20 → 5 (2,400), Battle Tower records 5 → 1 (944), Ranking Hall 3 → 1 per facility (688), trainer name records 20 → 5 (180), Union Room chat (210), Pokémon Jump (16), the solo extras removed (596): **5,034 B**, ~6,300 with the object-template rebuild. That's enough for **18 with the packed format** (needs ~3,800) with ~1.2 KB spare, but not for 18 unpacked or 20 packed (both ~7,750). Recommendation: packed 18, keeping the solo extras (contest winners feed the museum; Old Man and Lilycove Lady are whole features), and leaving the object templates alone. Removing the save's second copy is not an option (a cut mid-save could ruin the whole save).

**The recommended build, in numbers:** packed 18 (~72 B per boxed Pokémon) with Bryan's list minus the solo extras and without the object-template change: frees 4,438 B (needs ~3,780). 420 → 540 slots (+120). Spare per save copy afterwards: ~620 B PC + ~660 B SaveBlock1/2 + 372 B SaveBlock3 ≈ 1,650 B (2,128 today). EWRAM about +0.5 KB net (the PC grows 4.9 KB, SaveBlock1/2 shrink 4.4 KB). SaveBlock1 and 2 share 4 sectors as one chunked block.

**Keep more (Bryan, Nov 28, 4:51 PM CT: go ahead, remove less). Proposed:** also cut the unused data (dex padding 110, SaveBlock2 extra seen flags 108, e-Reader tower trainer 188, mixing gift 16 = 422 B), then keep secret bases 6 (+160 over 5), Battle Tower records 2 (+236), Ranking Hall 2 per facility (+344), trainer name records 10 (+120). Union Room chat and Pokémon Jump stay cut (wireless only). Leaves ~220 B slack in SaveBlock1/2, ~1.2 KB per save copy in all. Awaiting Bryan's OK.

**Old saves (Bryan, Nov 28): not needed.** No migration: the save version goes up and older saves are refused as a new layout. That takes the riskiest work out, so 16 is about **M+** and 18 with packing about **L** (one long part plus heavy PC testing).

**Cutting Gen 4+ species (Bryan's follow-up):** frees ~8.2 MB of ROM (plan section 1) but almost no save space or EWRAM. Each boxed Pokémon is a fixed 80 B whatever the species count. The species ID is 11 bits of that, and ~450 species would need 9, so a packed record saves 2 bits per Pokémon. The Pokédex flags are padded to a fixed 191 B each; dropping the padding would free ~0.3 KB. It doesn't change the box options above.

## Recommendation

Do **16 boxes** as one L part after 2.1-33 merges (480 slots: a living dex of 416 plus 64 spare). Only go to **18** if Bryan really wants it, as a second XL part (packed format) built on top of 16, since that one touches every piece of box code and every Pokémon in the PC. Skip 20. Either way, decide first whether current saves must keep loading: that's what the migration cost is for.

## Built in 2.1-36d (Bryan, Nov 28: 18 boxes, keep more)

Bryan chose 18 boxes (540 slots) and asked to cut less. What was built:

- **One save stream** (`src/hoenn_save_stream.c`): SaveBlock2, SaveBlock1, then the PC, cut into the slot's 14 sectors. No fixed sector per block any more; SaveBlock1 is padded to the end of sector 3 and the PC starts on sector 4, as in Emerald, so link and Frontier saves (sectors 0–3) never touch the PC.
- **Packed box record, 73 bytes** in flash only (581 of 640 bits). RAM is unchanged (80 bytes), so no box code changed. Dropped: checksum (recomputed), tera type, hyper training, dynamax/gigantamax, shadow, three Gen 3 ribbons nothing gives, unused bits.
- **Cuts:** Union Room chat, Pokémon Jump record, dex padding, SaveBlock2's extra seen flags, the e-Reader trainer, fusion storage (not saved; HnS has no fusion items).
- **Kept, smaller:** 6 secret bases (was 20), 2 Battle Tower records (5), 2 Ranking Hall records per facility (3), 10 trainer name records (20).
- **Kept as is:** TV shows, Trainer Hill, contest winners, the Old Man, Lilycove Lady, Dewford trend, Gabby & Ty, object templates.
- **Result:** the slot has 76 B spare (343 B before the PC got its own sector). EWRAM 97.34% (+5.6 KB for the 4 new boxes). ROM −1,456 B release.
- **Old saves don't load** (save version 9, new sector signature), as Bryan agreed.
- **Tested** on the harness: all 540 slots filled from four seeds (random-bit Pokémon, real ones, bad eggs, empty slots), saved, reloaded from flash and compared bit by bit (`tools/hoenn/emu/pc_boxes_test/`); the PC shows BOX18 and wraps. Also tested (Bryan's recheck): every save path (`pc_save_paths_test.py`: normal, trade, link/Frontier, record mixing, Hall of Fame), ANAMARIA's harness test on all 18 boxes (every sort, skips 3/13/15/17, packing, names reset, save + reload), and in the real ROM flow: 530 Pokémon, ANAMARIA BY TYPE leaving 15 boxes, a START-menu save, a new emulator run that CONTINUEs: every slot, name and wallpaper matched.
