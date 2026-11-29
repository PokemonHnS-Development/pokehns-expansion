@ Hoenn & Seek (Nov 29, after the full playtest): the strength mediums.
@ SERA (MR. PSYCHIC's house, SAFFRON) and her twin SOLA (the mind reader's
@ parlor, MOSSDEEP) move a Pokémon's effort values between stats, HALF or ALL,
@ once its training is complete (510), or clear one stat after a warning and
@ two confirmations. No numbers are ever shown. Code: src/hoenn_ev_editor.c.
@ VAR_0x8004 party slot, VAR_0x8005 stat from (or cleared), VAR_0x8006 stat to,
@ VAR_0x8007 HOENN_EV_HALF/ALL. ETHAN or LYRA's call about SERA is
@ HOENN_CALL_MEDIUMS (src/hoenn_2_1_lane_a.c).

HoennSeek_EventScript_MediumSera::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MET_SERA, HoennSeek_EventScript_MediumMenu
	msgbox HoennSeek_Text_SeraIntro, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_MediumHowItWorks, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MET_SERA
	goto HoennSeek_EventScript_MediumMenu

HoennSeek_EventScript_MediumSola::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MET_SOLA, HoennSeek_EventScript_MediumMenu
	msgbox HoennSeek_Text_SolaIntro, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_MediumHowItWorks, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MET_SOLA
HoennSeek_EventScript_MediumMenu::
	message HoennSeek_Text_MediumWhatShallIDo
	waitmessage
	dynmultichoice 18, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_MediumMove, HoennSeek_Text_MediumClear, HoennSeek_Text_MediumNothing
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_MediumMove
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_MediumClear
HoennSeek_EventScript_MediumBye::
	msgbox HoennSeek_Text_MediumBye, MSGBOX_DEFAULT
	release
	end

@ Sets VAR_0x8004 and STR_VAR_1 (nickname), or ends the talk.
HoennSeek_EventScript_MediumChooseMon::
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, HoennSeek_EventScript_MediumBye
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, HoennSeek_EventScript_MediumEgg
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	return

HoennSeek_EventScript_MediumEgg::
	msgbox HoennSeek_Text_MediumEgg, MSGBOX_DEFAULT
	release
	end

@ Shows the stat list; VAR_RESULT is the stat, or MULTI_B_PRESSED.
HoennSeek_EventScript_MediumStatMenu::
	special HoennEvPushStatList
	dynmultistack 18, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

HoennSeek_EventScript_MediumTrance::
	closemessage
	fadescreenspeed FADE_TO_WHITE, 4
	playse SE_M_MOONLIGHT
	waitse
	fadescreenspeed FADE_FROM_WHITE, 4
	playfanfare MUS_LEVEL_UP
	waitfanfare
	return

@ ---- MOVE: HALF or ALL of one stat's training into another ----
HoennSeek_EventScript_MediumMove::
	msgbox HoennSeek_Text_MediumWhichMon, MSGBOX_DEFAULT
	call HoennSeek_EventScript_MediumChooseMon
	specialvar VAR_RESULT, HoennEvTrainingState
	goto_if_ne VAR_RESULT, HOENN_EV_FULL, HoennSeek_EventScript_MediumNotSettled
HoennSeek_EventScript_MediumPickFrom::
	message HoennSeek_Text_MediumWhichFrom
	waitmessage
	call HoennSeek_EventScript_MediumStatMenu
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, HoennSeek_EventScript_MediumBye
	copyvar VAR_0x8005, VAR_RESULT
	setvar VAR_0x8006, 255
	specialvar VAR_RESULT, HoennEvStatState
	goto_if_eq VAR_RESULT, HOENN_EV_NONE, HoennSeek_EventScript_MediumNothingToMove
HoennSeek_EventScript_MediumPickTo::
	message HoennSeek_Text_MediumWhichTo
	waitmessage
	call HoennSeek_EventScript_MediumStatMenu
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, HoennSeek_EventScript_MediumPickFrom
	goto_if_eq VAR_RESULT, VAR_0x8005, HoennSeek_EventScript_MediumSameStat
	copyvar VAR_0x8006, VAR_RESULT
	@ Is the stat it goes to full already? Ask about it, then put the names back.
	copyvar VAR_0x8008, VAR_0x8005
	copyvar VAR_0x8005, VAR_0x8006
	specialvar VAR_RESULT, HoennEvStatState
	copyvar VAR_0x8005, VAR_0x8008
	copyvar VAR_0x8009, VAR_RESULT
	specialvar VAR_RESULT, HoennEvStatState
	goto_if_eq VAR_0x8009, HOENN_EV_FULL, HoennSeek_EventScript_MediumTargetFull
	message HoennSeek_Text_MediumHowMuch
	waitmessage
	dynmultichoice 18, 0, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_MediumHalf, HoennSeek_Text_MediumAll
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, HoennSeek_EventScript_MediumPickTo
	copyvar VAR_0x8007, VAR_RESULT
	goto_if_eq VAR_0x8007, HOENN_EV_ALL, HoennSeek_EventScript_MediumConfirmAll
	msgbox HoennSeek_Text_MediumConfirmHalf, MSGBOX_YESNO
	goto HoennSeek_EventScript_MediumDoMove
HoennSeek_EventScript_MediumConfirmAll:
	msgbox HoennSeek_Text_MediumConfirmAll, MSGBOX_YESNO
HoennSeek_EventScript_MediumDoMove:
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_MediumBye
	specialvar VAR_0x8009, HoennEvMove
	call HoennSeek_EventScript_MediumTrance
	goto_if_eq VAR_0x8009, HOENN_EV_MOVED_SOME, HoennSeek_EventScript_MediumMovedSome
	goto_if_eq VAR_0x8009, HOENN_EV_MOVED_NONE, HoennSeek_EventScript_MediumTargetFull
	msgbox HoennSeek_Text_MediumMovedAll, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MediumMovedSome::
	msgbox HoennSeek_Text_MediumMovedSome, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MediumNotSettled::
	msgbox HoennSeek_Text_MediumNotSettled, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MediumNothingToMove::
	msgbox HoennSeek_Text_MediumNothingToMove, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MediumPickFrom

HoennSeek_EventScript_MediumSameStat::
	msgbox HoennSeek_Text_MediumSameStat, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MediumPickTo

HoennSeek_EventScript_MediumTargetFull::
	msgbox HoennSeek_Text_MediumTargetFull, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MediumPickTo

@ ---- CLEAR: forget one stat's training, after a warning and two YES ----
HoennSeek_EventScript_MediumClear::
	msgbox HoennSeek_Text_MediumWhichMon, MSGBOX_DEFAULT
	call HoennSeek_EventScript_MediumChooseMon
	specialvar VAR_RESULT, HoennEvTrainingState
	goto_if_eq VAR_RESULT, HOENN_EV_NONE, HoennSeek_EventScript_MediumUntrained
HoennSeek_EventScript_MediumPickClear::
	message HoennSeek_Text_MediumWhichClear
	waitmessage
	call HoennSeek_EventScript_MediumStatMenu
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, HoennSeek_EventScript_MediumBye
	copyvar VAR_0x8005, VAR_RESULT
	setvar VAR_0x8006, 255
	specialvar VAR_RESULT, HoennEvStatState
	goto_if_eq VAR_RESULT, HOENN_EV_NONE, HoennSeek_EventScript_MediumNothingToClear
	msgbox HoennSeek_Text_MediumClearWarning, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_MediumClearKept
	msgbox HoennSeek_Text_MediumClearLastChance, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_MediumClearKept
	special HoennEvClear
	call HoennSeek_EventScript_MediumTrance
	msgbox HoennSeek_Text_MediumCleared, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MediumUntrained::
	msgbox HoennSeek_Text_MediumUntrained, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_MediumNothingToClear::
	msgbox HoennSeek_Text_MediumNothingToClear, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_MediumPickClear

HoennSeek_EventScript_MediumClearKept::
	msgbox HoennSeek_Text_MediumClearKept, MSGBOX_DEFAULT
	release
	end

@ ---- ETHAN or LYRA's call (HOENN_CALL_MEDIUMS) ----
HoennSeek_EventScript_CallMediums::
	setflag FLAG_HOENN_CALL_MEDIUMS
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallMediums
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------------------
HoennSeek_Text_SeraIntro:
	.string "Oh… hello. I'm SERA.\n"
	.string "MR. PSYCHIC lets me use his table.\p"
	.string "I'm a CHANNELER, but I don't listen\n"
	.string "to spirits. I listen to POKéMON.\p"
	.string "My twin, SOLA, does the same far\n"
	.string "away, in MOSSDEEP CITY in HOENN.$"

HoennSeek_Text_SolaIntro:
	.string "Oh… hello. I'm SOLA.\n"
	.string "I came to MOSSDEEP to study with\l"
	.string "the guru here.\p"
	.string "He reads what a POKéMON could be.\n"
	.string "I feel what it already is.\p"
	.string "My twin, SERA, does the same far\n"
	.string "away, in SAFFRON CITY in KANTO.$"

HoennSeek_Text_MediumHowItWorks:
	.string "Every battle a POKéMON fights\n"
	.string "leaves a little strength behind.\p"
	.string "It settles wherever the training\n"
	.string "went: its HP, its SPEED…\p"
	.string "Once a POKéMON has taken in all the\n"
	.string "strength it can hold, I can move it.\p"
	.string "Half of one stat's strength, or all\n"
	.string "of it, into another.\p"
	.string "I can also clear one stat's strength\n"
	.string "away, if you want to train it again.$"

HoennSeek_Text_MediumWhatShallIDo:
	.string "What shall I do for you?$"

HoennSeek_Text_MediumMove:
	.string "MOVE$"

HoennSeek_Text_MediumClear:
	.string "CLEAR$"

HoennSeek_Text_MediumNothing:
	.string "NOTHING$"

HoennSeek_Text_MediumHalf:
	.string "HALF$"

HoennSeek_Text_MediumAll:
	.string "ALL$"

HoennSeek_Text_MediumBye:
	.string "Come back whenever you like.$"

HoennSeek_Text_MediumEgg:
	.string "An EGG… Nothing has trained in\n"
	.string "there yet. Let it hatch first.$"

HoennSeek_Text_MediumWhichMon:
	.string "Which POKéMON shall I listen to?$"

HoennSeek_Text_MediumNotSettled:
	.string "I can feel {STR_VAR_1}'s strength,\n"
	.string "but it isn't settled yet.\p"
	.string "Train it until it can't take in any\n"
	.string "more. Then I can move it for you.$"

HoennSeek_Text_MediumWhichFrom:
	.string "Which strength shall I draw from?$"

HoennSeek_Text_MediumNothingToMove:
	.string "There's no strength in its\n"
	.string "{STR_VAR_2} to move.$"

HoennSeek_Text_MediumWhichTo:
	.string "Where shall its {STR_VAR_2} go?$"

HoennSeek_Text_MediumSameStat:
	.string "That's where it already is.$"

HoennSeek_Text_MediumTargetFull:
	.string "Its {STR_VAR_3} can't hold any\n"
	.string "more strength. Pick another.$"

HoennSeek_Text_MediumHowMuch:
	.string "How much of its {STR_VAR_2}?$"

HoennSeek_Text_MediumConfirmHalf:
	.string "I'll move half of {STR_VAR_1}'s\n"
	.string "{STR_VAR_2} into its {STR_VAR_3}.\p"
	.string "Shall I?$"

HoennSeek_Text_MediumConfirmAll:
	.string "I'll move all of {STR_VAR_1}'s\n"
	.string "{STR_VAR_2} into its {STR_VAR_3}.\p"
	.string "Shall I?$"

HoennSeek_Text_MediumMovedAll:
	.string "There. {STR_VAR_1} feels it in\n"
	.string "its {STR_VAR_3} now.$"

HoennSeek_Text_MediumMovedSome:
	.string "I moved what I could.\p"
	.string "Its {STR_VAR_3} couldn't take in much\n"
	.string "more strength, so the rest stayed\l"
	.string "in its {STR_VAR_2}.$"

HoennSeek_Text_MediumUntrained:
	.string "{STR_VAR_1} hasn't trained at all\n"
	.string "yet. There's nothing to clear.$"

HoennSeek_Text_MediumWhichClear:
	.string "Which strength shall I clear?$"

HoennSeek_Text_MediumNothingToClear:
	.string "There's no strength in its\n"
	.string "{STR_VAR_2} to clear.$"

HoennSeek_Text_MediumClearWarning:
	.string "Careful. {STR_VAR_1} will forget\n"
	.string "every bit of training in its\l"
	.string "{STR_VAR_2}.\p"
	.string "It will be as if it never trained\n"
	.string "it, and you'll have to train it\l"
	.string "all over again.\p"
	.string "Are you sure?$"

HoennSeek_Text_MediumClearLastChance:
	.string "Once it's gone, I can't bring it\n"
	.string "back. Clear {STR_VAR_1}'s {STR_VAR_2}?$"

HoennSeek_Text_MediumClearKept:
	.string "Good. Training is hard won.\n"
	.string "Keep it while you're unsure.$"

HoennSeek_Text_MediumCleared:
	.string "It's done. {STR_VAR_1}'s {STR_VAR_2}\n"
	.string "is a blank page now.\p"
	.string "Train it however you like.$"

HoennSeek_Text_CallMediums:
	.string "A KANTO BADGE already! PROF. OAK\n"
	.string "read me the LEAGUE's note.\p"
	.string "Listen, I met a CHANNELER named\n"
	.string "SERA in MR. PSYCHIC's house in\l"
	.string "SAFFRON CITY.\p"
	.string "She can feel the strength a\n"
	.string "POKéMON's training left behind,\l"
	.string "and move it to another stat!\p"
	.string "It only works once a POKéMON is\n"
	.string "fully trained, though.\p"
	.string "And the KANTO GYM LEADERS heard a\n"
	.string "JOHTO champion is coming.\p"
	.string "They've trained their teams hard\n"
	.string "and given them held items.\l"
	.string "Be ready!$"
