@ Hoenn & Seek 2.3 P2a: secret bases start in GOLDENROD.
@
@ A CAMPER outside the GOLDENROD DEPT. STORE gives TM43 SECRET POWER and is
@ the one who explains bases (trees with a knot hole, rock walls with a square
@ recess in Johto and Kanto; vines and small dents in Hoenn). Everyone after
@ him only mentions them:
@ - ROUTE 111's SECRET POWER man (Emerald's) gives his short line instead of
@   his long explanation once you already have the TM (from here or from LAKE
@   OF RAGE), then leaves as he always did.
@ - ETHAN or LYRA call when your base is in Johto or Kanto (call 115,
@   src/hoenn_2_1_lane_a.c); Brendan's call stays for Hoenn bases.

@ ---- The GOLDENROD camper --------------------------------------------------

HoennSeek_EventScript_GoldenrodBaseCamper::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MET_BASE_CAMPER, HoennSeek_EventScript_BaseCamperAgain
	checkitem ITEM_TM_SECRET_POWER
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_BaseCamperHasTM
	msgbox HoennSeek_Text_BaseCamperIntro, MSGBOX_DEFAULT
	giveitem ITEM_TM_SECRET_POWER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BaseCamperNoRoom
	goto HoennSeek_EventScript_BaseCamperExplain

HoennSeek_EventScript_BaseCamperHasTM::
	msgbox HoennSeek_Text_BaseCamperHasTM, MSGBOX_DEFAULT
HoennSeek_EventScript_BaseCamperExplain::
	setflag FLAG_HOENN_MET_BASE_CAMPER
	msgbox HoennSeek_Text_BaseCamperExplain, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaseCamperNoRoom::
	msgbox HoennSeek_Text_BaseCamperNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaseCamperAgain::
	special CheckPlayerHasSecretBase
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_BaseCamperHasBase
	msgbox HoennSeek_Text_BaseCamperNoBaseYet, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_BaseCamperHasBase::
	msgbox HoennSeek_Text_BaseCamperHasBase, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_BaseCamperIntro:
	.string "Camping? Sure, but not in a tent.\n"
	.string "I've got a SECRET BASE!\p"
	.string "One move opens a hidden room in an\n"
	.string "old tree or a rock wall. Inside,\l"
	.string "there's space for DOLLS, cushions,\l"
	.string "anything you like.\p"
	.string "Here, this TM is the move. Make a\n"
	.string "base of your own!$"

HoennSeek_Text_BaseCamperHasTM:
	.string "Hey, that's SECRET POWER in your\n"
	.string "bag! Then you're one step away\l"
	.string "from a SECRET BASE of your own!$"

HoennSeek_Text_BaseCamperExplain:
	.string "Look for an old tree with a dark\n"
	.string "knot hole, or a rock wall with a\l"
	.string "square recess in it.\p"
	.string "Stand in front of it, use SECRET\n"
	.string "POWER and walk right in.\p"
	.string "I've found them in ILEX FOREST and\n"
	.string "on ROUTE 45. In KANTO, try VIRIDIAN\l"
	.string "FOREST and MT. MOON.\p"
	.string "In HOENN, they say trees drop vines\n"
	.string "and rock walls have small dents.\p"
	.string "The DEPT. STORE here sells DOLLS\n"
	.string "and cushions. Make it cozy!$"

HoennSeek_Text_BaseCamperNoRoom:
	.string "Oh, your bag's full. Make some room\n"
	.string "and come back, okay?$"

HoennSeek_Text_BaseCamperNoBaseYet:
	.string "Found a spot yet? A knot hole in a\n"
	.string "tree, or a square recess in rock.\l"
	.string "That's where SECRET POWER works.$"

HoennSeek_Text_BaseCamperHasBase:
	.string "How's your SECRET BASE coming\n"
	.string "along? Mine has three cushions and\l"
	.string "a DOLL by the door now.$"

@ ---- ROUTE 111's SECRET POWER man -------------------------------------------
@ map.json swap. Without the TM he runs Emerald's script whole; with it he only
@ says he's off to find a spot, then does what Emerald's script does after the
@ gift (the received flag, the Slateport TM salesman, his walk away).

HoennSeek_EventScript_Route111SecretPowerMan::
	checkitem ITEM_TM_SECRET_POWER
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_SecretPowerMan
	lock
	faceplayer
	msgbox HoennSeek_Text_Route111ManHasTM, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_RECEIVED_SECRET_POWER
	clearflag FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN
	call_if_eq VAR_FACING, DIR_WEST, Route111_EventScript_SecretPowerManExit
	call_if_eq VAR_FACING, DIR_EAST, Route111_EventScript_SecretPowerManExit
	call_if_eq VAR_FACING, DIR_NORTH, Route111_EventScript_SecretPowerManExitNorth
	removeobject VAR_LAST_TALKED
	release
	end

HoennSeek_Text_Route111ManHasTM:
	.string "You know SECRET POWER too? Then you\n"
	.string "know what I'm looking for!\p"
	.string "HOENN's trees drop vines and its\n"
	.string "rock walls have small dents. I'm\l"
	.string "off to find the best one. Bye!$"

@ ---- ETHAN or LYRA's base call (115) ----------------------------------------

HoennSeek_EventScript_CallNeighborBase::
	setflag FLAG_HOENN_CALL_NEIGHBOR_BASE
	setflag FLAG_HOENN_CALL_JK_BASE
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallNeighborBase
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_CallNeighborBase:
	.string "Hi, it's me! Guess what I found on\n"
	.string "my fieldwork today?\p"
	.string "A SECRET BASE with your name on the\n"
	.string "door! I didn't go in, promise.\p"
	.string "PROF. ELM wants to know what\n"
	.string "POKéMON live near it. Keep an eye\l"
	.string "out for me, okay?$"
