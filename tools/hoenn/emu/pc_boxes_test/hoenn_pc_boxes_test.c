// TEST-ONLY (2.1-36d): never built into the game. Fills all 540 PC slots, the
// box names, wallpapers and current box from a seed, for pc_boxes_test.py.
#include "global.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "hoenn_save_stream.h"
#include "constants/species.h"
#include "constants/characters.h"
#include "save.h"

struct PcTest { u32 seed; u32 bits; u8 done; u8 pad[3]; u32 kinds[4]; };
EWRAM_DATA struct PcTest gHoennPcTest = {0};

static u32 sSeed;
static u32 Rnd(void) { sSeed = sSeed * 1103515245 + 12345; return (sSeed >> 8) ^ (sSeed << 20); }

// A Pokémon of random bits, checksum right (or off by one: a bad egg).
static void RawMon(struct BoxPokemon *m, bool32 bad)
{
    u32 i, key, sum = 0, *w = (u32 *)m;
    for (i = 0; i < sizeof(*m) / 4; i++)
        w[i] = Rnd();
    key = m->personality ^ m->otId;
    for (i = 0; i < ARRAY_COUNT(m->secure.raw); i++)
    {
        u32 d = m->secure.raw[i] ^ key;
        sum += d + (d >> 16);
    }
    m->checksum = (u16)sum + (bad ? 1 : 0);
}

// A real Pokémon, with fields set through the game's own accessors.
static void GameMon(struct BoxPokemon *m)
{
    u8 name[POKEMON_NAME_LENGTH + 1];
    u32 i, v;
    u16 sp;
    do { sp = 1 + Rnd() % (NUM_SPECIES - 1); } while (!IsSpeciesEnabled(sp));
    CreateBoxMon(m, sp, 1 + Rnd() % 100, Rnd(), OTID_STRUCT_PLAYER_ID);
    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        name[i] = CHAR_A + Rnd() % 26;
    name[Rnd() % (POKEMON_NAME_LENGTH + 1)] = EOS;
    name[POKEMON_NAME_LENGTH] = EOS;
    SetBoxMonData(m, MON_DATA_NICKNAME, name);
    v = Rnd() % 500; SetBoxMonData(m, MON_DATA_HELD_ITEM, &v);
    for (i = MON_DATA_HP_EV; i <= MON_DATA_SPDEF_EV; i++) { v = Rnd() & 0xFF; SetBoxMonData(m, i, &v); }
    v = Rnd() & 0xFF; SetBoxMonData(m, MON_DATA_FRIENDSHIP, &v);
    v = Rnd() & 0xFF; SetBoxMonData(m, MON_DATA_COOL, &v);
    v = Rnd() & 0xFF; SetBoxMonData(m, MON_DATA_SHEEN, &v);
    v = Rnd() & 0xFF; SetBoxMonData(m, MON_DATA_POKERUS, &v);
    v = Rnd() & 0xF; SetBoxMonData(m, MON_DATA_MARKINGS, &v);
    v = Rnd() & 7; SetBoxMonData(m, MON_DATA_TOUGH_RIBBON, &v);
    v = 1; SetBoxMonData(m, MON_DATA_WORLD_RIBBON, &v);
    v = Rnd() % 5; SetBoxMonData(m, MON_DATA_HP_LOST, &v);
    if (Rnd() % 10 == 0) { v = 1; SetBoxMonData(m, MON_DATA_IS_EGG, &v); }
}

void HoennPcBoxesTestRun(void)
{
    u32 i;
    sSeed = gHoennPcTest.seed;
    for (i = 0; i < 4; i++)
        gHoennPcTest.kinds[i] = 0;
    for (i = 0; i < TOTAL_BOXES_COUNT * IN_BOX_COUNT; i++)
    {
        struct BoxPokemon *m = &gPokemonStoragePtr->boxes[0][0] + i;
        u32 kind = Rnd() % 16;
        if (i == TOTAL_BOXES_COUNT * IN_BOX_COUNT - 1)
            kind = 0; // the very last slot: a full random one, so the stream's end is checked
        if (gHoennPcTest.pad[0]) // screenshots: real Pokémon only, some gaps
            kind = (kind < 11) ? 8 : 15;
        if (kind < 7)       { RawMon(m, FALSE); gHoennPcTest.kinds[0]++; }
        else if (kind < 13) { GameMon(m); gHoennPcTest.kinds[1]++; }
        else if (kind < 14) { RawMon(m, TRUE); gHoennPcTest.kinds[2]++; }
        else                { ZeroBoxMonData(m); gHoennPcTest.kinds[3]++; }
    }
    for (i = 0; i < TOTAL_BOXES_COUNT && !gHoennPcTest.pad[0]; i++)
    {
        u32 j;
        for (j = 0; j < BOX_NAME_LENGTH; j++)
            gPokemonStoragePtr->boxNames[i][j] = CHAR_A + Rnd() % 26;
        gPokemonStoragePtr->boxNames[i][BOX_NAME_LENGTH] = EOS;
        gPokemonStoragePtr->boxWallpapers[i] = Rnd() % 16;
    }
    gPokemonStoragePtr->currentBox = gHoennPcTest.pad[0] ? 0 : TOTAL_BOXES_COUNT - 1;
    gHoennPcTest.bits = HoennPackedBoxMonBits();
    gHoennPcTest.done = 1;
}

// Script 8 (2.1-36d review): saves the way pad[1] says, so every write path
// in src/save.c is tested against the stream.
//   0 SAVE_NORMAL (special SaveGame's path)
//   1 the incremental full save trades use (LinkFullSave_*)
//   2 SAVE_LINK (cable club, Battle Frontier, contests): SaveBlocks 1 and 2 only
//   3 WriteSaveBlock2 + WriteSaveBlock1Sector (record mixing, Berry Blender)
//   4 SAVE_HALL_OF_FAME
void HoennPcBoxesTestSave(void)
{
    switch (gHoennPcTest.pad[1])
    {
    default:
        TrySavingData(SAVE_NORMAL);
        break;
    case 1:
        LinkFullSave_Init();
        while (!LinkFullSave_WriteSector())
            ;
        LinkFullSave_ReplaceLastSector();
        LinkFullSave_SetLastSectorSignature();
        break;
    case 2:
        TrySavingData(SAVE_LINK);
        break;
    case 3:
        WriteSaveBlock2();
        while (!WriteSaveBlock1Sector())
            ;
        break;
    case 4:
        TrySavingData(SAVE_HALL_OF_FAME);
        break;
    }
    gHoennPcTest.done = 2;
}
