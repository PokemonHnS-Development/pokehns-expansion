@ Hoenn & Seek 2.3 P17: the S.S. TIDAL's weekend cruise between LILYCOVE and OLIVINE.
@ Design: src/hoenn_cruise.c. LILYCOVE's ferry attendant sells it (OLIVINE CRUISE in her
@ menu); OLIVINE's steward stands on the port's pier on weekends. Either way you WATCH
@ THE VOYAGE (shots of the ship sailing the route, played by HoennCruiseUpdate) or
@ RELAX ON BOARD (the S.S. TIDAL's corridor, cabins and lower deck; nap to arrive).
@ The friends aboard took the corridor's MR. BRINEY, PEEKO and SCOTT objects. Their flags stay
@ named here so gen_hoenn_ids.py keeps them, and no later Hoenn flag ID moves (BROCK keeps
@ LOCALID_SS_TIDAL_SCOTT for Emerald's unused Scott scene):
@ FLAG_HIDE_SS_TIDAL_CORRIDOR_MR_BRINEY, FLAG_HIDE_SS_TIDAL_CORRIDOR_SCOTT.

@ ---------------------------------------------------------------- LILYCOVE: the attendant's menu
HoennSeek_EventScript_LilycoveCruise::
	setflag FLAG_HOENN_HEARD_SS_TIDAL_CRUISE
	call HoennSeek_EventScript_CruiseNeedsTicket
	specialvar VAR_RESULT, HoennCruiseIsSailingDay
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CruiseNotToday
	message HoennSeek_Text_CruiseFromLilycove
	waitmessage
	call HoennSeek_EventScript_CruiseHowMenu
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_LilycoveCruiseWatch
	case 1, HoennSeek_EventScript_LilycoveCruiseRelax
	goto HoennSeek_EventScript_FerryCancel
	end

HoennSeek_EventScript_CruiseHowMenu::
	dynmultichoice 15, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_CruiseWatch, HoennSeek_Text_CruiseRelax, HoennSeek_Text_DestCancel
	return

@ No CRUISE TICKET: say where it comes from and end the talk.
HoennSeek_EventScript_CruiseNeedsTicket::
	checkitem ITEM_CRUISE_TICKET
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_CruiseHasTicket
	msgbox HoennSeek_Text_CruiseNoTicket, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CruiseHasTicket::
	return

@ ---------------------------------------------------------------- JUAN's CRUISE TICKET
@ Given with his BADGE (SootopolisCity_Gym_1F's defeat script), and at the top
@ of his after-battle talk to anyone who beat him before the cruise was added.
HoennSeek_EventScript_JuanCruiseTicket::
	msgbox HoennSeek_Text_JuanGiveTicket, MSGBOX_DEFAULT
	giveitem ITEM_CRUISE_TICKET
	msgbox HoennSeek_Text_JuanExplainTicket, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_JuanCruiseTicketLate::
	checkitem ITEM_CRUISE_TICKET
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_CruiseHasTicket
	msgbox HoennSeek_Text_JuanGiveTicketLate, MSGBOX_DEFAULT
	giveitem ITEM_CRUISE_TICKET
	msgbox HoennSeek_Text_JuanExplainTicket, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_CruiseNotToday::
	msgbox HoennSeek_Text_CruiseNotToday, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_LilycoveCruiseWatch::
	call LilycoveCity_Harbor_EventScript_BoardFerry
	setvar VAR_0x8004, HOENN_CRUISE_TO_OLIVINE
	special HoennCruiseBegin
	waitstate
	release
	end

HoennSeek_EventScript_LilycoveCruiseRelax::
	call LilycoveCity_Harbor_EventScript_BoardFerry
	setvar VAR_0x8004, HOENN_CRUISE_TO_OLIVINE
	special HoennCruiseBoard
	waitstate
	release
	end

@ ---------------------------------------------------------------- OLIVINE: the steward on the pier
HoennSeek_EventScript_CruiseOlivineSteward::
	lock
	faceplayer
	setflag FLAG_HOENN_HEARD_SS_TIDAL_CRUISE
	call HoennSeek_EventScript_CruiseNeedsTicket
	specialvar VAR_RESULT, HoennCruiseIsSailingDay
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_CruiseNotToday
	message HoennSeek_Text_CruiseFromOlivine
	waitmessage
	call HoennSeek_EventScript_CruiseHowMenu
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_OlivineCruiseWatch
	case 1, HoennSeek_EventScript_OlivineCruiseRelax
	msgbox HoennSeek_Text_CruiseStewardBye, MSGBOX_DEFAULT
	release
	end

@ Down off the pier onto the deck (the ship lies below the pier's east arm).
HoennSeek_EventScript_OlivineBoard::
	msgbox HoennSeek_Text_CruiseStewardBoard, MSGBOX_DEFAULT
	closemessage
HoennSeek_EventScript_OlivineBoardStep::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ge VAR_0x8009, 7, HoennSeek_EventScript_OlivineBoarded
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	goto HoennSeek_EventScript_OlivineBoardStep

HoennSeek_EventScript_OlivineBoarded::
	delay 20
	hideplayer
	return

HoennSeek_EventScript_OlivineCruiseWatch::
	call HoennSeek_EventScript_OlivineBoard
	delay 40
	applymovement LOCALID_HOENN_OLIVINE_SS_TIDAL, HoennSeek_Movement_CruiseLeaveOlivine
	waitmovement 0
	setvar VAR_0x8004, HOENN_CRUISE_TO_LILYCOVE
	special HoennCruiseBegin
	waitstate
	release
	end

HoennSeek_EventScript_OlivineCruiseRelax::
	call HoennSeek_EventScript_OlivineBoard
	setvar VAR_0x8004, HOENN_CRUISE_TO_LILYCOVE
	special HoennCruiseBoard
	waitstate
	release
	end

HoennSeek_Movement_CruiseLeaveOlivine:
	walk_slow_right
	walk_slow_right
	walk_right
	walk_right
	walk_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ ---------------------------------------------------------------- WATCH THE VOYAGE: one shot
@ Started by HoennCruiseUpdate once a shot's map is ready (you're hidden at its anchor).
HoennSeek_EventScript_CruiseShot::
	lockall
	special HoennCruiseShotSetup
	goto_if_eq VAR_0x8007, HOENN_CRUISE_SHOT_HARBOR, HoennSeek_EventScript_CruiseShotEnd
	delay 16
	special HoennCruiseSail
	waitstate
	goto_if_eq VAR_0x8007, HOENN_CRUISE_SHOT_ARRIVE, HoennSeek_EventScript_CruiseShotEnd
	delay 8
	special HoennCruiseNextShot
	waitstate
	releaseall
	end

HoennSeek_EventScript_CruiseShotEnd::
	delay 30
	special HoennCruiseArrive
	playse SE_DING_DONG
	waitse
	msgbox HoennSeek_Text_CruiseArrived, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- RELAX ON BOARD
HoennSeek_SSTidalCorridor_OnFrame:
	map_script_2 VAR_TEMP_1, 1, HoennSeek_EventScript_CruiseWelcome
	.2byte 0

HoennSeek_EventScript_SSTidalCorridorOnTransition::
	specialvar VAR_RESULT, HoennCruiseTripState
	goto_if_ne VAR_RESULT, 1, HoennSeek_EventScript_CruiseOnTransitionEnd
	goto_if_set FLAG_HOENN_CRUISE_ANNOUNCED, HoennSeek_EventScript_CruiseOnTransitionEnd
	setvar VAR_TEMP_1, 1
HoennSeek_EventScript_CruiseOnTransitionEnd::
	end

HoennSeek_EventScript_CruiseWelcome::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_HOENN_CRUISE_ANNOUNCED
	specialvar VAR_RESULT, HoennCruiseTripState
	playse SE_DING_DONG
	waitse
	msgbox HoennSeek_Text_CruiseWelcome, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_EventScript_CruiseExitSailor::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennCruiseTripState
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_CruiseStillAtSea
	msgbox HoennSeek_Text_CruiseDocked, MSGBOX_DEFAULT
	closemessage
	special HoennCruiseDisembark
	waitstate
	release
	end

HoennSeek_EventScript_CruiseStillAtSea::
	msgbox HoennSeek_Text_CruiseStillAtSea, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CruiseBed::
	lockall
	msgbox SSTidalRooms_Text_TakeRestOnBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	specialvar VAR_RESULT, HoennCruiseTripState
	goto_if_ne VAR_RESULT, 1, HoennSeek_EventScript_CruiseBedEnd
	special HoennCruiseNap
	specialvar VAR_RESULT, HoennCruiseTripState
	playse SE_DING_DONG
	waitse
	msgbox HoennSeek_Text_CruiseNapArrived, MSGBOX_DEFAULT
HoennSeek_EventScript_CruiseBedEnd::
	releaseall
	end

HoennSeek_EventScript_CruiseWelcomeCard::
	msgbox HoennSeek_Text_CruiseWelcomeCard, MSGBOX_SIGN
	end

HoennSeek_EventScript_CruiseDeckhand::
	msgbox HoennSeek_Text_CruiseDeckhand, MSGBOX_NPC
	end

@ The friend aboard this weekend: a word about the trip, then their usual talk (and battle).
HoennSeek_EventScript_CruiseBridgette::
	lock
	faceplayer
	msgbox HoennSeek_Text_CruiseBridgette, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FriendBridgette

HoennSeek_EventScript_CruiseAidan::
	lock
	faceplayer
	msgbox HoennSeek_Text_CruiseAidan, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FriendAidan

HoennSeek_EventScript_CruiseBrock::
	lock
	faceplayer
	msgbox HoennSeek_Text_CruiseBrock, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_FriendBrock

@ Passengers: each has heard about something elsewhere in the game.
HoennSeek_EventScript_CruisePassengerColton::
	msgbox HoennSeek_Text_CruiseColton, MSGBOX_NPC
	end

HoennSeek_EventScript_CruisePassengerMicah::
	msgbox HoennSeek_Text_CruiseMicah, MSGBOX_NPC
	end

HoennSeek_EventScript_CruisePassengerThomas::
	msgbox HoennSeek_Text_CruiseThomas, MSGBOX_NPC
	end

HoennSeek_EventScript_CruisePassengerJed::
	msgbox HoennSeek_Text_CruiseJed, MSGBOX_NPC
	end

HoennSeek_EventScript_CruisePassengerLea::
	msgbox HoennSeek_Text_CruiseLea, MSGBOX_NPC
	end

HoennSeek_EventScript_CruisePassengerGarret::
	msgbox HoennSeek_Text_CruiseGarret, MSGBOX_NPC
	end

HoennSeek_EventScript_CruisePassengerNaomi::
	msgbox HoennSeek_Text_CruiseNaomi, MSGBOX_NPC
	end

HoennSeek_EventScript_CruiseSailorPhillip::
	msgbox HoennSeek_Text_CruisePhillip, MSGBOX_NPC
	end

HoennSeek_EventScript_CruiseSailorLeonard::
	msgbox HoennSeek_Text_CruiseLeonard, MSGBOX_NPC
	end

HoennSeek_EventScript_CruiseMeowth::
	lock
	faceplayer
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_CruiseMeowth, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ ---------------------------------------------------------------- May's call
HoennSeek_EventScript_CallCruise::
	setflag FLAG_HOENN_CALL_CRUISE
	setflag FLAG_HOENN_HEARD_SS_TIDAL_CRUISE
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallCruise
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------- Texts
HoennSeek_Text_DestOlivineCruise:
	.string "OLIVINE CRUISE$"

HoennSeek_Text_CruiseWatch:
	.string "WATCH THE VOYAGE$"

HoennSeek_Text_CruiseRelax:
	.string "RELAX ON BOARD$"

@ Shared by LILYCOVE's attendant and OLIVINE's steward, so it names both ports
@ (full playtest, Dec 5: "to JOHTO" read wrong from OLIVINE's pier).
HoennSeek_Text_CruiseNoTicket:
	.string "The S.S. TIDAL's weekend cruise\n"
	.string "between LILYCOVE and OLIVINE is by\l"
	.string "CRUISE TICKET only.\p"
	.string "SOOTOPOLIS's GYM LEADER, JUAN,\n"
	.string "gives them to trainers who've beaten\l"
	.string "him. He and the captain are old friends.$"

HoennSeek_Text_JuanGiveTicket:
	.string "One thing more, my dear.\p"
	.string "The S.S. TIDAL's captain is an old\n"
	.string "friend. He keeps a few cabins on his\l"
	.string "weekend cruise to JOHTO for me.\p"
	.string "A trainer of your elegance should\n"
	.string "have one. Take this.$"

HoennSeek_Text_JuanGiveTicketLate:
	.string "JUAN: Ah, you've returned.\p"
	.string "The S.S. TIDAL's captain is an old\n"
	.string "friend. He keeps a few cabins on his\l"
	.string "weekend cruise to JOHTO for me.\p"
	.string "A trainer of your elegance should\n"
	.string "have one. Take this.$"

HoennSeek_Text_JuanExplainTicket:
	.string "Show that CRUISE TICKET at\n"
	.string "LILYCOVE's harbor on a SATURDAY or\l"
	.string "a SUNDAY, and the ship is yours.\p"
	.string "It sails to OLIVINE and back.\n"
	.string "Do enjoy the sea air.$"

HoennSeek_Text_CruiseNotToday:
	.string "The S.S. TIDAL's cruise between\n"
	.string "LILYCOVE and OLIVINE in JOHTO sails\l"
	.string "on weekends only.\p"
	.string "Please come back on a SATURDAY\n"
	.string "or a SUNDAY!$"

HoennSeek_Text_CruiseFromLilycove:
	.string "The weekend cruise to OLIVINE!\n"
	.string "How would you like to travel?$"

HoennSeek_Text_CruiseFromOlivine:
	.string "Welcome to the S.S. TIDAL's weekend\n"
	.string "cruise! We sail for LILYCOVE CITY.\p"
	.string "How would you like to travel?$"

HoennSeek_Text_CruiseStewardBoard:
	.string "Mind your step on the gangway.\n"
	.string "Bon voyage!$"

HoennSeek_Text_CruiseStewardBye:
	.string "We sail all weekend.\n"
	.string "Come aboard any time!$"

HoennSeek_Text_CruiseArrived:
	.string "The S.S. TIDAL has made port in\n"
	.string "{STR_VAR_1}.$"

HoennSeek_Text_CruiseWelcome:
	.string "Welcome aboard the S.S. TIDAL,\n"
	.string "bound for {STR_VAR_1}.\p"
	.string "Your cabin is the second one along\n"
	.string "the lower corridor. Have a nap,\l"
	.string "and we'll wake you when we dock!$"

HoennSeek_Text_CruiseStillAtSea:
	.string "We're still at sea, I'm afraid.\p"
	.string "Rest in your cabin, and we'll wake\n"
	.string "you when we make port.$"

HoennSeek_Text_CruiseDocked:
	.string "We've made port in {STR_VAR_1}.\n"
	.string "Thank you for sailing with us!$"

HoennSeek_Text_CruiseNapArrived:
	.string "Ding-dong!\p"
	.string "The S.S. TIDAL has made port in\n"
	.string "{STR_VAR_1}. Please see the sailor\l"
	.string "by the exit to go ashore.$"

HoennSeek_Text_CruiseWelcomeCard:
	.string "A card on the table…\p"
	.string "“Welcome aboard! The S.S. TIDAL\n"
	.string "sails between HOENN and JOHTO\l"
	.string "every SATURDAY and SUNDAY.\p"
	.string "The crew wishes you calm seas.”$"

HoennSeek_Text_CruiseDeckhand:
	.string "The old run between SLATEPORT and\n"
	.string "LILYCOVE was all fast currents.\p"
	.string "Now we take the TIDAL STRAIT out to\n"
	.string "JOHTO every weekend. Calmer water!\p"
	.string "Mind the lower deck, though.\n"
	.string "Something keeps nibbling the cargo.$"

HoennSeek_Text_CruiseBridgette:
	.string "{PLAYER}! Fancy meeting you here!\p"
	.string "My friends bailed on the cruise,\n"
	.string "so it's just me. JOHTO, fr fr.$"

HoennSeek_Text_CruiseAidan:
	.string "Hey, {PLAYER}! A whole weekend\n"
	.string "where I don't have to jump off\l"
	.string "anything. Weird, right?$"

HoennSeek_Text_CruiseBrock:
	.string "{PLAYER}! Laps around the deck,\n"
	.string "twenty so far. The sea air is\l"
	.string "great for training!$"

HoennSeek_Text_CruiseColton:
	.string "My mom calls whenever she buys\n"
	.string "me something. Last week it was\l"
	.string "fifteen SUPER POTIONS at once!\p"
	.string "Fifteen! Who needs fifteen?$"

HoennSeek_Text_CruiseMicah:
	.string "I never miss DAN's broadcasts on\n"
	.string "PLACES AND PEOPLE.\p"
	.string "He said ships have crossed this\n"
	.string "strait since before there were\l"
	.string "POKé BALLS. Imagine that!$"

HoennSeek_Text_CruiseThomas:
	.string "I'm a scholar of the RUINS OF ALPH.\p"
	.string "At night, letters glow on stones\n"
	.string "far from the ruins themselves.\p"
	.string "The UNOWN are trying to tell us\n"
	.string "something, I'm sure of it.$"

HoennSeek_Text_CruiseJed:
	.string "We came through the TIDAL STRAIT\n"
	.string "on our honeymoon, years ago.\p"
	.string "There was a whirlpool at the gate\n"
	.string "back then. It's calm now.$"

HoennSeek_Text_CruiseLea:
	.string "On a clear day you can see an atoll\n"
	.string "west of PACIFIDLOG.\p"
	.string "They say a huge WAILORD sleeps in\n"
	.string "the lagoon there!$"

HoennSeek_Text_CruiseGarret:
	.string "A lady in CHERRYGROVE sorted my\n"
	.string "PC boxes by type. Every one!\p"
	.string "I can't find anything now…\n"
	.string "but it looks very nice.$"

HoennSeek_Text_CruiseNaomi:
	.string "A medium in SAFFRON moved my\n"
	.string "POKéMON's strength from one stat\l"
	.string "to another, without numbers!\p"
	.string "And her twin does the same in\n"
	.string "MOSSDEEP. Spooky, isn't it?$"

HoennSeek_Text_CruisePhillip:
	.string "OLIVINE's lighthouse is in view on\n"
	.string "a clear night.\p"
	.string "Someone brought a lost AMPHAROS\n"
	.string "home there on its own back!$"

HoennSeek_Text_CruiseLeonard:
	.string "I've worked this ship since it\n"
	.string "sailed for SLATEPORT.\p"
	.string "Weekends to JOHTO suit me fine.\n"
	.string "The rest of the week, I fish!$"

HoennSeek_Text_CruiseMeowth:
	.string "MEOWTH: Meowth, meowth!\p"
	.string "It's been nibbling the cargo.\n"
	.string "A stowaway from OLIVINE, maybe?$"

HoennSeek_Text_CallCruise:
	.string "Hi, {PLAYER}! Guess what? The S.S.\n"
	.string "TIDAL sails to JOHTO now!\p"
	.string "Every weekend it goes from LILYCOVE\n"
	.string "to OLIVINE and back. My mom saw the\l"
	.string "posters at the harbor.\p"
	.string "You need a CRUISE TICKET from JUAN,\n"
	.string "the SOOTOPOLIS GYM LEADER, though.\p"
	.string "Then you can watch it sail, or nap\n"
	.string "in a cabin. I'd nap, honestly!$"
