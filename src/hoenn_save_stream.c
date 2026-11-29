// Hoenn & Seek 2.1-36d: 18 PC boxes in the same 128 KB save chip.
//
// The save slot is 14 sectors of SECTOR_DATA_SIZE (3,968) bytes. Emerald gives
// SaveBlock2 one sector, SaveBlock1 four and the PC nine, each block starting
// on a sector of its own. 18 boxes don't fit that way, so in Hoenn & Seek the
// slot is one stream of bytes, cut into sectors wherever they fall:
//
//   SaveBlock2 | SaveBlock1 | current box | box names | wallpapers | boxed Pokémon
//
// SaveBlock2 still opens sector 0 (GetSaveBlocksPointersBaseOffset reads the
// trainer ID from there), and SaveBlock1 is padded out to the end of sector
// SECTOR_ID_SAVEBLOCK1_END, so the PC starts on a sector of its own
// (SECTOR_ID_PKMN_STORAGE_START), as in Emerald. That matters for link saves
// (cable club, record mixing, the Battle Frontier): they write only the
// sectors of SaveBlocks 1 and 2, and with the PC on its own sectors they can't
// mix a newer piece of the PC into an older one. SaveBlock3's 116-byte slices
// are unchanged.
//
// Boxed Pokémon are packed: in the save each one takes HOENN_PACKED_BOXMON_SIZE
// (73) bytes instead of 80. RAM keeps the normal encrypted struct BoxPokemon,
// so nothing that reads or writes the boxes changes. Packing keeps every bit of
// the decrypted Pokémon except the ones listed in sKeepMask's comment (the
// checksum, which unpacking recomputes, unused bits, and data Hoenn & Seek can't
// give a Pokémon: Tera type, hyper training, Dynamax, Shadow, 3 ribbons nothing
// distributes). A Pokémon whose checksum doesn't match is saved as a bad egg,
// which is what the game would have turned it into the next time it read it.
//
// Saving packs the Pokémon each sector holds straight into the sector buffer,
// so the packed PC never exists in RAM as a whole (there's no room for it).
// Loading copies the packed bytes to the start of the boxes array, then unpacks
// from the last Pokémon to the first: Pokémon i is packed at 73·i and unpacked
// at 80·i, so unpacking it never overwrites a packed Pokémon not yet read.
//
// The fusion slots (gPokemonStoragePtr->fusions, DNA Splicers and the like)
// aren't saved: nothing in Hoenn & Seek gives a fusion item, and they'd cost
// 400 bytes. Loading clears them.

#include "global.h"
#include "save.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "hoenn_save_stream.h"

#if IS_HNS

#define PC_MON_COUNT (TOTAL_BOXES_COUNT * IN_BOX_COUNT)
#define PACKED_PC_MONS_SIZE (PC_MON_COUNT * HOENN_PACKED_BOXMON_SIZE)
#define SAVEBLOCKS_1_2_SIZE (sizeof(struct SaveBlock2) + sizeof(struct SaveBlock1))
#define PC_STREAM_START (SECTOR_ID_PKMN_STORAGE_START * SECTOR_DATA_SIZE)

enum
{
    SEG_SAVEBLOCK2,
    SEG_SAVEBLOCK1,
    SEG_PAD,            // zeros up to the end of sector SECTOR_ID_SAVEBLOCK1_END
    SEG_CURRENT_BOX,
    SEG_BOX_NAMES,
    SEG_BOX_WALLPAPERS,
    SEG_PC_MONS,
    SEG_COUNT
};

static const u16 sSegmentSizes[SEG_COUNT] =
{
    [SEG_SAVEBLOCK2]     = sizeof(struct SaveBlock2),
    [SEG_SAVEBLOCK1]     = sizeof(struct SaveBlock1),
    [SEG_PAD]            = PC_STREAM_START - SAVEBLOCKS_1_2_SIZE,
    [SEG_CURRENT_BOX]    = sizeof(((struct PokemonStorage *)0)->currentBox),
    [SEG_BOX_NAMES]      = sizeof(((struct PokemonStorage *)0)->boxNames),
    [SEG_BOX_WALLPAPERS] = sizeof(((struct PokemonStorage *)0)->boxWallpapers),
    [SEG_PC_MONS]        = PACKED_PC_MONS_SIZE,
};

#define STREAM_SIZE (PC_STREAM_START \
                   + sizeof(((struct PokemonStorage *)0)->currentBox)       \
                   + sizeof(((struct PokemonStorage *)0)->boxNames)         \
                   + sizeof(((struct PokemonStorage *)0)->boxWallpapers)    \
                   + PACKED_PC_MONS_SIZE)

// The whole stream fits in a save slot.
STATIC_ASSERT(STREAM_SIZE <= NUM_SECTORS_PER_SLOT * SECTOR_DATA_SIZE, HoennSaveStreamFreeSpace);
// SaveBlocks 1 and 2 fit in sectors 0 to SECTOR_ID_SAVEBLOCK1_END (link saves
// write those), and the PC starts on the next one.
STATIC_ASSERT(SAVEBLOCKS_1_2_SIZE <= (SECTOR_ID_SAVEBLOCK1_END + 1) * SECTOR_DATA_SIZE, HoennSaveBlock1EndSector);
STATIC_ASSERT(SECTOR_ID_PKMN_STORAGE_START == SECTOR_ID_SAVEBLOCK1_END + 1, HoennPcOwnSector);
// Packed Pokémon fit where the unpacked ones go (loading unpacks in place).
STATIC_ASSERT(HOENN_PACKED_BOXMON_SIZE <= sizeof(struct BoxPokemon), HoennPackedBoxMonSmaller);
STATIC_ASSERT(sizeof(struct BoxPokemon) == 80 && NUM_SUBSTRUCT_BYTES == 12, HoennBoxMonLayout);

// ---------------------------------------------------------------------------
// Packing one Pokémon

// Same table as src/pokemon.c's sSubstructOffsets: where substruct type t sits
// for personality % 24.
static const u8 sSubstructPos[4][24] =
{
    {0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3},
    {1, 1, 2, 3, 2, 3, 0, 0, 0, 0, 0, 0, 2, 3, 1, 1, 3, 2, 2, 3, 1, 1, 3, 2},
    {2, 3, 1, 1, 3, 2, 2, 3, 1, 1, 3, 2, 0, 0, 0, 0, 0, 0, 3, 2, 3, 2, 1, 1},
    {3, 2, 3, 2, 1, 1, 3, 2, 3, 2, 1, 1, 3, 2, 3, 2, 1, 1, 0, 0, 0, 0, 0, 0},
};

// The bits a packed Pokémon keeps, as a decrypted struct BoxPokemon with its
// substructs in type order (0, 1, 2, 3). Every field set here is kept whole.
// Left out (so 0 after a load):
//   header:     checksum (recomputed), blockBoxRS (Pokémon Box only), unused_13, unused_1E
//   substruct0: teraType (no Tera in Hoenn & Seek; 0 = the type CreateBoxMon
//               would have picked, read from the personality), unused_02/_04/_0A
//   substruct1: hyperTrained* (nothing hyper trains), unused_04/_06
//   substruct3: dynamaxLevel, gigantamaxFactor (no Dynamax), isShadow,
//               marine/land/sky ribbons (never distributed), unused_0B
// 581 of 640 bits (HoennPackedBoxMonBits; the harness test checks it).
static const struct BoxPokemon sKeepMask =
{
    .personality = 0xFFFFFFFF,
    .otId = 0xFFFFFFFF,
    .nickname = {[0 ... ARRAY_COUNT(((struct BoxPokemon *)0)->nickname) - 1] = 0xFF},
    .language = 0x7,
    .hiddenNatureModifier = 0x1F,
    .isBadEgg = 1,
    .hasSpecies = 1,
    .isEgg = 1,
    .daysSinceFormChange = 0x7,
    .otName = {[0 ... PLAYER_NAME_LENGTH - 1] = 0xFF},
    .markings = 0xF,
    .compressedStatus = 0xF,
    .hpLost = 0x3FFF,
    .shinyModifier = 1,
    .secure.substructs =
    {
        [0].type0 =
        {
            .species = 0x7FF,
            .heldItem = 0x3FF,
            .experience = 0x1FFFFF,
            .nickname11 = 0xFF,
            .ppBonuses = 0xFF,
            .friendship = 0xFF,
            .pokeball = 0x3F,
            .nickname12 = 0xFF,
        },
        [1].type1 =
        {
            .move1 = 0x7FF,
            .evolutionTracker1 = 0x1F,
            .move2 = 0x7FF,
            .evolutionTracker2 = 0x1F,
            .move3 = 0x7FF,
            .move4 = 0x7FF,
            .pp1 = 0x7F,
            .pp2 = 0x7F,
            .pp3 = 0x7F,
            .pp4 = 0x7F,
        },
        [2].type2 =
        {
            .hpEV = 0xFF, .attackEV = 0xFF, .defenseEV = 0xFF, .speedEV = 0xFF,
            .spAttackEV = 0xFF, .spDefenseEV = 0xFF,
            .cool = 0xFF, .beauty = 0xFF, .cute = 0xFF, .smart = 0xFF, .tough = 0xFF,
            .sheen = 0xFF,
        },
        [3].type3 =
        {
            .pokerus = 0xFF,
            .metLocation = 0xFF,
            .metLevel = 0x7F,
            .metGame = 0xF,
            .otGender = 1,
            .hpIV = 0x1F, .attackIV = 0x1F, .defenseIV = 0x1F, .speedIV = 0x1F,
            .spAttackIV = 0x1F, .spDefenseIV = 0x1F,
            .isEgg = 1,
            .coolRibbon = 0x7, .beautyRibbon = 0x7, .cuteRibbon = 0x7,
            .smartRibbon = 0x7, .toughRibbon = 0x7,
            .championRibbon = 1, .winningRibbon = 1, .victoryRibbon = 1,
            .artistRibbon = 1, .effortRibbon = 1,
            .countryRibbon = 1, .nationalRibbon = 1, .earthRibbon = 1, .worldRibbon = 1,
            .abilityNum = 0x3,
            .modernFatefulEncounter = 1,
        },
    },
};

#define MON_WORDS (sizeof(struct BoxPokemon) / 4)

static inline const u32 *KeepMaskWords(void)
{
    return (const u32 *)&sKeepMask;
}

// Copies boxMon, decrypted, with its substructs in type order.
static void DecryptToTypeOrder(const struct BoxPokemon *boxMon, struct BoxPokemon *flat)
{
    u32 i, key = boxMon->personality ^ boxMon->otId;
    u32 order = boxMon->personality % 24;
    struct BoxPokemon decrypted = *boxMon;

    for (i = 0; i < ARRAY_COUNT(decrypted.secure.raw); i++)
        decrypted.secure.raw[i] ^= key;

    *flat = decrypted;
    for (i = 0; i < 4; i++)
        flat->secure.substructs[i] = decrypted.secure.substructs[sSubstructPos[i][order]];
}

static u16 SecureChecksum(const u32 *raw)
{
    u32 i, checksum = 0;
    for (i = 0; i < ARRAY_COUNT(((struct BoxPokemon *)0)->secure.raw); i++)
        checksum += raw[i] + (raw[i] >> 16);
    return checksum;
}

// Writes the low n (1-32) bits of value at bit *pos of a zeroed buffer.
static void PutBits(u8 *buf, u32 *pos, u32 value, u32 n)
{
    while (n != 0)
    {
        u32 bit = *pos & 7;
        u32 take = min(8 - bit, n);
        buf[*pos >> 3] |= (value & ((1u << take) - 1)) << bit;
        value >>= take;
        *pos += take;
        n -= take;
    }
}

static u32 GetBits(const u8 *buf, u32 *pos, u32 n)
{
    u32 value = 0, done = 0;
    while (done < n)
    {
        u32 bit = *pos & 7;
        u32 take = min(8 - bit, n - done);
        value |= ((buf[*pos >> 3] >> bit) & ((1u << take) - 1)) << done;
        *pos += take;
        done += take;
    }
    return value;
}

// Calls back for every run of kept bits in mask word w: bit offset and length.
#define FOR_EACH_RUN(maskWord, start, len, body)                    \
    {                                                               \
        u32 _m = (maskWord);                                        \
        while (_m != 0)                                             \
        {                                                           \
            u32 start = __builtin_ctz(_m);                          \
            u32 len = (~(_m >> start) == 0) ? 32 - start            \
                                            : __builtin_ctz(~(_m >> start)); \
            body;                                                   \
            _m &= (len + start >= 32) ? 0 : ~0u << (start + len);   \
        }                                                           \
    }

u32 HoennPackedBoxMonBits(void)
{
    u32 w, bits = 0;
    for (w = 0; w < MON_WORDS; w++)
        bits += __builtin_popcount(KeepMaskWords()[w]);
    return bits;
}

void HoennPackBoxMon(const struct BoxPokemon *boxMon, u8 *dst)
{
    struct BoxPokemon flat;
    const u32 *src = (const u32 *)&flat;
    u32 w, pos = 0;

    DecryptToTypeOrder(boxMon, &flat);
    if (SecureChecksum(flat.secure.raw) != boxMon->checksum)
    {
        // What IsBadEgg (src/pokemon.c) does to it on the next read.
        flat.isBadEgg = TRUE;
        flat.isEgg = TRUE;
        flat.secure.substructs[SUBSTRUCT_TYPE_3].type3.isEgg = TRUE;
    }

    memset(dst, 0, HOENN_PACKED_BOXMON_SIZE);
    for (w = 0; w < MON_WORDS; w++)
    {
        u32 v = src[w];
        FOR_EACH_RUN(KeepMaskWords()[w], start, len,
            PutBits(dst, &pos, len == 32 ? v : (v >> start) & ((1u << len) - 1), len));
    }
}

void HoennUnpackBoxMon(const u8 *src, struct BoxPokemon *boxMon)
{
    struct BoxPokemon flat;
    u32 *words = (u32 *)&flat;
    u32 i, w, pos = 0, key, order;

    for (w = 0; w < MON_WORDS; w++)
    {
        u32 v = 0;
        FOR_EACH_RUN(KeepMaskWords()[w], start, len,
            v |= GetBits(src, &pos, len) << start);
        words[w] = v;
    }

    // Back to the stored order, checksummed and encrypted (as SetBoxMonData leaves it).
    memcpy(boxMon, &flat, offsetof(struct BoxPokemon, secure));
    order = flat.personality % 24;
    for (i = 0; i < 4; i++)
        boxMon->secure.substructs[sSubstructPos[i][order]] = flat.secure.substructs[i];
    boxMon->checksum = SecureChecksum(boxMon->secure.raw);
    key = boxMon->personality ^ boxMon->otId;
    for (i = 0; i < ARRAY_COUNT(boxMon->secure.raw); i++)
        boxMon->secure.raw[i] ^= key;
}

// ---------------------------------------------------------------------------
// The stream

static u8 *SegmentData(u32 segment)
{
    switch (segment)
    {
    case SEG_SAVEBLOCK2:     return (u8 *)gSaveBlock2Ptr;
    case SEG_SAVEBLOCK1:     return (u8 *)gSaveBlock1Ptr;
    case SEG_PAD:            return NULL;
    case SEG_CURRENT_BOX:    return &gPokemonStoragePtr->currentBox;
    case SEG_BOX_NAMES:      return (u8 *)gPokemonStoragePtr->boxNames;
    case SEG_BOX_WALLPAPERS: return gPokemonStoragePtr->boxWallpapers;
    default:                 return (u8 *)gPokemonStoragePtr->boxes;
    }
}

// Packs bytes [offset, offset + size) of the packed PC into dst.
static void PackPcMonBytes(u32 offset, u8 *dst, u32 size)
{
    const struct BoxPokemon *mons = &gPokemonStoragePtr->boxes[0][0];
    u8 packed[HOENN_PACKED_BOXMON_SIZE];
    u32 index = offset / HOENN_PACKED_BOXMON_SIZE;
    u32 inMon = offset % HOENN_PACKED_BOXMON_SIZE;

    while (size != 0)
    {
        u32 n = min(HOENN_PACKED_BOXMON_SIZE - inMon, size);
        HoennPackBoxMon(&mons[index], packed);
        memcpy(dst, &packed[inMon], n);
        dst += n;
        size -= n;
        inMon = 0;
        index++;
    }
}

// Moves the part of the stream in sector sectorId between buf and its blocks.
static void CopySector(u32 sectorId, u8 *buf, bool32 saving)
{
    u32 sectorStart = sectorId * SECTOR_DATA_SIZE;
    u32 sectorEnd = sectorStart + SECTOR_DATA_SIZE;
    u32 segment, segmentStart = 0;

    for (segment = 0; segment < SEG_COUNT; segment++)
    {
        u32 segmentEnd = segmentStart + sSegmentSizes[segment];
        u32 lo = max(sectorStart, segmentStart);
        u32 hi = min(sectorEnd, segmentEnd);

        if (lo < hi && segment != SEG_PAD) // the pad saves as zeros, loads as nothing
        {
            u8 *data = SegmentData(segment) + (lo - segmentStart);
            u8 *bytes = buf + (lo - sectorStart);
            if (!saving)
                memcpy(data, bytes, hi - lo); // packed Pokémon land at the start of boxes[]
            else if (segment == SEG_PC_MONS)
                PackPcMonBytes(lo - segmentStart, bytes, hi - lo);
            else
                memcpy(bytes, data, hi - lo);
        }
        segmentStart = segmentEnd;
    }
}

void HoennSaveStreamFillSector(u32 sectorId, u8 *dst)
{
    memset(dst, 0, SECTOR_DATA_SIZE);
    CopySector(sectorId, dst, TRUE);
}

void HoennSaveStreamLoadSector(u32 sectorId, const u8 *src)
{
    CopySector(sectorId, (u8 *)src, FALSE);
}

void HoennSaveStreamFinishLoad(void)
{
    struct BoxPokemon *mons = &gPokemonStoragePtr->boxes[0][0];
    const u8 *packed = (const u8 *)mons;
    u8 record[HOENN_PACKED_BOXMON_SIZE];
    s32 i;

    // Last to first: Pokémon i's packed bytes (73·i) are read before anything
    // is written over them, and writing it (80·i) leaves 0..i-1 alone.
    for (i = PC_MON_COUNT - 1; i >= 0; i--)
    {
        memcpy(record, &packed[i * HOENN_PACKED_BOXMON_SIZE], HOENN_PACKED_BOXMON_SIZE);
        HoennUnpackBoxMon(record, &mons[i]);
    }

    memset(gPokemonStoragePtr->fusions, 0, sizeof(gPokemonStoragePtr->fusions));
}

#endif // IS_HNS
