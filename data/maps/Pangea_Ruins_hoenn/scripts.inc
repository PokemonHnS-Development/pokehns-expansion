@ Hoenn & Seek 2.2-22: SUNKEN RUINS, Pangea's flooded ruin basin east of CAVERNS, with the heart's gate.
@ Warp 0 at (32,52), on the sand by the south gap, is only an arrival point (a debug warp lands here).
@ Joins: west gap to CAVERNS, south gap to THE SHORE (data/hoenn/pangea/joins.json); east gap to THE HEART (2.2-23).
@ The heart's gate: two statues at (61,26-27) and (61,30-31) leave a doorway at (61,28-29), whose triggers turn
@ you back until the other eleven biomes are visited (plan 3.6; specialvar HoennPangeaHeartGate,
@ src/hoenn_pangea_lane_a.c) and switch off once it's open (VAR_TEMP_2, 2.2 fixes). The three chambers are sealed: their doors are solid, with a sign each.
Pangea_Ruins_hoenn_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Pangea_Ruins_hoenn_OnTransition
	.byte 0

@ 2.2 fixes (Dec 4): once the gate is open its doorway triggers switch off, so
@ passing through no longer runs a script (it was a short lock each time). They
@ use VAR_TEMP_2, not VAR_TEMP_0: every join trigger on this map needs VAR_TEMP_0 at 0.
Pangea_Ruins_hoenn_OnTransition:
	call_if_set FLAG_HOENN_PANGEA_GATE_OPENED, Pangea_Ruins_hoenn_EventScript_GateTriggersOff
	end

Pangea_Ruins_hoenn_EventScript_GateTriggersOff:
	setvar VAR_TEMP_2, 1
	return

Pangea_Ruins_hoenn_EventScript_HeartGate::
	lockall
	specialvar VAR_RESULT, HoennPangeaHeartGate
	goto_if_eq VAR_RESULT, TRUE, Pangea_Ruins_hoenn_EventScript_HeartGateOpen
	msgbox Pangea_Ruins_hoenn_Text_HeartGateShut, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Pangea_Ruins_hoenn_Movement_StepBack
	waitmovement 0
	releaseall
	end

Pangea_Ruins_hoenn_EventScript_HeartGateOpen::
	setvar VAR_TEMP_2, 1 @ the doorway's triggers are off from now on
	goto_if_set FLAG_HOENN_PANGEA_GATE_OPENED, Pangea_Ruins_hoenn_EventScript_HeartGateEnd
	setflag FLAG_HOENN_PANGEA_GATE_OPENED
	msgbox Pangea_Ruins_hoenn_Text_HeartGateOpens, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_WallpaperNews @ 2.2-37: the PANGEA box wallpaper
Pangea_Ruins_hoenn_EventScript_HeartGateEnd:
	releaseall
	end

Pangea_Ruins_hoenn_EventScript_SealedChamber::
	msgbox Pangea_Ruins_hoenn_Text_SealedChamber, MSGBOX_SIGN
	end

Pangea_Ruins_hoenn_Movement_StepBack:
	walk_left
	step_end

Pangea_Ruins_hoenn_Text_HeartGateShut:
	.string "Eleven marks are carved into the\n"
	.string "statues on either side of the way.\p"
	.string "A faint light has reached\n"
	.string "{STR_VAR_1} of them.\p"
	.string "A pressure pushes back from the\n"
	.string "east, as if the land beyond is\l"
	.string "waiting for you to see the rest.$"

Pangea_Ruins_hoenn_Text_HeartGateOpens:
	.string "All eleven marks on the statues\n"
	.string "are glowing.\p"
	.string "The pressure from the east is gone.\n"
	.string "The way to the heart is open.$"

Pangea_Ruins_hoenn_Text_SealedChamber:
	.string "The doorway is packed with sand\n"
	.string "and silt from the flood.\p"
	.string "Whatever was inside has been\n"
	.string "sealed away for a very long time.$"
