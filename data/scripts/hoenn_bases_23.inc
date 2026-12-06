@ Hoenn & Seek 2.3 P2a: secret bases start in ILEX FOREST.
@
@ ETHAN or LYRA meet you on the way through ILEX FOREST to GOLDENROD (after
@ the second BADGE, once you have their number), give you TM43 SECRET POWER
@ and show you the base tree there (Brock, Dec 3; it replaced their phone
@ call about your base). Everyone after them only adds to it:
@ - A CAMPER outside the GOLDENROD DEPT. STORE explains where spots are and
@   what the DEPT. STORE sells. He gives TM43 only if you don't have it (you
@   skipped the scene, or had no room).
@ - ROUTE 111's SECRET POWER man (Emerald's) gives his short line instead of
@   his long explanation once you already have the TM, then leaves as he
@   always did.
@ - Brendan's calls stay: one for a Johto/Kanto base, one for a Hoenn base.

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
	.string "Almost every route has one, and\n"
	.string "so do caves like UNION CAVE and\l"
	.string "DARK CAVE. KANTO's full of them\l"
	.string "too, even VICTORY ROAD!\p"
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

@ ---- ETHAN or LYRA's SECRET POWER lesson in ILEX FOREST ---------------------
@ 2.2.1 (Brock's v2.2 playtest): the trigger was (25,26), south of the pond,
@ and the walk to the tree crossed the water and skipped the forest's east
@ loop, so you had to walk back. Now it's row 14 at x 33-35, the gap every
@ way north to GOLDENROD crosses a step from the tree. You're moved to
@ (35,14); they come along row 16 from (26,16), lead you round to the base
@ tree (entrance (36,15), used from (36,16)), open it with their MARILL's SECRET POWER
@ (special HoennToggleBaseEntranceAt), give you TM43, close it again and go.
@ Skipped if you already have a base (you know how they work).

HoennSeek_EventScript_IlexBaseLessonArm::
	setflag FLAG_HOENN_HIDE_NEIGHBOR_TOWN
	call HoennSeek_EventScript_NeighborSetGfx
	goto_if_set FLAG_HOENN_NEIGHBOR_BASE_SCENE, HoennSeek_EventScript_IlexBaseLessonArmEnd
	goto_if_unset FLAG_BADGE02_GET, HoennSeek_EventScript_IlexBaseLessonArmEnd
	goto_if_set FLAG_HOENN_NEIGHBOR_PHONE_ETHAN, HoennSeek_EventScript_IlexBaseLessonArmBase
	goto_if_set FLAG_HOENN_NEIGHBOR_PHONE_LYRA, HoennSeek_EventScript_IlexBaseLessonArmBase
	return
HoennSeek_EventScript_IlexBaseLessonArmBase:
	special CheckPlayerHasSecretBase
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_IlexBaseLessonArmEnd
	setvar VAR_TEMP_2, 1
HoennSeek_EventScript_IlexBaseLessonArmEnd:
	return

HoennSeek_EventScript_IlexBaseLesson::
	lockall
	setvar VAR_TEMP_2, 0
	setflag FLAG_HOENN_NEIGHBOR_BASE_SCENE
	call HoennSeek_EventScript_NeighborSpeaker
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 33, HoennSeek_EventScript_IlexPlayerFrom33
	call_if_eq VAR_0x8004, 34, HoennSeek_EventScript_IlexPlayerFrom34
	clearflag FLAG_HOENN_HIDE_NEIGHBOR_TOWN
	addobject LOCALID_HOENN_ILEX_NEIGHBOR
	applymovement LOCALID_HOENN_ILEX_NEIGHBOR, HoennSeek_Movement_IlexNeighborArrive
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox HoennSeek_Text_IlexNeighborHello, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_ILEX_NEIGHBOR, HoennSeek_Movement_IlexNeighborToTree
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_IlexPlayerToTree
	waitmovement LOCALID_HOENN_ILEX_NEIGHBOR
	waitmovement OBJ_EVENT_ID_PLAYER
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_IlexNeighborWatch, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SCRATCH
	setvar VAR_0x8004, 36
	setvar VAR_0x8005, 15
	special HoennToggleBaseEntranceAt
	waitse
	delay 20
	applymovement LOCALID_HOENN_ILEX_NEIGHBOR, Common_Movement_FaceLeft
	waitmovement 0
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_IlexNeighborOpened, MSGBOX_DEFAULT
	checkitem ITEM_TM_SECRET_POWER
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_IlexBaseLessonHasTM
	msgbox HoennSeek_Text_IlexNeighborGift, MSGBOX_DEFAULT
	giveitem ITEM_TM_SECRET_POWER
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_IlexBaseLessonNoRoom
	call HoennSeek_EventScript_NeighborSpeaker
	goto HoennSeek_EventScript_IlexBaseLessonExplain
HoennSeek_EventScript_IlexBaseLessonHasTM:
	msgbox HoennSeek_Text_IlexNeighborHasTM, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_IlexBaseLessonExplain
HoennSeek_EventScript_IlexBaseLessonNoRoom:
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_IlexNeighborNoRoom, MSGBOX_DEFAULT
HoennSeek_EventScript_IlexBaseLessonExplain:
	msgbox HoennSeek_Text_IlexNeighborExplain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_ILEX_NEIGHBOR, Common_Movement_FaceUp
	waitmovement 0
	playse SE_M_SCRATCH
	setvar VAR_0x8004, 36
	setvar VAR_0x8005, 15
	special HoennToggleBaseEntranceAt
	waitse
	delay 20
	applymovement LOCALID_HOENN_ILEX_NEIGHBOR, Common_Movement_FaceLeft
	waitmovement 0
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_IlexNeighborBye, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_IlexPlayerStepAside
	waitmovement 0
	applymovement LOCALID_HOENN_ILEX_NEIGHBOR, HoennSeek_Movement_IlexNeighborLeave
	waitmovement 0
	removeobject LOCALID_HOENN_ILEX_NEIGHBOR
	releaseall
	end

@ Line you up on (35,14), above the way down to the tree.
HoennSeek_EventScript_IlexPlayerFrom33:
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_IlexPlayerRight2
	waitmovement 0
	return
HoennSeek_EventScript_IlexPlayerFrom34:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return

HoennSeek_Movement_IlexPlayerRight2:
	walk_right
	walk_right
	step_end

@ Only seen if a script stops halfway; the object hides on the next load.
HoennSeek_EventScript_IlexNeighborTalk::
	lock
	faceplayer
	call HoennSeek_EventScript_NeighborSpeaker
	msgbox HoennSeek_Text_IlexNeighborBye, MSGBOX_DEFAULT
	release
	end

@ From (26,16) along row 16, then up to (35,15), just below you at (35,14).
HoennSeek_Movement_IlexNeighborArrive:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	face_up
	step_end

@ (35,15) to the tree's front (36,16); you follow a step behind to (35,16).
HoennSeek_Movement_IlexNeighborToTree:
	walk_down
	walk_right
	face_up
	step_end

HoennSeek_Movement_IlexPlayerToTree:
	walk_down
	walk_down
	face_right
	step_end

@ Up to (35,15), out of the way of the corridor.
HoennSeek_Movement_IlexPlayerStepAside:
	walk_up
	face_down
	step_end

@ West along row 16, toward the gate to ROUTE 34, out of sight.
HoennSeek_Movement_IlexNeighborLeave:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

HoennSeek_Text_IlexNeighborHello:
	.string "{PLAYER}! I thought that was you!\p"
	.string "I'm counting the trees in ILEX\n"
	.string "FOREST for PROF. ELM. Some of them\l"
	.string "are hiding something.\p"
	.string "Come on, I'll show you!$"

HoennSeek_Text_IlexNeighborWatch:
	.string "See this old tree? Look at the\n"
	.string "dark knot hole in the trunk.\p"
	.string "Watch this.\n"
	.string "MARILL, use SECRET POWER!$"

HoennSeek_Text_IlexNeighborOpened:
	.string "A vine dropped down! There's a\n"
	.string "hollow inside, big enough for a\l"
	.string "room. That's a SECRET BASE!$"

HoennSeek_Text_IlexNeighborGift:
	.string "I got an extra SECRET POWER TM.\n"
	.string "Here, it's yours!$"

HoennSeek_Text_IlexNeighborHasTM:
	.string "Oh, you already have SECRET\n"
	.string "POWER? Then you're all set!$"

HoennSeek_Text_IlexNeighborNoRoom:
	.string "Your bag's full? The CAMPER in\n"
	.string "GOLDENROD hands them out too. Go\l"
	.string "see him once you've made room.$"

HoennSeek_Text_IlexNeighborExplain:
	.string "Teach it to one of your POKéMON.\n"
	.string "Then stand in front of a tree like\l"
	.string "this, or a rock wall with a square\l"
	.string "recess, and use it.\p"
	.string "Walk in, and the place is yours.\n"
	.string "You can only have one base, but\l"
	.string "you can move whenever you like.\p"
	.string "The CAMPER outside the GOLDENROD\n"
	.string "DEPT. STORE knows lots of good\l"
	.string "spots. The store sells DOLLS for\l"
	.string "it, too!\p"
	.string "I'll close this one up. Make your\n"
	.string "own, okay?$"

HoennSeek_Text_IlexNeighborBye:
	.string "I still have half the forest to\n"
	.string "count. See you, {PLAYER}!$"
