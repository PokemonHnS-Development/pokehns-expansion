// Hoenn & Seek 2.2 (Pangea), lane B (hoenn-docs/lanes/2.2-lanes.md; status in 2.2-lane-b.md).
//
// Each 2.2 lane keeps its C code in its own files (this one, or the system
// files the lane owns: lanes doc, rule 2) so the two lanes never edit the same
// lines. Scripts and texts: data/scripts/hoenn_pangea_lane_b.inc. Flags and
// vars: lane B's section of constants/hoenn_events_2_2.h.
//
// - Hoenn22LaneBDueCall(): lane B's PokéGear event calls. The chain is
//   GetDueEventCall (src/hoenn_phone.c) → ... → Hoenn21LaneBDueCall (2.1's
//   last) → Hoenn22LaneADueCall → Hoenn22LaneBDueCall. Add one `if` per call, in
//   the order they should ring; IDs come from lane B's 2.2 range in
//   constants/hoenn_phone.h. A call by Brendan or May checks FLAG_HOENN_BM_PHONE
//   itself (2.1-15's note).
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "constants/flags.h"
#include "constants/hoenn_phone.h"

#if IS_HNS

u16 Hoenn22LaneBDueCall(void)
{
    return HOENN_CALL_NONE; // the end of the chain
}

#endif // IS_HNS
