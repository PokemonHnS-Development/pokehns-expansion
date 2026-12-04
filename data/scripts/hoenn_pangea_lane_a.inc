@ Hoenn & Seek 2.2 (Pangea), lane A (hoenn-docs/lanes/2.2-lanes.md; status in 2.2-lane-a.md).
@ Lane A's 2.2 scenes, phone calls and texts go in this file (or a new
@ data/scripts/hoenn_*.inc of its own; a biome map's scripts stay in its own
@ data/maps/Pangea_<Name>_hoenn/scripts.inc). C code: src/hoenn_pangea_lane_a.c.

@ ---------------------------------------------------------------- event calls

@ The PokéGear event-call switch falls through 2.0's lanes, 2.1's lanes, then
@ 2.2's lane A and lane B. Add one case per call:
@ 	case HOENN_CALL_X, HoennSeek_EventScript_CallX
HoennSeek_EventScript_PhoneEvent22LaneA::
	switch VAR_0x8004
	case HOENN_CALL_PANGEA_ELM, HoennSeek_EventScript_CallPangeaElm @ 2.2-11
	goto HoennSeek_EventScript_PhoneEvent22LaneB @ lane B's 2.2 calls (hoenn_pangea_lane_b.inc)

@ ---------------------------------------------------------------- 2.2-07 streaming

@ Every pool slot of a streamed map runs this (src/hoenn_pangea_stream.c).
@ 2.2-09: the Pokémon turns to you (not a sleeper), calls out, and its
@ vignette's line follows if it has one (HoennSeek_PangeaTalk,
@ src/hoenn_pangea_behaviour_b.c).
HoennSeek_EventScript_PangeaSlot::
	lock
	callnative HoennSeek_PangeaTalk
	goto_if_eq VAR_0x8005, TRUE, HoennSeek_EventScript_PangeaTimeCelebi @ 2.2-38 (hoenn_pangea_lane_b.inc)
	goto_if_eq VAR_0x8004, FALSE, HoennSeek_EventScript_PangeaSlotLine
	special HoennOWMonCry
	waitmoncry
HoennSeek_EventScript_PangeaSlotLine:
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PangeaSlotEnd
	callstd MSGBOX_DEFAULT
	call HoennSeek_EventScript_MonTalkNarration @ 2.2-40: what it's doing, in its own box
	closemessage
HoennSeek_EventScript_PangeaSlotEnd:
	release
	end

@ ---------------------------------------------------------------- 2.2-11 the way in and out

@ The ILEX shrine (HoennSeek_EventScript_IlexShrine, hoenn_johto_legends.inc,
@ calls this first): with all five unlock conditions met and a CELEBI in the
@ party (2.2-40: you caught the one CELEBI of your time, so it's yours that
@ takes you), your CELEBI comes out, circles you and takes you to THE EDGE
@ (2.2-06's storyboard). With the five met but no CELEBI with you, the shrine
@ says it's waiting for one. Otherwise it returns and the shrine's own script runs.
HoennSeek_EventScript_PangeaShrineCheck::
	specialvar VAR_RESULT, HoennPangeaUnlockState
	goto_if_ne VAR_RESULT, HOENN_PANGEA_COND_COUNT, HoennSeek_EventScript_PangeaShrineReturn
	checkspecies SPECIES_CELEBI
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_PangeaShrine
	lockall
	msgbox HoennSeek_Text_PangeaShrineNoCelebi, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PangeaShrineReturn:
	return

HoennSeek_EventScript_PangeaShrine:
	lockall
	goto_if_set FLAG_HOENN_PANGEA_ENTERED, HoennSeek_EventScript_PangeaShrineAgain
	msgbox HoennSeek_Text_PangeaShrineGlows, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_PangeaCelebiOut
	msgbox HoennSeek_Text_PangeaCelebiLooks, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PangeaGo

HoennSeek_EventScript_PangeaShrineAgain:
	call HoennSeek_EventScript_PangeaCelebiOut
	msgbox HoennSeek_Text_PangeaGoAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, HoennSeek_EventScript_PangeaGo
	closemessage
	playse SE_M_PETAL_DANCE
	call HoennSeek_EventScript_PangeaCelebiAway
	releaseall
	end

HoennSeek_EventScript_PangeaCelebiAway:
	removeobject LOCALID_ILEX_FOREST_CELEBI
	call_if_eq VAR_0x8008, 0, HoennSeek_EventScript_PangeaCelebiFlagBack
	return

HoennSeek_EventScript_PangeaCelebiFlagBack:
	clearflag FLAG_HIDE_CELEBI
	return

@ You step back from the shrine (facing it) and your CELEBI comes out of its
@ ball where you stood (2.2-40; a follower is put away first, so a CELEBI that
@ leads the party isn't shown twice). The scene borrows HnS's own CELEBI object (hidden by FLAG_HIDE_CELEBI once
@ HnS's GS BALL scene is over); its template's spot comes back from the map
@ header on the next load. KURT shares that flag, but nothing makes the camera
@ move while it's clear, so he never spawns. VAR_0x8008 remembers whether the
@ flag was set, so HoennSeek_EventScript_PangeaCelebiAway puts it back as it was
@ (debug saves have it clear), and setobjectxy moves the object if it was out.
HoennSeek_EventScript_PangeaCelebiOut:
	hidefollower
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_PangeaStepBack
	waitmovement 0
	setvar VAR_0x8008, 0
	goto_if_unset FLAG_HIDE_CELEBI, HoennSeek_EventScript_PangeaCelebiPlace
	setvar VAR_0x8008, 1
HoennSeek_EventScript_PangeaCelebiPlace:
	setobjectxyperm LOCALID_ILEX_FOREST_CELEBI, 32, 37
	setobjectmovementtype LOCALID_ILEX_FOREST_CELEBI, MOVEMENT_TYPE_FACE_DOWN
	clearflag FLAG_HIDE_CELEBI
	playse SE_BALL_OPEN
	addobject LOCALID_ILEX_FOREST_CELEBI
	setobjectxy LOCALID_ILEX_FOREST_CELEBI, 32, 37
	applymovement LOCALID_ILEX_FOREST_CELEBI, HoennSeek_Movement_PangeaCelebiHop
	waitmovement 0
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PangeaCelebiComesOut, MSGBOX_DEFAULT
	waitmoncry
	return

HoennSeek_EventScript_PangeaGo:
	closemessage
	playse SE_M_PETAL_DANCE
	applymovement LOCALID_ILEX_FOREST_CELEBI, HoennSeek_Movement_PangeaCelebiCircle
	waitmovement 0
	playse SE_M_PETAL_DANCE
	fadescreenswapbuffers FADE_TO_WHITE
	call HoennSeek_EventScript_PangeaCelebiAway
	setflag FLAG_HOENN_PANGEA_ARRIVING
	warpwhitefade MAP_PANGEA_EDGE_HOENN, 41, 62
	waitstate
	releaseall
	end

HoennSeek_Movement_PangeaStepBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	face_up
	step_end

HoennSeek_Movement_PangeaCelebiHop:
	jump_in_place_down
	delay_16
	step_end

@ Round you: you stand one tile below it, at the circle's middle.
HoennSeek_Movement_PangeaCelebiCircle:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_left
	face_down
	step_end

@ THE EDGE (data/maps/Pangea_Edge_hoenn/scripts.inc): the landing. Since 2.2-40
@ your CELEBI follows you in PANGEA and takes you home when you talk to it
@ (HoennSeek_EventScript_PangeaFollowerCelebi); THE EDGE's own CELEBI, beside the
@ path, only waits there when yours can't follow you (followers off, or none in
@ the party), and the landing turns you to it then.
HoennSeek_EventScript_PangeaArrive::
	lockall
	setvar VAR_TEMP_1, 0
	clearflag FLAG_HOENN_PANGEA_ARRIVING
	call_if_unset FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI, HoennSeek_EventScript_PangeaFaceEdgeCelebi
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	waitmoncry
	goto_if_set FLAG_HOENN_PANGEA_ENTERED, HoennSeek_EventScript_PangeaArriveAgain
	setflag FLAG_HOENN_PANGEA_ENTERED
	msgbox HoennSeek_Text_PangeaArriveFirst, MSGBOX_DEFAULT
	goto_if_set FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI, HoennSeek_EventScript_PangeaArriveFollows
	msgbox HoennSeek_Text_PangeaArriveWaits, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PangeaArriveFollows:
	msgbox HoennSeek_Text_PangeaArriveFollows, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PangeaArriveAgain:
	goto_if_set FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI, HoennSeek_EventScript_PangeaArriveAgainFollows
	msgbox HoennSeek_Text_PangeaArriveAgain, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PangeaArriveAgainFollows:
	msgbox HoennSeek_Text_PangeaArriveAgainFollows, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_PangeaFaceEdgeCelebi:
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST @ a warp lands you facing south; turn to CELEBI
	return

@ THE EDGE's OnTransition: its CELEBI waits by the path only when yours can't follow.
HoennSeek_EventScript_PangeaEdgeCelebiArm::
	specialvar VAR_RESULT, HoennPangeaCelebiFollows
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_PangeaEdgeCelebiHide
	clearflag FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI
	return

HoennSeek_EventScript_PangeaEdgeCelebiHide:
	setflag FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI
	return

@ 2.2-40: your CELEBI, following you anywhere in PANGEA (HoennPangeaCelebiFollowerScript).
HoennSeek_EventScript_PangeaFollowerCelebi::
	lock
	faceplayer
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_PangeaFollowerCelebiSound, MSGBOX_DEFAULT
	waitmoncry
	msgbox HoennSeek_Text_PangeaGoHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, HoennSeek_EventScript_PangeaGoHome
	msgbox HoennSeek_Text_PangeaStaySide, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PangeaEdgeCelebi::
	lock
	faceplayer
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	waitmoncry
	msgbox HoennSeek_Text_PangeaGoHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, HoennSeek_EventScript_PangeaGoHome
	msgbox HoennSeek_Text_PangeaStay, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PangeaGoHome:
	closemessage
	playse SE_M_PETAL_DANCE
	fadescreenswapbuffers FADE_TO_WHITE
	warpwhitefade MAP_ILEX_FOREST_HNS, 32, 37
	waitstate
	release
	end

@ KURT (his AZALEA object's script, swapped in map.json): once you're one
@ condition short of PANGEA or there, he's felt the ILEX shrine stir. Then his
@ own script (the APRICORN shop) runs as always.
HoennSeek_EventScript_PangeaKurt::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennPangeaUnlockState
	goto_if_eq VAR_RESULT, HOENN_PANGEA_COND_COUNT, HoennSeek_EventScript_PangeaKurtOpen
	goto_if_lt VAR_RESULT, HOENN_PANGEA_COND_COUNT - 1, AzaleaTown_KurtsHouse_EventScript_Kurt
	msgbox HoennSeek_Text_PangeaKurtClose, MSGBOX_DEFAULT
	goto AzaleaTown_KurtsHouse_EventScript_Kurt

HoennSeek_EventScript_PangeaKurtOpen:
	msgbox HoennSeek_Text_PangeaKurtOpen, MSGBOX_DEFAULT
	goto AzaleaTown_KurtsHouse_EventScript_Kurt

@ ELM's call (HOENN_CALL_PANGEA_ELM): KURT phoned him about the shrine.
HoennSeek_EventScript_CallPangeaElm:
	setflag FLAG_HOENN_CALL_PANGEA_ELM
	setspeaker HoennSeek_Text_NameElm
	pokenavcall HoennSeek_Text_CallPangeaElm
	goto HoennSeek_EventScript_CallEnd

@ Debug menu → Utilities → "H&S Pangea unlock" (src/debug.c).
HoennDebug_EventScript_PangeaUnlock::
	special HoennPangeaDebugUnlock
	msgbox HoennDebug_Text_PangeaUnlock, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- 2.2-11 texts
@ Drafts until the dialogue pass (2.2-33).

HoennSeek_Text_PangeaShrineNoCelebi:
	.string "The shrine is glowing softly.\p"
	.string "It feels as if it's waiting for\n"
	.string "a CELEBI. The one {PLAYER} caught\l"
	.string "might know what this is about…$"

HoennSeek_Text_PangeaCelebiComesOut:
	.string "{PLAYER}'s CELEBI came out of\n"
	.string "its POKé BALL by itself!$"

HoennSeek_Text_PangeaFollowerCelebiSound:
	.string "CELEBI: Biii!$"

HoennSeek_Text_PangeaShrineGlows:
	.string "The shrine is glowing softly.\p"
	.string "It feels as if something inside\n"
	.string "has been waiting for {PLAYER}.$"

HoennSeek_Text_PangeaCelebiLooks:
	.string "CELEBI looked at the shrine, then\n"
	.string "at every POKéMON {PLAYER} carries.\p"
	.string "It seems to know every road you've\n"
	.string "walked, and every friend you made.\p"
	.string "CELEBI wants to show you something\n"
	.string "from long, long ago.$"

HoennSeek_Text_PangeaGoAgain:
	.string "Your CELEBI wants to take you back\n"
	.string "to PANGEA. Will you go?$"

HoennSeek_Text_PangeaArriveFirst:
	.string "The forest is gone. A wide meadow\n"
	.string "runs away under an open sky.\p"
	.string "CELEBI has brought {PLAYER} back\n"
	.string "to a time when every region was\l"
	.string "still one land, called PANGEA.\p"
	.string "There are no trainers here, and no\n"
	.string "one to catch. Only POKéMON, living.$"

HoennSeek_Text_PangeaArriveFollows:
	.string "Your CELEBI will stay by your side.\n"
	.string "Talk to it when you want to go home.$"

HoennSeek_Text_PangeaArriveWaits:
	.string "CELEBI will wait here by the path.\n"
	.string "Talk to it when you want to go home.$"

HoennSeek_Text_PangeaArriveAgain:
	.string "CELEBI settles by the path to wait\n"
	.string "for {PLAYER}.$"

HoennSeek_Text_PangeaArriveAgainFollows:
	.string "Your CELEBI floats along at\n"
	.string "{PLAYER}'s side.$"

HoennSeek_Text_PangeaGoHome:
	.string "CELEBI is ready to take you home.\n"
	.string "Go back to ILEX FOREST?$"

HoennSeek_Text_PangeaStay:
	.string "CELEBI will wait here for you.$"

HoennSeek_Text_PangeaStaySide:
	.string "CELEBI will stay by your side.$"

HoennSeek_Text_PangeaKurtClose:
	.string "KURT: {PLAYER}, have you been past\n"
	.string "the shrine in ILEX FOREST lately?\p"
	.string "I take my APRICORNS there to pray.\n"
	.string "These days it feels like the whole\l"
	.string "forest is holding its breath.\p"
	.string "As if it's waiting for one more\n"
	.string "thing before it lets go.$"

HoennSeek_Text_PangeaKurtOpen:
	.string "KURT: {PLAYER}! The shrine in ILEX\n"
	.string "FOREST is glowing! I saw it myself.\p"
	.string "That's CELEBI's doing, no doubt.\n"
	.string "Take your own CELEBI along. Go!$"

HoennSeek_Text_CallPangeaElm:
	.string "Hello, {PLAYER}? It's PROF. ELM!\p"
	.string "KURT just called me from AZALEA.\n"
	.string "He says the shrine in ILEX FOREST\l"
	.string "started glowing this morning!\p"
	.string "He thinks CELEBI is calling for\n"
	.string "someone. And look at you: every\l"
	.string "league, a full POKéDEX, and RED!\p"
	.string "If anyone's being called, it's you.\n"
	.string "Go and see the shrine, {PLAYER}!\p"
	.string "Oh, and take the CELEBI you caught.\n"
	.string "I bet it knows what's going on.$"

HoennDebug_Text_PangeaUnlock:
	.string "Every PANGEA unlock condition now\n"
	.string "counts as met. Check the ILEX shrine.$"
