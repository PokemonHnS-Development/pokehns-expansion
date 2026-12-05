@ Hoenn & Seek 2.3 P11b: OFFICER JENNY's KANTO cases, the hand-written parts.
@ The five cases are rows in data/hoenn/jenny_cases.json like JOHTO's; this file
@ holds the two cities whose talk does more than HoennSeek_EventScript_Jenny:
@ VERMILION (she's the officer already on the main street) and VIRIDIAN (the
@ gauntlet, the last case's lead). Design: hoenn-docs/2.3-jenny.md.

@ ---------------------------------------------------------------- VERMILION
@ The SQUIRTLE SQUAD officer (2.0 part 17) is JENNY. While the case is out she
@ still gives her SQUIRTLE hints (HoennSeek_EventScript_VermilionOfficer).
HoennSeek_EventScript_JennyVermilion::
	setvar VAR_0x8004, HOENN_JENNY_KANTO
	specialvar VAR_RESULT, HoennJennyState
	goto_if_eq VAR_RESULT, HOENN_JENNY_REMIND, HoennSeek_EventScript_VermilionOfficer
	goto HoennSeek_EventScript_Jenny

@ ---------------------------------------------------------------- VIRIDIAN
@ The gauntlet (Aidan, Dec 4): four fights back to back outside the GYM, no
@ healing between them. Two grunts (a double, 3 each), one grunt (a single, 6),
@ PROTON and PETREL (a double, 3 each), then ARCHER (a single, 6) while JENNY and
@ her ARCANINE hold ARIANA and her ARBOK off beside you (Aidan, Dec 4: no partner
@ battle with JENNY). Each group comes out of the GYM's door. A loss whites out as
@ usual; the next map load hides everyone (HoennUpdateJenny) and the next YES
@ starts again from the first fight. Winning sets FLAG_HOENN_JENNY_GAUNTLET_WON,
@ the case's event lead, and goes straight to her report.
HoennSeek_EventScript_JennyViridian::
	setvar VAR_0x8004, HOENN_JENNY_KANTO
	specialvar VAR_RESULT, HoennJennyState
	goto_if_eq VAR_RESULT, HOENN_JENNY_BRIEF, HoennSeek_EventScript_GauntletBrief
	goto_if_eq VAR_RESULT, HOENN_JENNY_REMIND, HoennSeek_EventScript_GauntletRemind
	goto HoennSeek_EventScript_Jenny

HoennSeek_EventScript_GauntletBrief:
	lock
	faceplayer
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_BRIEF
	callstd MSGBOX_DEFAULT
	special HoennJennyBriefed
	goto HoennSeek_EventScript_GauntletAsk

HoennSeek_EventScript_GauntletRemind:
	lock
	faceplayer
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_REMIND
	callstd MSGBOX_DEFAULT
HoennSeek_EventScript_GauntletAsk:
	msgbox HoennSeek_Text_GauntletAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, HoennSeek_EventScript_Gauntlet
	msgbox HoennSeek_Text_GauntletNotYet, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_Gauntlet:
	msgbox HoennSeek_Text_GauntletGo, MSGBOX_DEFAULT
	closemessage
	call HoennSeek_EventScript_GauntletStandBeside
	cleartrainerflag TRAINER_GRUNT_UNUSED
	cleartrainerflag TRAINER_CINDY_2
	cleartrainerflag TRAINER_GINA_AND_MIA_2
	cleartrainerflag TRAINER_AMY_AND_LIV_3
	cleartrainerflag TRAINER_BRENDAN_PLACEHOLDER
	cleartrainerflag TRAINER_LEAF
	@ 1. the grunt pair
	opendoor 43, 14
	waitdooranim
	clearflag FLAG_HOENN_JENNY_HIDE_GAUNTLET_1
	addobject LOCALID_HOENN_GAUNTLET_GRUNT_M
	applymovement LOCALID_HOENN_GAUNTLET_GRUNT_M, HoennSeek_Movement_GauntletToLeft
	waitmovement 0
	clearflag FLAG_HOENN_JENNY_HIDE_GAUNTLET_2
	addobject LOCALID_HOENN_GAUNTLET_GRUNT_F
	applymovement LOCALID_HOENN_GAUNTLET_GRUNT_F, HoennSeek_Movement_GauntletToRight
	waitmovement 0
	closedoor 43, 14
	waitdooranim
	msgbox HoennSeek_Text_GauntletGruntsIntro, MSGBOX_DEFAULT
	trainerbattle_two_trainers TRAINER_GRUNT_UNUSED, HoennSeek_Text_GauntletGruntALose, TRAINER_CINDY_2, HoennSeek_Text_GauntletGruntBLose
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GAUNTLET_GRUNT_M
	removeobject LOCALID_HOENN_GAUNTLET_GRUNT_F
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_GauntletJennyAfter1, MSGBOX_DEFAULT
	closemessage
	@ 2. one grunt, six POKéMON (the pair's GRUNT object again: same sprite)
	opendoor 43, 14
	waitdooranim
	clearflag FLAG_HOENN_JENNY_HIDE_GAUNTLET_1
	addobject LOCALID_HOENN_GAUNTLET_GRUNT_M
	applymovement LOCALID_HOENN_GAUNTLET_GRUNT_M, HoennSeek_Movement_GauntletToLeft
	waitmovement 0
	closedoor 43, 14
	waitdooranim
	msgbox HoennSeek_Text_GauntletGruntIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GINA_AND_MIA_2, HoennSeek_Text_GauntletGruntLose
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GAUNTLET_GRUNT_M
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_GauntletJennyAfter2, MSGBOX_DEFAULT
	closemessage
	@ 3. PROTON and PETREL
	opendoor 43, 14
	waitdooranim
	clearflag FLAG_HOENN_JENNY_HIDE_GAUNTLET_3
	addobject LOCALID_HOENN_GAUNTLET_PROTON
	applymovement LOCALID_HOENN_GAUNTLET_PROTON, HoennSeek_Movement_GauntletToLeft
	waitmovement 0
	addobject LOCALID_HOENN_GAUNTLET_PETREL
	applymovement LOCALID_HOENN_GAUNTLET_PETREL, HoennSeek_Movement_GauntletToRight
	waitmovement 0
	closedoor 43, 14
	waitdooranim
	msgbox HoennSeek_Text_GauntletExecsIntro, MSGBOX_DEFAULT
	trainerbattle_two_trainers TRAINER_AMY_AND_LIV_3, HoennSeek_Text_GauntletProtonLose, TRAINER_BRENDAN_PLACEHOLDER, HoennSeek_Text_GauntletPetrelLose
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GAUNTLET_PROTON
	removeobject LOCALID_HOENN_GAUNTLET_PETREL
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox HoennSeek_Text_GauntletJennyAfter3, MSGBOX_DEFAULT
	closemessage
	@ 4. ARCHER for you; ARIANA and her ARBOK for JENNY and her ARCANINE
	opendoor 43, 14
	waitdooranim
	clearflag FLAG_HOENN_JENNY_HIDE_GAUNTLET_4
	addobject LOCALID_HOENN_GAUNTLET_ARCHER
	applymovement LOCALID_HOENN_GAUNTLET_ARCHER, HoennSeek_Movement_GauntletToLeft
	waitmovement 0
	addobject LOCALID_HOENN_GAUNTLET_ARIANA
	applymovement LOCALID_HOENN_GAUNTLET_ARIANA, HoennSeek_Movement_GauntletToRight
	waitmovement 0
	addobject LOCALID_HOENN_GAUNTLET_ARBOK
	applymovement LOCALID_HOENN_GAUNTLET_ARBOK, HoennSeek_Movement_GauntletToFarRight
	waitmovement 0
	closedoor 43, 14
	waitdooranim
	msgbox HoennSeek_Text_GauntletArianaIntro, MSGBOX_DEFAULT
	playmoncry SPECIES_ARBOK, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox HoennSeek_Text_GauntletJennySplit, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_HOENN_GAUNTLET_ARCANINE
	playmoncry SPECIES_ARCANINE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_HOENN_GAUNTLET_ARCANINE, HoennSeek_Movement_GauntletSquareUp
	applymovement LOCALID_HOENN_GAUNTLET_ARBOK, HoennSeek_Movement_GauntletSquareUpDown
	waitmovement 0
	waitmoncry
	msgbox HoennSeek_Text_GauntletArcherIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_LEAF, HoennSeek_Text_GauntletArcherLose
	@ meanwhile, beside you
	playmoncry SPECIES_ARCANINE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_HOENN_GAUNTLET_ARCANINE, HoennSeek_Movement_GauntletSquareUp
	waitmovement 0
	waitmoncry
	playmoncry SPECIES_ARBOK, CRY_MODE_FAINT
	waitmoncry
	removeobject LOCALID_HOENN_GAUNTLET_ARBOK
	msgbox HoennSeek_Text_GauntletArbokDown, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GauntletArianaAfter, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GauntletArcherLetter, MSGBOX_DEFAULT
	playse SE_M_CUT
	waitse
	msgbox HoennSeek_Text_GauntletArcherTears, MSGBOX_DEFAULT
	msgbox HoennSeek_Text_GauntletArcherLast, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HOENN_GAUNTLET_ARCHER
	removeobject LOCALID_HOENN_GAUNTLET_ARIANA
	removeobject LOCALID_HOENN_GAUNTLET_ARCANINE
	fadescreenswapbuffers FADE_FROM_BLACK
	setflag FLAG_HOENN_JENNY_GAUNTLET_WON
	applymovement LOCALID_HOENN_JENNY_GAUNTLET, Common_Movement_FaceLeft
	waitmovement 0
	msgbox HoennSeek_Text_GauntletJennyTakesIn, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_JENNY_KANTO
	goto HoennSeek_EventScript_JennyReport

@ You stand at (44,17), on JENNY's left, both of you facing the GYM. You talked
@ to her from (44,17), (46,17) or (45,16) (row 18 is a ledge).
HoennSeek_EventScript_GauntletStandBeside:
	getplayerxy VAR_0x8000, VAR_0x8001
	goto_if_eq VAR_0x8000, 46, HoennSeek_EventScript_GauntletFromRight
	goto_if_eq VAR_0x8001, 16, HoennSeek_EventScript_GauntletFromAbove
	goto HoennSeek_EventScript_GauntletFaceDoor
HoennSeek_EventScript_GauntletFromRight:
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_GauntletRightToLeft
	waitmovement 0
	goto HoennSeek_EventScript_GauntletFaceDoor
HoennSeek_EventScript_GauntletFromAbove:
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_GauntletAboveToLeft
	waitmovement 0
HoennSeek_EventScript_GauntletFaceDoor:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_HOENN_JENNY_GAUNTLET, Common_Movement_FaceUp
	waitmovement 0
	return

HoennSeek_Movement_GauntletRightToLeft:
	walk_up
	walk_left
	walk_left
	walk_down
	step_end

HoennSeek_Movement_GauntletAboveToLeft:
	walk_left
	walk_down
	step_end

@ From the GYM's door (43,14): in front of you (44,16), in front of JENNY (45,16),
@ and beside that (46,16), facing down.
HoennSeek_Movement_GauntletToLeft:
	walk_down
	walk_right
	walk_down
	face_down
	step_end

HoennSeek_Movement_GauntletToRight:
	walk_down
	walk_right
	walk_right
	walk_down
	face_down
	step_end

HoennSeek_Movement_GauntletToFarRight:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	face_down
	step_end

@ ARCANINE (46,17) and ARBOK (46,16) face off.
HoennSeek_Movement_GauntletSquareUp:
	face_up
	jump_in_place_up
	step_end

HoennSeek_Movement_GauntletSquareUpDown:
	face_down
	jump_in_place_down
	step_end

@ ---------------------------------------------------------------- KANTO's texts (P11b)
HoennSeek_Text_GauntletAsk:
	.string "Are you ready? Once we start, we\ndon't stop.$"

HoennSeek_Text_GauntletNotYet:
	.string "Take your time. They're not going\nanywhere. That's rather the point.$"

HoennSeek_Text_GauntletGo:
	.string "Stay beside me. Here they come.$"

HoennSeek_Text_GauntletGruntsIntro:
	.string "GRUNT: Hey! It's the brat from the\nRADIO TOWER!\pGRUNT: And a cop! The boss'll want\nboth of you gone when he\lgets back!$"

HoennSeek_Text_GauntletGruntALose:
	.string "No! Not again!$"

HoennSeek_Text_GauntletGruntBLose:
	.string "We were supposed to hold\nthe street!$"

HoennSeek_Text_GauntletJennyAfter1:
	.string "Two down. Don't heal, don't stop.\nThere's another at the door.$"

HoennSeek_Text_GauntletGruntIntro:
	.string "GRUNT: You think I'm scared of one\nkid? I've got six POKéMON and\lnowhere else to be!$"

HoennSeek_Text_GauntletGruntLose:
	.string "Six wasn't enough...$"

HoennSeek_Text_GauntletJennyAfter2:
	.string "That's the grunts. Now the ones\nwho ran from me. Look sharp.$"

HoennSeek_Text_GauntletExecsIntro:
	.string "PROTON: Round two, kid! The cape\nwas a warm-up!\pPETREL: No costume this time.\nNobody gets past us twice!$"

HoennSeek_Text_GauntletProtonLose:
	.string "Three times?! I hate this kid!$"

HoennSeek_Text_GauntletPetrelLose:
	.string "Unmasked AND beaten. Again.$"

HoennSeek_Text_GauntletJennyAfter3:
	.string "PROTON, PETREL. Stay where I can\nsee you. ...And here's the\lfront row.$"

HoennSeek_Text_GauntletArianaIntro:
	.string "ARIANA: The kid from GOLDENROD.\nOf course.$"

HoennSeek_Text_GauntletArcherIntro:
	.string "ARCHER: You ended ROCKET on that\ntower, and I had to say the words\lGIOVANNI said here before me.\pHe's training alone. When he's\nready, this GYM is where he comes\lback, and I'll be standing at\lthe door.\pYou won't take that from me too.$"

HoennSeek_Text_GauntletJennySplit:
	.string "JENNY: ARIANA's mine.\nGo, ARCANINE!\p{PLAYER}, ARCHER's all yours. Don't\nhold back.$"

HoennSeek_Text_GauntletArcherLose:
	.string "...So that's how it ends.$"

HoennSeek_Text_GauntletArbokDown:
	.string "JENNY: ARBOK's down, ARIANA.\nIt's over.$"

HoennSeek_Text_GauntletArianaAfter:
	.string "ARIANA: ...He's not coming.$"

HoennSeek_Text_GauntletArcherLetter:
	.string "ARCHER: ...I wrote you a letter,\nyou know. After the TOWER. I meant\lto leave it here for when you'd\lbeaten every GYM in KANTO.\pNo grudges, it said. I'd leave\nKANTO, build a stronger ROCKET\lsomewhere he'd be proud of, and\lyou'd hear of it one day.$"

HoennSeek_Text_GauntletArcherTears:
	.string "ARCHER tore the letter\ninto pieces.$"

HoennSeek_Text_GauntletArcherLast:
	.string "ARCHER: What did I even want you\nto think of me?\p...Even his own son wants nothing\nto do with us.$"

HoennSeek_Text_GauntletJennyTakesIn:
	.string "JENNY: That's all of them. My\nofficers are coming up the\lroad now.\pARCHER went quietly. First time\nhe's ever not argued.$"

@ The gauntlet's objects are only out during the scene (the player is locked), so
@ talking to one can't happen; this is a safe no-op.
HoennSeek_EventScript_GauntletObject::
	end
