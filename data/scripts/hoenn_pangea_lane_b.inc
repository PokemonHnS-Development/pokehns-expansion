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

@ ---------------------------------------------------------------- 2.2-32 CELEBI's day and night

@ THE HEART's CELEBI (a streamed member, the vignette CELEBI in
@ data/hoenn/pangea/vignettes/heart.json; HoennSeek_EventScript_PangeaSlot
@ comes here when HoennSeek_PangeaTalk says it's this one). It offers to turn
@ PANGEA's day to night, or night to day; YES flips VAR_HOENN_PANGEA_TIME
@ (src/hoenn_pangea_lane_b.c) and reloads THE HEART behind a white fade, on
@ your own tile, so the tint and the day or night groups change at once.
HoennSeek_EventScript_PangeaTimeCelebi::
	special HoennOWMonCry
	waitmoncry
	specialvar VAR_RESULT, HoennPangeaIsNight
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_PangeaTimeCelebiNight
	msgbox HoennSeek_Text_PangeaTimeCelebiDay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PangeaTimeCelebiEnd
	goto HoennSeek_EventScript_PangeaTimeCelebiFlip

HoennSeek_EventScript_PangeaTimeCelebiNight:
	msgbox HoennSeek_Text_PangeaTimeCelebiNight, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PangeaTimeCelebiEnd
HoennSeek_EventScript_PangeaTimeCelebiFlip:
	closemessage
	applymovement VAR_LAST_TALKED, HoennSeek_Movement_PangeaTimeCelebiSpin
	waitmovement 0
	playse SE_M_TELEPORT
	msgbox HoennSeek_Text_PangeaTimeCelebiFlows, MSGBOX_DEFAULT
	closemessage
	special HoennPangeaFlipTime
	getplayerxy VAR_0x8004, VAR_0x8005
	fadescreen FADE_TO_WHITE
	warpsilent MAP_PANGEA_HEART_HOENN, VAR_0x8004, VAR_0x8005
	waitstate
HoennSeek_EventScript_PangeaTimeCelebiEnd:
	release
	end

HoennSeek_Movement_PangeaTimeCelebiSpin:
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	step_end

HoennSeek_Text_PangeaTimeCelebiDay:
	.string "CELEBI glances up at the sun, then\n"
	.string "back at you.\p"
	.string "Should CELEBI turn PANGEA's day\n"
	.string "into night?$"

HoennSeek_Text_PangeaTimeCelebiNight:
	.string "CELEBI's glow lights up the dark\n"
	.string "all around it.\p"
	.string "Should CELEBI bring the day back\n"
	.string "to PANGEA?$"

HoennSeek_Text_PangeaTimeCelebiFlows:
	.string "CELEBI spun in a circle, and time\n"
	.string "all around began to flow…$"
