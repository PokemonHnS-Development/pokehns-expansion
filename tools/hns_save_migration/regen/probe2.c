#include "global.h"
#include "pokemon.h"
#include "save.h"
#include "pokemon_storage_system.h"
#define O(t,f) offsetof(struct t,f)
const unsigned int probe[] = {
#ifdef V2
 O(SaveBlock1,bag.items), O(SaveBlock1,bag.keyItems), O(SaveBlock1,bag.pokeBalls), O(SaveBlock1,bag.TMsHMs), O(SaveBlock1,bag.berries), O(SaveBlock1,bag.medicine),
#if I_COMBINE_BAG_POCKETS == FALSE
 O(SaveBlock1,bag.treasures), O(SaveBlock1,bag.battleItems),
#else
 0,0,
#endif
 I_COMBINE_BAG_POCKETS, BAG_ITEMS_COUNT, BAG_KEYITEMS_COUNT, BAG_POKEBALLS_COUNT, BAG_TMHM_COUNT, BAG_BERRIES_COUNT, BAG_MEDICINE_COUNT,
#if I_COMBINE_BAG_POCKETS == FALSE
 BAG_TREASURES_COUNT, BAG_BATTLE_ITEMS_COUNT,
#else
 0,0,
#endif
 O(SaveBlock1,dexSeen), O(SaveBlock1,dexCaught), O(SaveBlock1,saveVersionMagic), O(SaveBlock1,continueGameWarp), O(SaveBlock1,escapeWarp), O(SaveBlock1,dynamicWarp),
 O(SaveBlock2,rivalName), sizeof(struct SaveBlock3),
#else
 O(SaveBlock1,bagPocket_Items), O(SaveBlock1,bagPocket_KeyItems), O(SaveBlock1,bagPocket_PokeBalls), O(SaveBlock1,bagPocket_TMHM), O(SaveBlock1,bagPocket_Berries), 0,0,0,
 0, BAG_ITEMS_COUNT, BAG_KEYITEMS_COUNT, BAG_POKEBALLS_COUNT, BAG_TMHM_COUNT, BAG_BERRIES_COUNT, 0,0,0,
 O(SaveBlock1,seen1), O(SaveBlock1,seen2), O(SaveBlock1,versionIdMagic), O(SaveBlock1,continueGameWarp), O(SaveBlock1,escapeWarp), O(SaveBlock1,dynamicWarp),
 0,0,
#endif
 O(PokemonStorage,boxes), O(PokemonStorage,boxNames), O(PokemonStorage,boxWallpapers), BOX_NAME_LENGTH,
 O(Pokemon,status), O(Pokemon,level), O(Pokemon,hp), O(Pokemon,maxHP),
 O(SaveBlock2,pokedex), O(SaveBlock2,optionsButtonMode), O(SaveBlock2,playTimeHours),
 POKEMON_NAME_LENGTH, PLAYER_NAME_LENGTH,
};
