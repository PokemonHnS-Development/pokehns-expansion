// Hoenn & Seek 2.2 (Pangea): things both lanes use (2.2-01).
// Design: hoenn-docs/2.2-plan.md. IDs: constants/hoenn_events_2_2.h.
//
// - Map sections. Each biome has its own section (tools/hoenn/gen_hoenn_mapsecs.py,
//   from data/hoenn/pangea/biomes.json), kept after every Hoenn section, so a
//   biome's index is its section minus HOENN_PANGEA_MAPSEC_FIRST and
//   IsPangeaMapSec (include/hoenn.h) tells Pangea apart from Hoenn.
// - Visited flags. HoennPangeaOnMapLoad runs on every map load, before the
//   map's OnTransition script and before objects spawn (one hook line in each
//   of src/overworld.c's two map loaders, after the 2.1 weekend update). It sets
//   the current biome's FLAG_HOENN_PANGEA_VISITED_<BIOME>. THE HEART (2.2-23)
//   opens once the other eleven are set; the journal's PANGEA page (2.2-11)
//   reads the same flags.
// - 2.2-07's scene streaming starts from the same hook (and has one more line
//   of its own in overworld.c's OverworldBasic, for every frame).
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "constants/flags.h"

#if IS_HNS

STATIC_ASSERT(HOENN_PANGEA_MAPSEC_LAST - HOENN_PANGEA_MAPSEC_FIRST + 1 == HOENN_PANGEA_BIOME_COUNT, PangeaOneSectionPerBiome);

bool32 HoennInPangea(void)
{
    return IsPangeaMapSec(gMapHeader.regionMapSectionId);
}

void HoennPangeaOnMapLoad(void)
{
    HoennPangeaStreamOnMapLoad(); // 2.2-07 (src/hoenn_pangea_stream.c); not only in Pangea: its test map is a copy of Route 119
    HoennPangeaTimeOnMapLoad(); // 2.2-32 (src/hoenn_pangea_lane_b.c): CELEBI's day and night
    if (!HoennInPangea())
        return;
    FlagSet(FLAG_HOENN_PANGEA_VISITED_FIRST + gMapHeader.regionMapSectionId - HOENN_PANGEA_MAPSEC_FIRST);
}

u16 HoennPangeaVisitedCount(void)
{
    u32 i, count = 0;
    for (i = 0; i < HOENN_PANGEA_BIOME_COUNT; i++)
        if (FlagGet(FLAG_HOENN_PANGEA_VISITED_FIRST + i))
            count++;
    return count;
}

#endif // IS_HNS
