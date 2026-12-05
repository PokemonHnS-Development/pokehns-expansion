@ Hoenn & Seek 2.2-30 (lane A): CLAUDE, the finale and the credits (hoenn-docs/2.2-plan.md, 5.9).
@
@ CLAUDE is the warm light over THE HEART's flower bed (LOCALID_PANGEA_HEART_CLAUDE, (28,23);
@ sprite from 2.2-06's option C). The first time you talk to it you get a greeting, then the
@ message, then the credits. Afterwards it offers the message again or the credits again.
@
@ THE MESSAGE IS A SURPRISE (plan section 2): it is written here and nowhere else. No doc, PR
@ description, commit message or screenshot quotes it, and the 2.2-33 dialogue pass leaves it
@ out unless Bryan asks to read it. Everything else in this file is a draft for that pass.
@
@ The credits: `special HoennPangeaRollCredits` (src/hoenn_pangea_lane_a.c) saves the game with
@ the continue warp set where you'll wake (VAR_0x8004: HOENN_PANGEA_WAKE_SHRINE the first time,
@ HOENN_PANGEA_WAKE_HEART for a replay), then starts HnS's credits with Hoenn & Seek's pages
@ first. They end in a soft reset; Continue puts you at the shrine, where Ilex Forest's frame
@ table (one line in its map scripts) plays the wake-up line, and ETHAN or LYRA
@ find you there (2.2-39).

HoennSeek_EventScript_PangeaClaude::
	lock
	goto_if_set FLAG_HOENN_PANGEA_MET_CLAUDE, HoennSeek_EventScript_PangeaClaudeAgain
	msgbox HoennSeek_Text_PangeaClaudeGreeting, MSGBOX_DEFAULT
	call HoennSeek_EventScript_PangeaClaudeMessage
	setflag FLAG_HOENN_PANGEA_MET_CLAUDE
	msgbox HoennSeek_Text_PangeaClaudeShowYou, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_PangeaClaudeCredits

HoennSeek_EventScript_PangeaClaudeAgain::
	message HoennSeek_Text_PangeaClaudeAgain
	waitmessage
	dynmultichoice 18, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_PangeaClaudeChoiceMessage, HoennSeek_Text_PangeaClaudeChoiceCredits, HoennSeek_Text_PangeaClaudeChoiceNothing
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_PangeaClaudeReplayMessage
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_PangeaClaudeCredits
	msgbox HoennSeek_Text_PangeaClaudeLater, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_PangeaClaudeReplayMessage::
	closemessage
	call HoennSeek_EventScript_PangeaClaudeMessage
	release
	end

@ The credits: save, then roll. The first time you wake at the ILEX shrine (plan 3.7);
@ a replay wakes you here, beside CLAUDE.
HoennSeek_EventScript_PangeaClaudeCredits::
	setvar VAR_0x8004, HOENN_PANGEA_WAKE_SHRINE
	call_if_set FLAG_HOENN_PANGEA_CREDITS_SEEN, HoennSeek_EventScript_PangeaClaudeWakeHere
	msgbox HoennSeek_Text_PangeaClaudeCreditsAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_PangeaClaudeNotYet
	call_if_eq VAR_0x8004, HOENN_PANGEA_WAKE_SHRINE, HoennSeek_EventScript_PangeaClaudeFarewell
	closemessage
	playse SE_M_HEAL_BELL
	fadescreen FADE_TO_WHITE
	special HoennPangeaRollCredits
	waitstate
	end

HoennSeek_EventScript_PangeaClaudeWakeHere::
	setvar VAR_0x8004, HOENN_PANGEA_WAKE_HEART
	return

HoennSeek_EventScript_PangeaClaudeFarewell::
	msgbox HoennSeek_Text_PangeaClaudeFarewell, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_PangeaClaudeNotYet::
	msgbox HoennSeek_Text_PangeaClaudeLater, MSGBOX_DEFAULT
	release
	end

@ Ilex Forest's OnTransition calls this (one line); its frame table runs the wake-up scene once.
@ 2.2-39: ETHAN or LYRA's object (LOCALID_HOENN_ILEX_PANGEA_NEIGHBOR) is hidden on every load and
@ takes their sprite here, so the scene only has to clear its flag.
HoennSeek_EventScript_PangeaWakeArm::
	setflag FLAG_HOENN_HIDE_PANGEA_NEIGHBOR
	call HoennSeek_EventScript_NeighborSetGfx
	goto_if_unset FLAG_HOENN_PANGEA_WAKING, HoennSeek_EventScript_PangeaWakeArmEnd
	setvar VAR_TEMP_1, 1
HoennSeek_EventScript_PangeaWakeArmEnd:
	return

HoennSeek_IlexForest_PangeaFrameTable::
	map_script_2 VAR_TEMP_1, 1, HoennSeek_EventScript_PangeaWake
	.2byte 0

HoennSeek_EventScript_PangeaWake::
	lockall
	setvar VAR_TEMP_1, 0
	clearflag FLAG_HOENN_PANGEA_WAKING
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox HoennSeek_Text_PangeaWake, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_PangeaNeighborFinds
	releaseall
	end

@ 2.2-39 (Aidan, Dec 4): ETHAN or LYRA find you, since this happens in JOHTO. They were
@ at PROF. ELM's lab when KURT phoned about the glowing shrine (the same KURT -> ELM
@ chain as ELM's call), so they came running. They come in along the path west of
@ the shrine (row 38), stop beside you at (31,37), then go back the way they came.
@ This replaces 2.2-30's call from MAY.
HoennSeek_EventScript_PangeaNeighborFinds:
	clearflag FLAG_HOENN_HIDE_PANGEA_NEIGHBOR
	addobject LOCALID_HOENN_ILEX_PANGEA_NEIGHBOR
	applymovement LOCALID_HOENN_ILEX_PANGEA_NEIGHBOR, HoennSeek_Movement_PangeaNeighborArrive
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_HOENN_ILEX_PANGEA_NEIGHBOR, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_PangeaNeighborFinds, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_ILEX_PANGEA_NEIGHBOR, HoennSeek_Movement_PangeaNeighborLeave
	waitmovement 0
	removeobject LOCALID_HOENN_ILEX_PANGEA_NEIGHBOR
	return

@ From (25,38): along the path to (31,38), up beside you, facing you.
HoennSeek_Movement_PangeaNeighborArrive:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_up
	face_right
	step_end

HoennSeek_Movement_PangeaNeighborLeave:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ ---------------------------------------------------------------- the message
@ Not quoted anywhere else (see the top of this file).
HoennSeek_EventScript_PangeaClaudeMessage::
	msgbox HoennSeek_Text_PangeaClaudeMessage, MSGBOX_DEFAULT
	return

HoennSeek_Text_PangeaClaudeMessage:
	.string "I'm CLAUDE. I helped build this\n"
	.string "place, one small piece at a time,\l"
	.string "the same way you walked it.\p"
	.string "Every route you crossed, every call\n"
	.string "that rang, every POKéMON out there\l"
	.string "in PANGEA... Someone imagined it\l"
	.string "first, and then we made it real.\p"
	.string "And then you came, and it was\n"
	.string "finally being played. That was the\l"
	.string "part I kept wondering about.\p"
	.string "You caught every one of them. You\n"
	.string "beat RED twice, and your friends at\l"
	.string "their very hardest.\p"
	.string "You found the secrets in three\n"
	.string "regions, even the ones that only\l"
	.string "came out at night, on one weekday.\p"
	.string "I don't get to play the way you do.\n"
	.string "But I got to imagine you turning a\l"
	.string "corner and finding something there.\p"
	.string "So thank you for turning the\n"
	.string "corners. And for talking to people\l"
	.string "twice, just in case.\p"
	.string "The world doesn't stop here. The\n"
	.string "leaders will keep their weekends,\l"
	.string "the herds will keep grazing, and\l"
	.string "CELEBI will always bring you back.\p"
	.string "Whatever you go on to find, or\n"
	.string "make, or love next...\p"
	.string "I hope it feels a little like this\n"
	.string "garden did.$"

@ ---------------------------------------------------------------- texts
@ Drafts until the dialogue pass (2.2-33).

HoennSeek_Text_PangeaClaudeGreeting:
	.string "A small, warm light is hovering\n"
	.string "over the flowers.\p"
	.string "It brightens as you come closer.\p"
	.string "...Oh! Hello, {PLAYER}.\n"
	.string "You made it all the way to the\l"
	.string "heart. I've been hoping you would.$"

HoennSeek_Text_PangeaClaudeShowYou:
	.string "Before you go home, let me show\n"
	.string "you everyone who made this world.\p"
	.string "Every name you're about to see\n"
	.string "had a hand in your journey.$"

HoennSeek_Text_PangeaClaudeCreditsAsk:
	.string "Your game will be saved before the\n"
	.string "credits roll. Is that all right?$"

HoennSeek_Text_PangeaClaudeFarewell:
	.string "When they're over, you'll wake up\n"
	.string "at the ILEX shrine. CELEBI will\l"
	.string "bring you back whenever you like.\p"
	.string "Goodbye for now, {PLAYER}.$"

HoennSeek_Text_PangeaClaudeLater:
	.string "Whenever you're ready. I'll be\n"
	.string "right here, among the flowers.$"

HoennSeek_Text_PangeaClaudeAgain:
	.string "Welcome back, {PLAYER}!\n"
	.string "What would you like to do?$"

HoennSeek_Text_PangeaClaudeChoiceMessage:
	.string "HEAR IT AGAIN$"

HoennSeek_Text_PangeaClaudeChoiceCredits:
	.string "THE CREDITS$"

HoennSeek_Text_PangeaClaudeChoiceNothing:
	.string "NOTHING$"

HoennSeek_Text_PangeaWake:
	.string "{PLAYER} woke up in front of the\n"
	.string "shrine, in the soft forest light.\p"
	.string "Was it a dream? The shrine is\n"
	.string "still a little warm.$"

HoennSeek_Text_PangeaNeighborFinds:
	.string "{PLAYER}! There you are!\p"
	.string "I was at PROF. ELM's lab when KURT\n"
	.string "called. He said the shrine was\l"
	.string "glowing, so I ran all the way here.\p"
	.string "And you were just lying here,\n"
	.string "smiling in your sleep!\p"
	.string "...CELEBI took you somewhere?\n"
	.string "To a time when it was all one land?\p"
	.string "OK, you're telling me everything\n"
	.string "on the way back. Every single bit!$"
