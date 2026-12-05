# Regenerating `../data`

The migration script never hard-codes a guessed offset: everything comes from compiling the real
headers of both releases with devkitARM, using the game's own flags (`-mthumb -mabi=apcs-gnu
-march=armv4t -DPOKEMON_HNS`; `apcs-gnu` changes struct padding, so the flags matter).

```bash
git clone --branch Release-v1.2.1 https://github.com/PokemonHnS-Development/pokemonHnS v1
git clone --branch Release-v2.0.6 https://github.com/PokemonHnS-Development/pokehns-expansion v2
# v2 headers include two files that the build generates; stubs are enough for these probes:
printf '#ifndef GUARD_CONSTANTS_MAP_GROUPS_H\n#define GUARD_CONSTANTS_MAP_GROUPS_H\n#define MAP_GROUPS_COUNT 64\n#endif\n' > v2/include/constants/map_groups.h
printf '#ifndef GUARD_RMS\n#define GUARD_RMS\nenum { MAPSEC_NONE_=0, MAPSEC_COUNT=0xD5, MAPSEC_NONE=0xFF, METLOC_SPECIAL_EGG=0xFD, METLOC_IN_GAME_TRADE=0xFE, KANTO_MAPSEC_START=0x58, KANTO_MAPSEC_END=0xC4 };\n#endif\n' > v2/include/constants/region_map_sections.h

python3 consts.py v1 && python3 consts.py v2      # ../data/consts_v*.json
python3 bits.py v1 && python3 bits.py v2          # ../data/bits_v*.json
python3 pockets.py                                # ../data/pockets_v2.json
cp v1/data/maps/map_groups.json ../data/map_groups_v1.json
cp v2/data/maps/map_groups.json ../data/map_groups_v2.json

# struct offsets and sizes used for V1/V2 in migrate_1x_to_2x.py:
./cc.sh v1 probe.c;  EXTRA=-DV2 ./cc.sh v2 probe.c
./cc.sh v1 probe2.c; EXTRA=-DV2 ./cc.sh v2 probe2.c
```

`probe.c` prints, in order: sizeof SaveBlock1, SaveBlock2, PokemonStorage, Pokemon, BoxPokemon, then
offsets of pos, location, lastHealLocation, playerPartyCount, playerParty, money, coins, registeredItem,
pcItems, flags, vars, gameStats, daycare, SaveBlock2.pokedex, encryptionKey, localTimeOffset, then
NUM_FLAG_BYTES, VARS_COUNT, NUM_GAME_STATS, PC_ITEMS_COUNT, TOTAL_BOXES_COUNT, IN_BOX_COUNT, NUM_SPECIES,
NUM_DEX_FLAG_BYTES. `probe2.c` lists its fields in its source.

Worth knowing: in v1.2.1, `PokemonSubstruct3.otGender` spills into the next 16-bit unit, so every IV,
`isEgg`, `abilityNum` and ribbon sits one bit later than in vanilla pokeemerald. `bits_v1.json` has
the real positions.
