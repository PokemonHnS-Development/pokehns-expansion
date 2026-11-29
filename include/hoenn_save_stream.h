#ifndef GUARD_HOENN_SAVE_STREAM_H
#define GUARD_HOENN_SAVE_STREAM_H

// Hoenn & Seek 2.1-36d: 18 PC boxes. See src/hoenn_save_stream.c.

// A boxed Pokémon in the save (RAM keeps the normal 80-byte struct BoxPokemon).
#define HOENN_PACKED_BOXMON_SIZE 73

struct BoxPokemon;

// Save path: fills one sector's SECTOR_DATA_SIZE bytes from the stream.
void HoennSaveStreamFillSector(u32 sectorId, u8 *dst);
// Load path: copies one sector's bytes into the stream's destinations.
void HoennSaveStreamLoadSector(u32 sectorId, const u8 *src);
// Load path: after every sector of a slot, unpacks the PC in place.
void HoennSaveStreamFinishLoad(void);

// The packer, exposed for the harness test (tools/hoenn/emu/pc_boxes_test/).
void HoennPackBoxMon(const struct BoxPokemon *boxMon, u8 *dst);
void HoennUnpackBoxMon(const u8 *src, struct BoxPokemon *boxMon);
u32 HoennPackedBoxMonBits(void);

#endif // GUARD_HOENN_SAVE_STREAM_H
