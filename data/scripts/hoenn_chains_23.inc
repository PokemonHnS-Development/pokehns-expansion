@ Hoenn & Seek 2.3 P9: more weekend chains, on the 2.1-21 engine
@ (src/hoenn_fan_chains.c explains the weekend rule, where the leader is and the
@ pool; data/hoenn/fan_chains.json lists the places and the pool lines).

@ ---------------------------------------------------------------- 2.3 P9a: WHITNEY's weekend chain
@ Four weekends: MOOMOO FARM (the RADIO TOWER asked her onto BUENA's show and
@ she's scared she'll cry on air), the BARN on ROUTE 39 (practice with the
@ MILTANK; a MILTANK question; MOOMOO MILK), the RADIO TOWER 1F (after the
@ show: she cried, and the listeners loved it; a SILK SCARF), MOOMOO FARM again
@ (the fans' MILTANK DOLL). Then her pool lines. Her weekend spot calls
@ ChainSpot_WHITNEY first (gen_hoenn_weekends.py): VAR_RESULT TRUE = it spoke.

HoennSeek_EventScript_ChainSpot_WHITNEY::
	goto_if_ge VAR_HOENN_CHAIN_WHITNEY, HOENN_CHAIN_DONE, HoennSeek_EventScript_ChainWhitneyPool
	setvar VAR_0x8004, HOENN_CHAIN_WHITNEY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainWhitneySpotWait
	goto_if_eq VAR_HOENN_CHAIN_WHITNEY, 0, HoennSeek_EventScript_ChainWhitneyStep1
	goto_if_eq VAR_HOENN_CHAIN_WHITNEY, 3, HoennSeek_EventScript_ChainWhitneyStep4
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainWhitneyPool:
	callnative HoennSeek_ChainPoolLine
	.2byte HOENN_CHAIN_WHITNEY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainWhitneyReturn
	callstd MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ChainWhitneyReturn:
	return

@ At the spot but not ready: only right after step 1 (she's elsewhere for 2 and 3).
HoennSeek_EventScript_ChainWhitneySpotWait:
	goto_if_ne VAR_HOENN_CHAIN_WHITNEY, 1, HoennSeek_EventScript_ChainWhitneyFalse
	msgbox HoennSeek_Text_ChainWhitneyWaitBarn, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainWhitneyFalse:
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainWhitneyStep1:
	msgbox HoennSeek_Text_ChainWhitneyStep1, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_WHITNEY
	special HoennChainStepDone
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainWhitneyStep4:
	msgbox HoennSeek_Text_ChainWhitneyStep4, MSGBOX_DEFAULT
	givedecoration DECOR_MILTANK_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainWhitneyNoRoom
	setvar VAR_0x8004, HOENN_CHAIN_WHITNEY
	special HoennChainStepDone
	msgbox HoennSeek_Text_ChainWhitneyStep4After, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ No room in the PC for the doll: the step waits (she's still ready, at the spot).
HoennSeek_EventScript_ChainWhitneyNoRoom:
	msgbox HoennSeek_Text_ChainWhitneyNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ ROUTE 39's BARN, in the aisle by the MILTANK's stall: there only while step 2
@ is ready (stage 1) or for the rest of the weekend she did it (stage 2).
HoennSeek_EventScript_ChainWhitneyBarn::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_WHITNEY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainWhitneyBarnAfter
	msgbox HoennSeek_Text_ChainWhitneyBarn1, MSGBOX_DEFAULT
	message HoennSeek_Text_ChainWhitneyQuiz
	waitmessage
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_ChainWhitneyMilkDrink, HoennSeek_Text_ChainWhitneyRollout, HoennSeek_Text_ChainWhitneyAttract
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_ChainWhitneyQuizRollout
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_ChainWhitneyQuizAttract
	msgbox HoennSeek_Text_ChainWhitneyQuizMilkDrink, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ChainWhitneyBarnGift
HoennSeek_EventScript_ChainWhitneyQuizRollout:
	msgbox HoennSeek_Text_ChainWhitneyQuizRollout, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ChainWhitneyBarnGift
HoennSeek_EventScript_ChainWhitneyQuizAttract:
	msgbox HoennSeek_Text_ChainWhitneyQuizAttract, MSGBOX_DEFAULT
HoennSeek_EventScript_ChainWhitneyBarnGift:
	giveitem ITEM_MOOMOO_MILK, 3
	msgbox HoennSeek_Text_ChainWhitneyBarn2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_WHITNEY
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainWhitneyBarnAfter:
	msgbox HoennSeek_Text_ChainWhitneyWaitRadio, MSGBOX_DEFAULT
	release
	end

@ The RADIO TOWER 1F, by the plants: step 3 (stage 2), then the rest of that weekend (stage 3).
HoennSeek_EventScript_ChainWhitneyRadio::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_WHITNEY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainWhitneyRadioAfter
	msgbox HoennSeek_Text_ChainWhitneyRadio1, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	msgbox HoennSeek_Text_ChainWhitneyRadio2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_WHITNEY
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainWhitneyRadioAfter:
	msgbox HoennSeek_Text_ChainWhitneyWaitFarm, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CallWhitneyChain::
	setflag FLAG_HOENN_CALL_WHITNEY_CHAIN
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallWhitneyChain
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_ChainWhitneyStep1:
	.string "{PLAYER}! Oh, I'm so glad it's you.\n"
	.string "I have to tell somebody.\p"
	.string "The RADIO TOWER called. BUENA wants\n"
	.string "me on her show! Me and MILTANK!\p"
	.string "It's live. On the air. Everybody in\n"
	.string "JOHTO will hear it.\p"
	.string "What if somebody asks about the\n"
	.string "time I lost and I start crying?\l"
	.string "ON THE RADIO?\p"
	.string "Okay. Okay! I'm going to practice.\n"
	.string "In the BARN, with the MILTANK here.\p"
	.string "Come next weekend and listen?\n"
	.string "Please? You can be my audience!$"

HoennSeek_Text_ChainWhitneyWaitBarn:
	.string "Next weekend, in the BARN! I'm\n"
	.string "writing down what to say. Ugh.$"

HoennSeek_Text_ChainWhitneyBarn1:
	.string "{PLAYER}! My audience! Okay, sit\n"
	.string "down. Well, stand. It's a barn.\p"
	.string "BUENA always asks her guests a\n"
	.string "quiz question. So I made one up!\p"
	.string "Pretend you're calling in to the\n"
	.string "show, okay? Ahem!$"

HoennSeek_Text_ChainWhitneyQuiz:
	.string "Which move is MILTANK famous for?$"

HoennSeek_Text_ChainWhitneyMilkDrink:
	.string "MILK DRINK$"

HoennSeek_Text_ChainWhitneyRollout:
	.string "ROLLOUT$"

HoennSeek_Text_ChainWhitneyAttract:
	.string "ATTRACT$"

HoennSeek_Text_ChainWhitneyQuizMilkDrink:
	.string "MILK DRINK! That's what the farm\n"
	.string "says too. Ding ding ding!$"

HoennSeek_Text_ChainWhitneyQuizRollout:
	.string "ROLLOUT? Hey! That's what everyone\n"
	.string "says after they battle me!\p"
	.string "...You know what, that's right too.\n"
	.string "Ding ding ding!$"

HoennSeek_Text_ChainWhitneyQuizAttract:
	.string "ATTRACT! Because MILTANK is SO cute.\n"
	.string "I can't argue with that. Ding!$"

HoennSeek_Text_ChainWhitneyBarn2:
	.string "See? I didn't cry once! The farm\n"
	.string "gave me these for my audience.\p"
	.string "The show's next weekend. Meet me\n"
	.string "at the RADIO TOWER after, okay?\l"
	.string "I'll need a hug. Or a snack.$"

HoennSeek_Text_ChainWhitneyWaitRadio:
	.string "Next weekend's the big day! Meet me\n"
	.string "at the RADIO TOWER, in GOLDENROD.$"

HoennSeek_Text_ChainWhitneyRadio1:
	.string "{PLAYER}! I did it! Well...\p"
	.string "A little girl called in. She said\n"
	.string "she lost her first battle, and\l"
	.string "asked what to do.\p"
	.string "And I cried. On the radio. In front\n"
	.string "of everybody!\p"
	.string "But then the phones wouldn't stop\n"
	.string "ringing. People said it was the\l"
	.string "best show BUENA ever had.\p"
	.string "They said it's okay to cry if you\n"
	.string "get back up. That's my whole thing!\p"
	.string "BUENA gave me this for coming. I\n"
	.string "want you to have it.$"

HoennSeek_Text_ChainWhitneyRadio2:
	.string "It's soft, like MILTANK. NORMAL\n"
	.string "POKéMON hit harder holding one.\p"
	.string "Come to the farm next weekend.\n"
	.string "The fans sent something!$"

HoennSeek_Text_ChainWhitneyWaitFarm:
	.string "Next weekend, MOOMOO FARM. You'll\n"
	.string "see. It's SO cute!$"

HoennSeek_Text_ChainWhitneyStep4:
	.string "{PLAYER}! Look! A listener sewed\n"
	.string "MILTANK DOLLS for me and the farm.\p"
	.string "She made an extra one. I told her\n"
	.string "about my audience in the BARN.\p"
	.string "So it's yours!$"

HoennSeek_Text_ChainWhitneyStep4After:
	.string "It's in your PC. Give it a soft\n"
	.string "spot, okay? On a cushion.\p"
	.string "Thanks for listening, {PLAYER}.\n"
	.string "Even to the crying part.$"

HoennSeek_Text_ChainWhitneyNoRoom:
	.string "Your PC's full of decorations?\n"
	.string "Make some room! I'll keep it safe\l"
	.string "until then.$"

HoennSeek_Text_CallWhitneyChain:
	.string "{PLAYER}! It's MAY.\p"
	.string "The POKéMON CENTER here plays\n"
	.string "JOHTO radio in the evenings.\p"
	.string "They replayed BUENA's show with the\n"
	.string "GOLDENROD GYM LEADER, WHITNEY!\p"
	.string "She cried on the air, and then she\n"
	.string "said your name! Something about her\l"
	.string "audience in a BARN?\p"
	.string "I want to meet her. Anyone who cries\n"
	.string "and keeps going is my kind\l"
	.string "of trainer!$"
