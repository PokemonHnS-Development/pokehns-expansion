@ Hoenn & Seek: MAVIS, the move maven, in the FALLARBOR move relearner's house
@ (Aidan, Nov 29). C and the design in src/hoenn_move_tutor.c.
@   EGG MOVE    1 BIG PEARL    (an egg move of the Pokémon's first stage)
@   EVENT MOVE  3 STAR PIECES  (a move only a special event gave that line)
@ The item is taken only once a move is learned: the move relearner leaves
@ VAR_0x8004 TRUE then, FALSE when the player gives up.

HoennSeek_EventScript_Mavis::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MET_MAVIS, HoennSeek_EventScript_MavisMenu
	msgbox HoennSeek_Text_MavisIntro, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MET_MAVIS
HoennSeek_EventScript_MavisMenu::
	special HoennTutorClear
	message HoennSeek_Text_MavisWhat
	waitmessage
	dynmultichoice 18, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_MavisEggChoice, HoennSeek_Text_MavisEventChoice, HoennSeek_Text_MavisNothing
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_MavisEgg
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_MavisEvent
HoennSeek_EventScript_MavisBye::
	special HoennTutorClear
	msgbox HoennSeek_Text_MavisBye, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MavisEgg::
	checkitem ITEM_BIG_PEARL, 1
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_MavisNoPearl
	setflag FLAG_HOENN_TUTOR_EGG
	setmoverelearnerstate MOVE_RELEARNER_EGG_MOVES
	bufferstring STR_VAR_3, MoveRelearner_Text_EggMoveLWR
	call HoennSeek_EventScript_MavisTeach
	special HoennTutorClear
	goto_if_ne VAR_0x8009, TRUE, HoennSeek_EventScript_MavisMenu
	removeitem ITEM_BIG_PEARL, 1
	msgbox HoennSeek_Text_MavisTookPearl, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MavisMenu

HoennSeek_EventScript_MavisEvent::
	checkitem ITEM_STAR_PIECE, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_MavisNoStars
	setflag FLAG_HOENN_TUTOR_EVENT
	setmoverelearnerstate MOVE_RELEARNER_TUTOR_MOVES
	bufferstring STR_VAR_3, HoennSeek_Text_MavisEventMoveLWR
	call HoennSeek_EventScript_MavisTeach
	special HoennTutorClear
	goto_if_ne VAR_0x8009, TRUE, HoennSeek_EventScript_MavisMenu
	removeitem ITEM_STAR_PIECE, 3
	msgbox HoennSeek_Text_MavisTookStars, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MavisMenu

@ Picks a Pokémon (party or PC) and opens the move relearner. VAR_0x8009 is
@ TRUE once a move was learned.
HoennSeek_EventScript_MavisTeach::
	setvar VAR_0x8009, FALSE
	msgbox HoennSeek_Text_MavisWhichMon, MSGBOX_DEFAULT
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, HoennSeek_EventScript_MavisTeachEnd
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_MavisEggMon
	special HasMovesToRelearn
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_MavisNoMoves
	msgbox MoveRelearner_Text_WhichXmoveShouldTeach, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	waitstate
	goto_if_ne VAR_0x8004, TRUE, HoennSeek_EventScript_MavisTeachEnd
	setvar VAR_0x8009, TRUE
HoennSeek_EventScript_MavisTeachEnd:
	return

HoennSeek_EventScript_MavisEggMon:
	msgbox HoennSeek_Text_MavisEggMon, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_MavisNoMoves:
	msgbox HoennSeek_Text_MavisNoMoves, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_MavisNoPearl:
	msgbox HoennSeek_Text_MavisNoPearl, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MavisMenu

HoennSeek_EventScript_MavisNoStars:
	msgbox HoennSeek_Text_MavisNoStars, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MavisMenu

@ ---- ETHAN or LYRA's call (HOENN_CALL_MAVIS), once you've reached HOENN ----
HoennSeek_EventScript_CallMavis::
	setflag FLAG_HOENN_CALL_MAVIS
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallMavis
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_CallMavis:
	.string "You're in HOENN now, right?\n"
	.string "PROF. OAK has a tip for you.\p"
	.string "He trades letters with the MOVE\n"
	.string "RELEARNER in FALLARBOR TOWN.\p"
	.string "His sister MAVIS lives there too.\n"
	.string "She teaches moves a POKéMON could\l"
	.string "never learn the usual way!\p"
	.string "An EGG MOVE costs a BIG PEARL.\n"
	.string "A move only a special event ever\l"
	.string "gave costs three STAR PIECES.\p"
	.string "And she only takes them if it\n"
	.string "learns the move. Go see her!$"

HoennSeek_Text_MavisIntro:
	.string "I'm MAVIS. My brother over there helps\n"
	.string "POKéMON remember what they forgot.\p"
	.string "I teach what they could never learn\n"
	.string "the usual way.\p"
	.string "An EGG MOVE, one a POKéMON only gets\n"
	.string "from its parents, for a BIG PEARL.\p"
	.string "An EVENT MOVE, one only a special\n"
	.string "event ever gave its kind, for three\l"
	.string "STAR PIECES.\p"
	.string "You pay only if it learns the move.$"

HoennSeek_Text_MavisWhat:
	.string "Which kind of move shall I teach?$"

HoennSeek_Text_MavisEggChoice:
	.string "EGG MOVE$"

HoennSeek_Text_MavisEventChoice:
	.string "EVENT MOVE$"

HoennSeek_Text_MavisNothing:
	.string "NOTHING$"

HoennSeek_Text_MavisEventMoveLWR:
	.string "event move$"

HoennSeek_Text_MavisWhichMon:
	.string "Which POKéMON shall I teach?$"

HoennSeek_Text_MavisEggMon:
	.string "It hasn't even hatched yet!$"

HoennSeek_Text_MavisNoMoves:
	.string "There's nothing of that kind I can\n"
	.string "teach this POKéMON.$"

HoennSeek_Text_MavisNoPearl:
	.string "An EGG MOVE costs a BIG PEARL.\n"
	.string "Come back when you have one.$"

HoennSeek_Text_MavisNoStars:
	.string "An EVENT MOVE costs three STAR\n"
	.string "PIECES. Come back with them.$"

HoennSeek_Text_MavisTookPearl:
	.string "{PLAYER} handed over a BIG PEARL.$"

HoennSeek_Text_MavisTookStars:
	.string "{PLAYER} handed over three\n"
	.string "STAR PIECES.$"

HoennSeek_Text_MavisBye:
	.string "Come back if one needs a move it\n"
	.string "was never meant to have.$"
