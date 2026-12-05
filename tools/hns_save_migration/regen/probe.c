#include "global.h"
#include "pokemon.h"
#include "save.h"
#include "pokemon_storage_system.h"
#define O(t,f) offsetof(struct t,f)
#define Z(t) sizeof(struct t)
const unsigned int probe[] = {
 Z(SaveBlock1), Z(SaveBlock2), Z(PokemonStorage), Z(Pokemon), Z(BoxPokemon),
 O(SaveBlock1,pos), O(SaveBlock1,location), O(SaveBlock1,lastHealLocation), O(SaveBlock1,playerPartyCount), O(SaveBlock1,playerParty),
 O(SaveBlock1,money), O(SaveBlock1,coins), O(SaveBlock1,registeredItem), O(SaveBlock1,pcItems),
 O(SaveBlock1,flags), O(SaveBlock1,vars), O(SaveBlock1,gameStats), O(SaveBlock1,daycare),
 O(SaveBlock2,pokedex), O(SaveBlock2,encryptionKey), O(SaveBlock2,localTimeOffset),
 NUM_FLAG_BYTES, VARS_COUNT, NUM_GAME_STATS, PC_ITEMS_COUNT, TOTAL_BOXES_COUNT, IN_BOX_COUNT, NUM_SPECIES, NUM_DEX_FLAG_BYTES,
};
