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

@ ---------------------------------------------------------------- 2.3 P9b: MORTY's weekend chain
@ Four weekends: the DANCE THEATER (the KIMONO GIRLS danced a new story, a ghost
@ left waiting in the BURNED TOWER, and he can't read its end), the BURNED TOWER
@ 1F (by the big hole: the GASTLY the monks fed, still waiting; a SPELL TAG), the
@ dance teacher's house (he learns the steps and the ending changes: a trainer
@ comes back to listen; a REAPER CLOTH), the THEATER again (the new dance; a
@ GENGAR DOLL). Same pattern as WHITNEY's above.

HoennSeek_EventScript_ChainSpot_MORTY::
	goto_if_ge VAR_HOENN_CHAIN_MORTY, HOENN_CHAIN_DONE, HoennSeek_EventScript_ChainMortyPool
	setvar VAR_0x8004, HOENN_CHAIN_MORTY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMortySpotWait
	goto_if_eq VAR_HOENN_CHAIN_MORTY, 0, HoennSeek_EventScript_ChainMortyStep1
	goto_if_eq VAR_HOENN_CHAIN_MORTY, 3, HoennSeek_EventScript_ChainMortyStep4
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainMortyPool:
	callnative HoennSeek_ChainPoolLine
	.2byte HOENN_CHAIN_MORTY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMortyReturn
	callstd MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ChainMortyReturn:
	return

HoennSeek_EventScript_ChainMortySpotWait:
	goto_if_ne VAR_HOENN_CHAIN_MORTY, 1, HoennSeek_EventScript_ChainMortyFalse
	msgbox HoennSeek_Text_ChainMortyWaitTower, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainMortyFalse:
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainMortyStep1:
	msgbox HoennSeek_Text_ChainMortyStep1, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_MORTY
	special HoennChainStepDone
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainMortyStep4:
	msgbox HoennSeek_Text_ChainMortyStep4, MSGBOX_DEFAULT
	givedecoration DECOR_GENGAR_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMortyNoRoom
	setvar VAR_0x8004, HOENN_CHAIN_MORTY
	special HoennChainStepDone
	msgbox HoennSeek_Text_ChainMortyStep4After, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainMortyNoRoom:
	msgbox HoennSeek_Text_ChainMortyNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ The BURNED TOWER 1F, at the edge of the big hole (12,19): step 2, then the rest of that weekend.
HoennSeek_EventScript_ChainMortyTower::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_MORTY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMortyTowerAfter
	msgbox HoennSeek_Text_ChainMortyTower1, MSGBOX_DEFAULT
	giveitem ITEM_SPELL_TAG
	msgbox HoennSeek_Text_ChainMortyTower2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_MORTY
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainMortyTowerAfter:
	msgbox HoennSeek_Text_ChainMortyWaitDance, MSGBOX_DEFAULT
	release
	end

@ The dance teacher's house (EcruteakCity_DanceTeacher_hoenn, 5,4, between the two
@ students; its object is in buildings.json): step 3, then the rest of that weekend.
HoennSeek_EventScript_ChainMortyDance::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_MORTY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMortyDanceAfter
	msgbox HoennSeek_Text_ChainMortyDance1, MSGBOX_DEFAULT
	giveitem ITEM_REAPER_CLOTH
	msgbox HoennSeek_Text_ChainMortyDance2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_MORTY
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainMortyDanceAfter:
	msgbox HoennSeek_Text_ChainMortyWaitTheater, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CallMortyChain::
	setflag FLAG_HOENN_CALL_MORTY_CHAIN
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallMortyChain
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_ChainMortyStep1:
	.string "{PLAYER}... You came on the right day.\p"
	.string "The KIMONO GIRLS danced something\n"
	.string "new this morning. A story about\l"
	.string "the BURNED TOWER.\p"
	.string "A ghost that stayed behind when\n"
	.string "the fire went out.\p"
	.string "I watched it three times, and I\n"
	.string "still can't read how it ends.\p"
	.string "I want to stand where it happened.\n"
	.string "Next weekend, at the BURNED TOWER.\l"
	.string "Will you come?$"

HoennSeek_Text_ChainMortyWaitTower:
	.string "Next weekend, the BURNED TOWER.\n"
	.string "Come quietly. It's listening.$"

HoennSeek_Text_ChainMortyTower1:
	.string "You came. Stand still a moment.\p"
	.string "...Do you feel that? Cold, right\n"
	.string "here, by the edge.\p"
	.string "A GASTLY lived in this tower before\n"
	.string "the fire. The monks fed it\l"
	.string "every evening.\p"
	.string "When the tower burned, the monks\n"
	.string "left. The GASTLY didn't.\p"
	.string "The dance ends with it still\n"
	.string "waiting. That's why I couldn't\l"
	.string "read it. There's nothing after.\p"
	.string "Here. Ghosts like to have something\n"
	.string "to hold on to.$"

HoennSeek_Text_ChainMortyTower2:
	.string "The KIMONO GIRLS' teacher lives\n"
	.string "here in ECRUTEAK.\p"
	.string "Next weekend I'm going to learn the\n"
	.string "dance from her. All of it.\p"
	.string "Come and watch me trip over\n"
	.string "my own feet.$"

HoennSeek_Text_ChainMortyWaitDance:
	.string "Next weekend, the dance teacher's\n"
	.string "house. Try not to laugh.$"

HoennSeek_Text_ChainMortyDance1:
	.string "Don't laugh. ...All right, you can\n"
	.string "laugh a little.\p"
	.string "I can see the future, and I still\n"
	.string "can't see my own feet.\p"
	.string "I asked her if a dance can get a\n"
	.string "new ending. She said that's what\l"
	.string "dances are for.\p"
	.string "So now someone comes back to the\n"
	.string "tower. Not the monks. A trainer,\l"
	.string "who stops to listen.\p"
	.string "You, I think.\p"
	.string "She says GHOST POKéMON keep this\n"
	.string "for the ones they wait for.$"

HoennSeek_Text_ChainMortyDance2:
	.string "Next weekend the KIMONO GIRLS dance\n"
	.string "it at the THEATER. Come and see.\p"
	.string "I'll be in the back row.\n"
	.string "Not dancing.$"

HoennSeek_Text_ChainMortyWaitTheater:
	.string "Next weekend, the THEATER. The\n"
	.string "back row is mine.$"

HoennSeek_Text_ChainMortyStep4:
	.string "{PLAYER}. They danced it.\p"
	.string "At the end, the ghost hears someone\n"
	.string "at the door, and it turns around.\l"
	.string "That's how it ends now.\p"
	.string "I went to the tower this morning.\n"
	.string "It was warm by the edge.\p"
	.string "Maybe it heard.\p"
	.string "The teacher made this. She said you\n"
	.string "were in the story, so it's yours.$"

HoennSeek_Text_ChainMortyStep4After:
	.string "It's in your PC. A GENGAR, smiling.\n"
	.string "Mine never smiles like that.\p"
	.string "Thank you for listening, {PLAYER}.\n"
	.string "Most people only look.$"

HoennSeek_Text_ChainMortyNoRoom:
	.string "Your PC is full of decorations.\n"
	.string "Make some room. I'll keep it for\l"
	.string "you until then.$"

HoennSeek_Text_CallMortyChain:
	.string "{PLAYER}! It's BRENDAN.\p"
	.string "Some KIMONO GIRLS are touring\n"
	.string "KANTO. They danced a new story in\l"
	.string "CELADON last night.\p"
	.string "A ghost waiting in a burned tower,\n"
	.string "and a trainer who comes back to\l"
	.string "listen to it.\p"
	.string "They said the trainer is real.\n"
	.string "They said it's you!\p"
	.string "MORTY from ECRUTEAK helped them\n"
	.string "write it. ...Wait, are you smiling?\l"
	.string "I can hear you smiling!$"

@ ---------------------------------------------------------------- 2.3 P9c: SABRINA's weekend chain
@ Four weekends: the SOUL HOUSE (among the spirits she hears a thought of her own
@ from long ago: her first ABRA, which teleported away when her power frightened
@ it), LAVENDER's RADIO TOWER 1F (built on the old POKéMON TOWER; the director
@ kept its ledger: a lost ABRA handed to a girl who rode the MAGNET TRAIN to
@ GOLDENROD; a TWISTED SPOON), SAFFRON's train station, where the girl boarded
@ (she could look ahead and see where it is now, and won't: the attendant sends a
@ letter on the next train; an ODD INCENSE), the SOUL HOUSE again (the reply came: an old ALAKAZAM, happy; an
@ ABRA DOLL). Same pattern as WHITNEY's above.

HoennSeek_EventScript_ChainSpot_SABRINA::
	goto_if_ge VAR_HOENN_CHAIN_SABRINA, HOENN_CHAIN_DONE, HoennSeek_EventScript_ChainSabrinaPool
	setvar VAR_0x8004, HOENN_CHAIN_SABRINA
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainSabrinaSpotWait
	goto_if_eq VAR_HOENN_CHAIN_SABRINA, 0, HoennSeek_EventScript_ChainSabrinaStep1
	goto_if_eq VAR_HOENN_CHAIN_SABRINA, 3, HoennSeek_EventScript_ChainSabrinaStep4
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainSabrinaPool:
	callnative HoennSeek_ChainPoolLine
	.2byte HOENN_CHAIN_SABRINA
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainSabrinaReturn
	callstd MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ChainSabrinaReturn:
	return

HoennSeek_EventScript_ChainSabrinaSpotWait:
	goto_if_ne VAR_HOENN_CHAIN_SABRINA, 1, HoennSeek_EventScript_ChainSabrinaFalse
	msgbox HoennSeek_Text_ChainSabrinaWaitRadio, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainSabrinaFalse:
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainSabrinaStep1:
	msgbox HoennSeek_Text_ChainSabrinaStep1, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_SABRINA
	special HoennChainStepDone
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainSabrinaStep4:
	msgbox HoennSeek_Text_ChainSabrinaStep4, MSGBOX_DEFAULT
	givedecoration DECOR_ABRA_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainSabrinaNoRoom
	setvar VAR_0x8004, HOENN_CHAIN_SABRINA
	special HoennChainStepDone
	msgbox HoennSeek_Text_ChainSabrinaStep4After, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainSabrinaNoRoom:
	msgbox HoennSeek_Text_ChainSabrinaNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ LAVENDER's RADIO TOWER 1F, beside the director (14,3): step 2, then the rest of that weekend.
HoennSeek_EventScript_ChainSabrinaRadio::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_SABRINA
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainSabrinaRadioAfter
	msgbox HoennSeek_Text_ChainSabrinaRadio1, MSGBOX_DEFAULT
	giveitem ITEM_TWISTED_SPOON
	msgbox HoennSeek_Text_ChainSabrinaRadio2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_SABRINA
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainSabrinaRadioAfter:
	msgbox HoennSeek_Text_ChainSabrinaWaitStation, MSGBOX_DEFAULT
	release
	end

@ SAFFRON's MAGNET TRAIN station, in the lobby (142,22): step 3, then the rest of that weekend.
HoennSeek_EventScript_ChainSabrinaStation::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_SABRINA
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainSabrinaStationAfter
	msgbox HoennSeek_Text_ChainSabrinaStation1, MSGBOX_DEFAULT
	giveitem ITEM_ODD_INCENSE
	msgbox HoennSeek_Text_ChainSabrinaStation2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_SABRINA
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainSabrinaStationAfter:
	msgbox HoennSeek_Text_ChainSabrinaWaitSoul, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CallSabrinaChain::
	setflag FLAG_HOENN_CALL_SABRINA_CHAIN
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallSabrinaChain
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_ChainSabrinaStep1:
	.string "{PLAYER}. Sit with me a moment.\p"
	.string "The spirits here speak softly. Today\n"
	.string "one of the voices was mine.\p"
	.string "A thought I had as a little girl.\n"
	.string "I must have left it here.\p"
	.string "I had an ABRA then. My power was\n"
	.string "loud, and I couldn't quiet it.\p"
	.string "One night it was too much. My ABRA\n"
	.string "teleported away and never came back.\p"
	.string "There was an old tower in LAVENDER\n"
	.string "back then, where lost POKéMON went.\p"
	.string "The RADIO TOWER stands there now.\n"
	.string "Meet me there next weekend.$"

HoennSeek_Text_ChainSabrinaWaitRadio:
	.string "Next weekend, LAVENDER's RADIO\n"
	.string "TOWER. I'll be early. I always am.$"

HoennSeek_Text_ChainSabrinaRadio1:
	.string "You came. The director kept the old\n"
	.string "tower's ledger. He let me read it.\p"
	.string "Twenty years ago, a lost ABRA was\n"
	.string "found asleep on the top floor.\p"
	.string "The caretaker gave it to a girl\n"
	.string "who took the MAGNET TRAIN from\l"
	.string "SAFFRON, home to GOLDENROD.\p"
	.string "It must be mine. It must be.\p"
	.string "This was in the ledger, pressed\n"
	.string "between the pages. Take it.$"

HoennSeek_Text_ChainSabrinaRadio2:
	.string "Next weekend, SAFFRON's train\n"
	.string "station. Where she got on.\p"
	.string "I walk past it every day. I've\n"
	.string "never once gone inside.$"

HoennSeek_Text_ChainSabrinaWaitStation:
	.string "Next weekend, SAFFRON's train\n"
	.string "station. I'll be there early.$"

HoennSeek_Text_ChainSabrinaStation1:
	.string "{PLAYER}. I've been sitting here\n"
	.string "since the first train.\p"
	.string "If I close my eyes, I could see\n"
	.string "where that ABRA is right now.\p"
	.string "I haven't. I won't.\p"
	.string "Some things should be found, not\n"
	.string "foreseen. I want to be surprised\l"
	.string "by this one.\p"
	.string "So I wrote a letter instead. It\n"
	.string "goes on the next train, to the\l"
	.string "station master in GOLDENROD.\p"
	.string "He knows every family that rode\n"
	.string "the train back then.\p"
	.string "This is for you, for coming along.$"

HoennSeek_Text_ChainSabrinaStation2:
	.string "Next weekend I'll be at the SOUL\n"
	.string "HOUSE again, waiting for a reply.\p"
	.string "It's strange. I don't know if one\n"
	.string "will come. I like not knowing.$"

HoennSeek_Text_ChainSabrinaWaitSoul:
	.string "Next weekend, the SOUL HOUSE.\n"
	.string "Whatever the letter says.$"

HoennSeek_Text_ChainSabrinaStep4:
	.string "{PLAYER}. It came.\n"
	.string "A reply, all the way from GOLDENROD.\p"
	.string "The girl from the train is grown\n"
	.string "now, with children of her own.\p"
	.string "Her ALAKAZAM is old and happy. It\n"
	.string "bends the breakfast spoons every\l"
	.string "morning, and the children laugh.\p"
	.string "It came to them as an ABRA from\n"
	.string "LAVENDER. It never left her side.\p"
	.string "...It was too loud with me. It\n"
	.string "found somewhere quiet. Good.\p"
	.string "She sent this with the letter.\n"
	.string "I want you to have it.$"

HoennSeek_Text_ChainSabrinaStep4After:
	.string "It's in your PC. An ABRA, asleep.\n"
	.string "Mine was always asleep too.\p"
	.string "Thank you, {PLAYER}. I didn't\n"
	.string "see this ending. I'm glad.$"

HoennSeek_Text_ChainSabrinaNoRoom:
	.string "Your PC is full of decorations.\n"
	.string "Make some room. I already know\l"
	.string "you'll come back for it.$"

HoennSeek_Text_CallSabrinaChain:
	.string "{PLAYER}! It's MAY.\p"
	.string "The station master in GOLDENROD\n"
	.string "told me the sweetest story!\p"
	.string "SABRINA, the SAFFRON GYM LEADER,\n"
	.string "sent a letter to find her first\l"
	.string "ABRA. And she found it!\p"
	.string "It's an old ALAKAZAM now, with a\n"
	.string "family that loves it.\p"
	.string "He said a trainer went with her\n"
	.string "every weekend. ...That's you,\l"
	.string "isn't it? I knew it!$"

@ ---------------------------------------------------------------- 2.3 P9d: JUAN's weekend chain
@ Four weekends: the CONTEST LOBBY (WALLACE, his student, has never seen him in a
@ CONTEST, and he wants to enter one, once), the LILYCOVE MUSEUM 2F (the CONTEST
@ paintings: beauty that changes, like a FEEBAS; a PRISM SCALE), SOOTOPOLIS's GYM
@ island (a rehearsal over the water with his LUVDISC; his first partner's DRAGON
@ SCALE), the LOBBY again (he performed; WALLACE stood up in the front row; a
@ LUVDISC DOLL). Same pattern as WHITNEY's above.

HoennSeek_EventScript_ChainSpot_JUAN::
	goto_if_ge VAR_HOENN_CHAIN_JUAN, HOENN_CHAIN_DONE, HoennSeek_EventScript_ChainJuanPool
	setvar VAR_0x8004, HOENN_CHAIN_JUAN
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainJuanSpotWait
	goto_if_eq VAR_HOENN_CHAIN_JUAN, 0, HoennSeek_EventScript_ChainJuanStep1
	goto_if_eq VAR_HOENN_CHAIN_JUAN, 3, HoennSeek_EventScript_ChainJuanStep4
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainJuanPool:
	callnative HoennSeek_ChainPoolLine
	.2byte HOENN_CHAIN_JUAN
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainJuanReturn
	callstd MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ChainJuanReturn:
	return

HoennSeek_EventScript_ChainJuanSpotWait:
	goto_if_ne VAR_HOENN_CHAIN_JUAN, 1, HoennSeek_EventScript_ChainJuanFalse
	msgbox HoennSeek_Text_ChainJuanWaitMuseum, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainJuanFalse:
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainJuanStep1:
	msgbox HoennSeek_Text_ChainJuanStep1, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_JUAN
	special HoennChainStepDone
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainJuanStep4:
	msgbox HoennSeek_Text_ChainJuanStep4, MSGBOX_DEFAULT
	givedecoration DECOR_LUVDISC_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainJuanNoRoom
	setvar VAR_0x8004, HOENN_CHAIN_JUAN
	special HoennChainStepDone
	msgbox HoennSeek_Text_ChainJuanStep4After, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainJuanNoRoom:
	msgbox HoennSeek_Text_ChainJuanNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ The LILYCOVE MUSEUM 2F, in front of a painting (18,8): step 2, then the rest of that weekend.
HoennSeek_EventScript_ChainJuanMuseum::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_JUAN
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainJuanMuseumAfter
	msgbox HoennSeek_Text_ChainJuanMuseum1, MSGBOX_DEFAULT
	giveitem ITEM_PRISM_SCALE
	msgbox HoennSeek_Text_ChainJuanMuseum2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_JUAN
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainJuanMuseumAfter:
	msgbox HoennSeek_Text_ChainJuanWaitIsland, MSGBOX_DEFAULT
	release
	end

@ SOOTOPOLIS's GYM island, at the water's edge (29,36): step 3, then the rest of that weekend.
HoennSeek_EventScript_ChainJuanIsland::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_JUAN
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainJuanIslandAfter
	msgbox HoennSeek_Text_ChainJuanIsland1, MSGBOX_DEFAULT
	giveitem ITEM_DRAGON_SCALE
	msgbox HoennSeek_Text_ChainJuanIsland2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_JUAN
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainJuanIslandAfter:
	msgbox HoennSeek_Text_ChainJuanWaitLobby, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CallJuanChain::
	setflag FLAG_HOENN_CALL_JUAN_CHAIN
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallJuanChain
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_ChainJuanStep1:
	.string "Ah, {PLAYER}. May I tell you\n"
	.string "a small secret?\p"
	.string "I taught WALLACE everything he\n"
	.string "knows about beauty in battle.\p"
	.string "And in all these years, he has\n"
	.string "never once seen me in a CONTEST.\p"
	.string "I would like to enter one. Just\n"
	.string "once, before I retire.\p"
	.string "But I need a new appeal. Something\n"
	.string "he has never seen.\p"
	.string "Meet me at the MUSEUM upstairs next\n"
	.string "weekend. I'll be looking for ideas.$"

HoennSeek_Text_ChainJuanWaitMuseum:
	.string "Next weekend, the LILYCOVE MUSEUM,\n"
	.string "upstairs. Bring a good eye.$"

HoennSeek_Text_ChainJuanMuseum1:
	.string "Look at this painting, {PLAYER}.\n"
	.string "A trainer's POKéMON, mid-appeal.\p"
	.string "It isn't the prettiest one here.\n"
	.string "But it's the one I keep coming\l"
	.string "back to.\p"
	.string "It's changing. You can see it in\n"
	.string "the brushstrokes. Becoming more.\p"
	.string "Beauty isn't something you have.\n"
	.string "It's something you become.\p"
	.string "Like a FEEBAS. Take this. WALLACE\n"
	.string "gave it to me long ago.$"

HoennSeek_Text_ChainJuanMuseum2:
	.string "I know my appeal now. I'll rehearse\n"
	.string "it next weekend in SOOTOPOLIS, on\l"
	.string "the island by my GYM.\p"
	.string "The water there is the best stage\n"
	.string "in HOENN. Come and see.$"

HoennSeek_Text_ChainJuanWaitIsland:
	.string "Next weekend, SOOTOPOLIS. The GYM\n"
	.string "island. Come by water.$"

HoennSeek_Text_ChainJuanIsland1:
	.string "You came by water. Good. That's\n"
	.string "the only proper way to arrive.\p"
	.string "Watch my LUVDISC. ...It circles,\n"
	.string "and circles, and leaps.\p"
	.string "Each circle is a little wider.\n"
	.string "That's the whole appeal: becoming.\p"
	.string "My first partner was a HORSEA from\n"
	.string "this lake. It became my KINGDRA.\p"
	.string "This is its old scale. You should\n"
	.string "have it, for being my audience.$"

HoennSeek_Text_ChainJuanIsland2:
	.string "The CONTEST is next weekend, in\n"
	.string "LILYCOVE. I sent WALLACE a ticket.\p"
	.string "He doesn't know it's me performing.\n"
	.string "I'd like to keep it that way.$"

HoennSeek_Text_ChainJuanWaitLobby:
	.string "Next weekend, LILYCOVE's CONTEST\n"
	.string "HALL. Sit somewhere you can see.$"

HoennSeek_Text_ChainJuanStep4:
	.string "{PLAYER}! You missed nothing.\n"
	.string "...No, you missed everything.\p"
	.string "WALLACE was in the front row. When\n"
	.string "he saw me come out, he laughed.\p"
	.string "Then my LUVDISC began to circle,\n"
	.string "and he stopped laughing.\p"
	.string "When it leapt, he stood up. The\n"
	.string "whole hall stood up after him.\p"
	.string "I didn't win, you know. A little\n"
	.string "girl's SKITTY won. Quite right.\p"
	.string "The hall gave me this anyway. I\n"
	.string "think it should go to my audience.$"

HoennSeek_Text_ChainJuanStep4After:
	.string "It's in your PC. A LUVDISC,\n"
	.string "mid-leap. Look after it.\p"
	.string "Thank you, {PLAYER}. An old man\n"
	.string "got to show his student\l"
	.string "one more thing.$"

HoennSeek_Text_ChainJuanNoRoom:
	.string "Your PC is full of decorations.\n"
	.string "Make some room. A LUVDISC can wait.\l"
	.string "It's very patient.$"

HoennSeek_Text_CallJuanChain:
	.string "{PLAYER}! It's MAY.\p"
	.string "I was at the LILYCOVE CONTEST last\n"
	.string "night. Guess who performed?\p"
	.string "JUAN! The SOOTOPOLIS GYM LEADER!\n"
	.string "His LUVDISC did this leap, and\l"
	.string "WALLACE stood up in the front row.\p"
	.string "Everybody stood up. I cried a\n"
	.string "little. Okay, a lot.\p"
	.string "Afterwards JUAN said a young\n"
	.string "trainer helped him get ready.\l"
	.string "I knew it was you!$"
