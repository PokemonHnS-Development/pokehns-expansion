@ Hoenn & Seek 2.2 (Pangea), lane A (hoenn-docs/lanes/2.2-lanes.md; status in 2.2-lane-a.md).
@ Lane A's 2.2 scenes, phone calls and texts go in this file (or a new
@ data/scripts/hoenn_*.inc of its own; a biome map's scripts stay in its own
@ data/maps/Pangea_<Name>_hoenn/scripts.inc). C code: src/hoenn_pangea_lane_a.c.

@ ---------------------------------------------------------------- event calls

@ The PokéGear event-call switch falls through 2.0's lanes, 2.1's lanes, then
@ 2.2's lane A and lane B. Add one case per call:
@ 	case HOENN_CALL_X, HoennSeek_EventScript_CallX
HoennSeek_EventScript_PhoneEvent22LaneA::
	goto HoennSeek_EventScript_PhoneEvent22LaneB @ lane B's 2.2 calls (hoenn_pangea_lane_b.inc)

@ ---------------------------------------------------------------- 2.2-07 streaming

@ Every pool slot of a streamed map runs this (src/hoenn_pangea_stream.c). Its
@ Pokémon calls out; 2.2-09 gives vignettes their lines.
HoennSeek_EventScript_PangeaSlot::
	goto HoennSeek_EventScript_TrainerFollower
