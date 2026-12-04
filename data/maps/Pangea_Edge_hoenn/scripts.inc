@ Hoenn & Seek 2.2-12: THE EDGE, Pangea's meadow where CELEBI lands (2.2-11 brings you here).
@ Warp 0 at (45,66), below the end of the path, is only an arrival point.
@ Joins (data/hoenn/pangea/joins.json): north gap to OLD FOREST (2.2-13),
@ east gap to RIVERLANDS once it exists.
@ 2.2-11: CELEBI waits at (42,62), beside the path, to take you home
@ (HoennSeek_EventScript_PangeaEdgeCelebi, hoenn_pangea_lane_a.inc); since 2.2-40
@ only when your own CELEBI can't follow you (FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI). The shrine
@ lands you at (41,62) with FLAG_HOENN_PANGEA_ARRIVING set, and the frame
@ script plays the landing.
Pangea_Edge_hoenn_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Pangea_Edge_hoenn_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Pangea_Edge_hoenn_OnFrame
	.byte 0

Pangea_Edge_hoenn_OnTransition:
	call HoennSeek_EventScript_PangeaEdgeCelebiArm @ 2.2-40: only when your own CELEBI can't follow
	call_if_set FLAG_HOENN_PANGEA_ARRIVING, Pangea_Edge_hoenn_EventScript_ArmArrival
	end

Pangea_Edge_hoenn_EventScript_ArmArrival:
	setvar VAR_TEMP_1, 1
	return

Pangea_Edge_hoenn_OnFrame:
	map_script_2 VAR_TEMP_1, 1, HoennSeek_EventScript_PangeaArrive
	.2byte 0
