@ Hoenn & Seek 2.2 (Pangea), lane B (hoenn-docs/lanes/2.2-lanes.md; status in 2.2-lane-b.md).
@ Lane B's 2.2 scenes, phone calls and texts go in this file (or a new
@ data/scripts/hoenn_*.inc of its own; a biome map's scripts stay in its own
@ data/maps/Pangea_<Name>_hoenn/scripts.inc). C code: src/hoenn_pangea_lane_b.c.

@ ---------------------------------------------------------------- event calls

@ The last link of the event-call switch. Add one case per call:
@ 	case HOENN_CALL_X, HoennSeek_EventScript_CallX
HoennSeek_EventScript_PhoneEvent22LaneB::
	releaseall @ no call matched: the end of the chain
	end
