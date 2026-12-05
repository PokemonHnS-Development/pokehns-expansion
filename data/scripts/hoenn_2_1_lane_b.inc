@ Hoenn & Seek 2.1, lane B (hoenn-docs/lanes/2.1-lanes.md; status in 2.1-lane-b.md).
@ Lane B's 2.1 scenes, phone calls and texts go in this file (or a new
@ data/scripts/hoenn_*.inc of its own). C code: src/hoenn_2_1_lane_b.c.

@ ---------------------------------------------------------------- event calls

@ The PokéGear event-call switch falls through 2.0's lanes, then 2.1's lane A,
@ then 2.1's lane B. Add one case per call:
@ 	case HOENN_CALL_X, HoennSeek_EventScript_CallX
HoennSeek_EventScript_PhoneEvent21LaneB::
	switch VAR_0x8004
	case HOENN_CALL_WEEKENDS, HoennSeek_EventScript_CallWeekends @ 2.1-18
	case HOENN_CALL_BROCK_CHAIN, HoennSeek_EventScript_CallBrockChain @ 2.1-21
	case HOENN_CALL_MISTY_CHAIN, HoennSeek_EventScript_CallMistyChain @ 2.1-22
	case HOENN_CALL_BLUE_CHAIN, HoennSeek_EventScript_CallBlueChain @ 2.1-23
	case HOENN_CALL_RYAN, HoennSeek_EventScript_CallRyan @ 2.1-30
	case HOENN_CALL_WHITNEY_CHAIN, HoennSeek_EventScript_CallWhitneyChain @ 2.3 P9a (hoenn_chains_23.inc)
	case HOENN_CALL_MORTY_CHAIN, HoennSeek_EventScript_CallMortyChain @ 2.3 P9b
	case HOENN_CALL_SABRINA_CHAIN, HoennSeek_EventScript_CallSabrinaChain @ 2.3 P9c
	case HOENN_CALL_JUAN_CHAIN, HoennSeek_EventScript_CallJuanChain @ 2.3 P9d
	case HOENN_CALL_FESTIVALS, HoennSeek_EventScript_CallFestivals @ 2.3 P6 (hoenn_festivals.inc)
	case HOENN_CALL_JENNY, HoennSeek_EventScript_CallJenny @ 2.3 P11 (hoenn_jenny.inc)
	case HOENN_CALL_CRUISE, HoennSeek_EventScript_CallCruise @ 2.3 P17 (hoenn_cruise.inc)
	goto HoennSeek_EventScript_PhoneEvent22LaneA @ 2.2's calls (hoenn_pangea_lane_a.inc)

@ ---------------------------------------------------------------- 2.1-34: Teleport to your secret base
@ Design: src/hoenn_2_1_lane_b.c. Teleport from the party menu runs this once
@ your own base's entrance is recorded (you've walked into it); VAR_0x8004 is
@ the Pokémon using it, STR_VAR_2 the last healing spot's town.
HoennSeek_EventScript_TeleportChoice::
	lockall
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	message HoennSeek_Text_TeleportWhere
	waitmessage
	dynmultichoice 17, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_TeleportCenter, HoennSeek_Text_TeleportBase, HoennSeek_Text_TeleportCancel
	goto_if_eq VAR_RESULT, HOENN_TELEPORT_TO_CENTER, HoennSeek_EventScript_TeleportGo
	goto_if_eq VAR_RESULT, HOENN_TELEPORT_TO_BASE, HoennSeek_EventScript_TeleportGo
	closemessage
	releaseall
	end

HoennSeek_EventScript_TeleportGo:
	closemessage
	releaseall
	special HoennTeleportGo
	end

HoennSeek_Text_TeleportWhere:
	.string "Where should {STR_VAR_1} TELEPORT to?$"

HoennSeek_Text_TeleportCenter:
	.string "{STR_VAR_2}$"

HoennSeek_Text_TeleportBase:
	.string "SECRET BASE$"

HoennSeek_Text_TeleportCancel:
	.string "CANCEL$"

@ ---------------------------------------------------------------- 2.1-28: people's Pokémon
@ Pets placed by tools/hoenn/gen_hoenn_peoples_pokemon.py (data/hoenn/peoples_pokemon.json)
@ run this. The script name is how the generator finds them again, so it must stay
@ its own label; it plays the cry like the trainer followers.
HoennSeek_EventScript_PeoplesPet::
	goto HoennSeek_EventScript_TrainerFollower

@ ---------------------------------------------------------------- 2.1-18 to 20: leaders' weekends
@ Design: src/hoenn_2_1_lane_b.c and tools/hoenn/gen_hoenn_weekends.py. The spot
@ and gym guide scripts are generated from data/hoenn/leader_weekends.json.
HoennSeek_EventScript_CallWeekends::
	setflag FLAG_HOENN_CALL_WEEKENDS
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallWeekends
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_CallWeekends:
	.string "{PLAYER}! It's MAY! Guess what?\p"
	.string "DAD got a memo from the LEAGUE.\n"
	.string "LEADERS can take weekends off\l"
	.string "once you've earned their BADGE!\p"
	.string "So the LEADERS you've beaten are\n"
	.string "out and about on weekends! DAD\l"
	.string "says to ask their GYM GUIDES.\p"
	.string "I wonder where DAD would go on\n"
	.string "a weekend off. Fishing, I bet!$"

	.include "data/scripts/hoenn_weekends.inc"


@ ---------------------------------------------------------------- 2.1-21: BROCK's weekend chain
@ Design: src/hoenn_fan_chains.c (the weekend rule, where BROCK is, the pool).
@ Four steps, one per weekend: the MUSEUM (his breeder dream), MT. MOON (CLEFAIRY
@ egg shells, a MOON STONE), the ROUTE 34 DAY CARE (the lady's story, a breeding
@ question, an EVERSTONE), the MUSEUM again (the ONIX DOLL). Then his pool lines.
@ BROCK's weekend spot calls ChainSpot_BROCK first (gen_hoenn_weekends.py):
@ VAR_RESULT TRUE = it spoke, so the spot skips its fixed line.

HoennSeek_EventScript_ChainSpot_BROCK::
	goto_if_ge VAR_HOENN_CHAIN_BROCK, HOENN_CHAIN_DONE, HoennSeek_EventScript_ChainBrockPool
	setvar VAR_0x8004, HOENN_CHAIN_BROCK
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBrockSpotWait
	goto_if_eq VAR_HOENN_CHAIN_BROCK, 0, HoennSeek_EventScript_ChainBrockStep1
	goto_if_eq VAR_HOENN_CHAIN_BROCK, 3, HoennSeek_EventScript_ChainBrockStep4
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainBrockPool:
	callnative HoennSeek_ChainPoolLine
	.2byte HOENN_CHAIN_BROCK
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBrockReturn
	callstd MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ChainBrockReturn:
	return

@ At the spot but not ready: only right after step 1 (he's elsewhere for 2 and 3).
HoennSeek_EventScript_ChainBrockSpotWait:
	goto_if_ne VAR_HOENN_CHAIN_BROCK, 1, HoennSeek_EventScript_ChainBrockFalse
	msgbox HoennSeek_Text_ChainBrockWaitMtMoon, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainBrockFalse:
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainBrockStep1:
	msgbox HoennSeek_Text_ChainBrockStep1, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_BROCK
	special HoennChainStepDone
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainBrockStep4:
	msgbox HoennSeek_Text_ChainBrockStep4, MSGBOX_DEFAULT
	givedecoration DECOR_ONIX_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBrockNoRoom
	setvar VAR_0x8004, HOENN_CHAIN_BROCK
	special HoennChainStepDone
	msgbox HoennSeek_Text_ChainBrockStep4After, MSGBOX_DEFAULT
	call HoennSeek_EventScript_WallpaperNews @ 2.1-33: the chain's AWARDS wallpaper
	setvar VAR_RESULT, TRUE
	return

@ No room in the PC for the doll: the step waits (he's still ready, at the spot).
HoennSeek_EventScript_ChainBrockNoRoom:
	msgbox HoennSeek_Text_ChainBrockNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ MT. MOON, by the fossil dig: there only while step 2 is ready (stage 1) or
@ for the rest of the weekend he did it (stage 2).
HoennSeek_EventScript_ChainBrockMtMoon::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_BROCK
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBrockMtMoonAfter
	msgbox HoennSeek_Text_ChainBrockMtMoon1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 0  @ horizontal pan
	setvar VAR_0x8006, 4  @ number of shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	msgbox HoennSeek_Text_ChainBrockMtMoon2, MSGBOX_DEFAULT
	giveitem ITEM_MOON_STONE
	msgbox HoennSeek_Text_ChainBrockMtMoon3, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_BROCK
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainBrockMtMoonAfter:
	msgbox HoennSeek_Text_ChainBrockWaitDayCare, MSGBOX_DEFAULT
	release
	end

@ The ROUTE 34 DAY CARE: step 3 (stage 2), then the rest of that weekend (stage 3).
HoennSeek_EventScript_ChainBrockDayCare::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_BROCK
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBrockDayCareAfter
	msgbox HoennSeek_Text_ChainBrockDayCare1, MSGBOX_DEFAULT
	message HoennSeek_Text_ChainBrockQuiz
	waitmessage
	dynmultichoice 19, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_ChainBrockEverstone, HoennSeek_Text_ChainBrockOranBerry, HoennSeek_Text_ChainBrockMoonStone
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_ChainBrockQuizRight
	msgbox HoennSeek_Text_ChainBrockQuizWrong, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ChainBrockDayCareGift
HoennSeek_EventScript_ChainBrockQuizRight:
	msgbox HoennSeek_Text_ChainBrockQuizRight, MSGBOX_DEFAULT
HoennSeek_EventScript_ChainBrockDayCareGift:
	giveitem ITEM_EVERSTONE
	msgbox HoennSeek_Text_ChainBrockDayCare2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_BROCK
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainBrockDayCareAfter:
	msgbox HoennSeek_Text_ChainBrockWaitMuseum, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CallBrockChain::
	setflag FLAG_HOENN_CALL_BROCK_CHAIN
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallBrockChain
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_ChainBrockStep1:
	.string "Oh, {PLAYER}. Can I tell\n"
	.string "you something?\p"
	.string "I love being a GYM LEADER. But what\n"
	.string "I really want is to be a POKéMON\l"
	.string "BREEDER. The best one there is.\p"
	.string "Raising ten brothers and sisters\n"
	.string "is good practice, you know.\p"
	.string "Something odd turned up in MT. MOON\n"
	.string "last week. I'm going to look into\l"
	.string "it next weekend.\p"
	.string "Meet me there, by the fossil dig?\n"
	.string "Bring a good eye.$"

HoennSeek_Text_ChainBrockWaitMtMoon:
	.string "Next weekend, MT. MOON, by the\n"
	.string "fossil dig. I'll be waiting!$"

HoennSeek_Text_ChainBrockMtMoon1:
	.string "{PLAYER}, you came! Look at this.\p"
	.string "These are pieces of eggshell.\n"
	.string "CLEFAIRY eggs, and fresh ones.\p"
	.string "Something's under them. Stand back.\n"
	.string "ONIX, move that rock!$"

HoennSeek_Text_ChainBrockMtMoon2:
	.string "A MOON STONE! The eggs were laid\n"
	.string "right on top of it.\p"
	.string "I've read that CLEFAIRY eggs only\n"
	.string "hatch near MOON STONES. I never\l"
	.string "believed it. Here, you keep it.$"

HoennSeek_Text_ChainBrockMtMoon3:
	.string "The DAY CARE lady on ROUTE 34 has\n"
	.string "raised every kind of POKéMON there\l"
	.string "is. She'll know about this.\p"
	.string "Meet me at her DAY CARE next\n"
	.string "weekend, all right?$"

HoennSeek_Text_ChainBrockWaitDayCare:
	.string "Next weekend, the DAY CARE on\n"
	.string "ROUTE 34. I'll bring the shells!$"

HoennSeek_Text_ChainBrockDayCare1:
	.string "{PLAYER}! I showed her the shells.\n"
	.string "She knew right away.\p"
	.string "Years ago a HIKER left a CLEFAIRY\n"
	.string "egg here. It wouldn't hatch, not\l"
	.string "for months.\p"
	.string "Then the HIKER came back with a\n"
	.string "MOON STONE in his pack. It hatched\l"
	.string "that very night!\p"
	.string "She asked me a breeding question\n"
	.string "to test me. Let's see how you do.$"

HoennSeek_Text_ChainBrockQuiz:
	.string "Which item, held by a parent, passes\n"
	.string "its NATURE on to the egg?$"

HoennSeek_Text_ChainBrockEverstone:
	.string "EVERSTONE$"

HoennSeek_Text_ChainBrockOranBerry:
	.string "ORAN BERRY$"

HoennSeek_Text_ChainBrockMoonStone:
	.string "MOON STONE$"

HoennSeek_Text_ChainBrockQuizRight:
	.string "The EVERSTONE! That's what I said,\n"
	.string "too. She says we'll both make\l"
	.string "good BREEDERS.$"

HoennSeek_Text_ChainBrockQuizWrong:
	.string "Close! It's the EVERSTONE. Don't\n"
	.string "worry, I had to look it up once.$"

HoennSeek_Text_ChainBrockDayCare2:
	.string "Here, a spare one from my pack.\p"
	.string "Come by the MUSEUM next weekend.\n"
	.string "My family wants to thank you.$"

HoennSeek_Text_ChainBrockWaitMuseum:
	.string "Next weekend, at the MUSEUM. My\n"
	.string "family's working on a surprise!$"

HoennSeek_Text_ChainBrockStep4:
	.string "{PLAYER}! My brothers and sisters\n"
	.string "made this for you. All ten of them.\p"
	.string "It's an ONIX, like my first partner.\n"
	.string "They stitched it themselves.$"

HoennSeek_Text_ChainBrockStep4After:
	.string "It's in your PC. Put it somewhere\n"
	.string "it can see the room.\p"
	.string "Thanks for coming along, {PLAYER}.\n"
	.string "A breeder needs a good friend.$"

HoennSeek_Text_ChainBrockNoRoom:
	.string "Your PC's full of decorations?\n"
	.string "Make some room, and I'll hold on\l"
	.string "to it until then.$"

HoennSeek_Text_CallBrockChain:
	.string "{PLAYER}! It's BRENDAN.\p"
	.string "I went to the PEWTER MUSEUM to\n"
	.string "see the fossils, and BROCK's little\l"
	.string "brother was there.\p"
	.string "He told me you helped BROCK find\n"
	.string "a MOON STONE in MT. MOON!\p"
	.string "He also said the ONIX DOLL took\n"
	.string "them three weeks to stitch.\p"
	.string "I want to meet BROCK. A LEADER\n"
	.string "who wants to be a BREEDER! Cool!$"

@ ---------------------------------------------------------------- 2.1-22: MISTY's weekend chain
@ Same engine as BROCK's (src/hoenn_fan_chains.c). Four weekends: her ROUTE 20
@ beach (a new finale for the CERULEAN GYM's water show), SEAFOAM 1F's entrance
@ hall (the current that loops under the islands; MYSTIC WATER), a rehearsal in
@ her gym's pool (you pick the finale; a WATER STONE), the beach again (the show
@ went well: the STARMIE DOLL her sisters sewed). Then her pool lines.

HoennSeek_EventScript_ChainSpot_MISTY::
	goto_if_ge VAR_HOENN_CHAIN_MISTY, HOENN_CHAIN_DONE, HoennSeek_EventScript_ChainMistyPool
	setvar VAR_0x8004, HOENN_CHAIN_MISTY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMistySpotWait
	goto_if_eq VAR_HOENN_CHAIN_MISTY, 0, HoennSeek_EventScript_ChainMistyStep1
	goto_if_eq VAR_HOENN_CHAIN_MISTY, 3, HoennSeek_EventScript_ChainMistyStep4
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainMistyPool:
	callnative HoennSeek_ChainPoolLine
	.2byte HOENN_CHAIN_MISTY
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMistyReturn
	callstd MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ChainMistyReturn:
	return

HoennSeek_EventScript_ChainMistySpotWait:
	goto_if_ne VAR_HOENN_CHAIN_MISTY, 1, HoennSeek_EventScript_ChainBrockFalse
	msgbox HoennSeek_Text_ChainMistyWaitSeafoam, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainMistyStep1:
	msgbox HoennSeek_Text_ChainMistyStep1, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_MISTY
	special HoennChainStepDone
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainMistyStep4:
	msgbox HoennSeek_Text_ChainMistyStep4, MSGBOX_DEFAULT
	givedecoration DECOR_STARMIE_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMistyNoRoom
	setvar VAR_0x8004, HOENN_CHAIN_MISTY
	special HoennChainStepDone
	msgbox HoennSeek_Text_ChainMistyStep4After, MSGBOX_DEFAULT
	call HoennSeek_EventScript_WallpaperNews @ 2.1-33: the chain's AWARDS wallpaper
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainMistyNoRoom:
	msgbox HoennSeek_Text_ChainMistyNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ SEAFOAM 1F, the hall inside ROUTE 20's west entrance: step 2 (stage 1), then
@ the rest of that weekend (stage 2).
HoennSeek_EventScript_ChainMistySeafoam::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_MISTY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMistySeafoamAfter
	msgbox HoennSeek_Text_ChainMistySeafoam1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_WATERFALL
	waitse
	msgbox HoennSeek_Text_ChainMistySeafoam2, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	msgbox HoennSeek_Text_ChainMistySeafoam3, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_MISTY
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainMistySeafoamAfter:
	msgbox HoennSeek_Text_ChainMistyWaitGym, MSGBOX_DEFAULT
	release
	end

@ CERULEAN GYM's pool, closed for the weekend: step 3 (stage 2), then the rest
@ of that weekend (stage 3).
HoennSeek_EventScript_ChainMistyGym::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_MISTY
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainMistyGymAfter
	msgbox HoennSeek_Text_ChainMistyGym1, MSGBOX_DEFAULT
	message HoennSeek_Text_ChainMistyFinale
	waitmessage
	dynmultichoice 17, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_ChainMistySpin, HoennSeek_Text_ChainMistyRain, HoennSeek_Text_ChainMistyPsyduck
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_ChainMistyRain
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_ChainMistyPsyduck
	msgbox HoennSeek_Text_ChainMistySpinReply, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ChainMistyGymGift
HoennSeek_EventScript_ChainMistyRain:
	msgbox HoennSeek_Text_ChainMistyRainReply, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ChainMistyGymGift
HoennSeek_EventScript_ChainMistyPsyduck:
	msgbox HoennSeek_Text_ChainMistyPsyduckReply, MSGBOX_DEFAULT
HoennSeek_EventScript_ChainMistyGymGift:
	msgbox HoennSeek_Text_ChainMistyGym2, MSGBOX_DEFAULT
	giveitem ITEM_WATER_STONE
	msgbox HoennSeek_Text_ChainMistyGym3, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_MISTY
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainMistyGymAfter:
	msgbox HoennSeek_Text_ChainMistyWaitShow, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CallMistyChain::
	setflag FLAG_HOENN_CALL_MISTY_CHAIN
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallMistyChain
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_ChainMistyStep1:
	.string "Oh, it's you! Good, I need a fresh\n"
	.string "pair of eyes.\p"
	.string "Every summer my GYM puts on a\n"
	.string "water show, and I want a new\l"
	.string "finale this year.\p"
	.string "There's a current under these\n"
	.string "islands that goes round and round\l"
	.string "and never stops. That's my idea.\p"
	.string "Come and see it with me next\n"
	.string "weekend. It's just inside the\l"
	.string "SEAFOAM ISLANDS, west of here.$"

HoennSeek_Text_ChainMistyWaitSeafoam:
	.string "Next weekend, inside the SEAFOAM\n"
	.string "ISLANDS. Don't be late!$"

HoennSeek_Text_ChainMistySeafoam1:
	.string "You made it! Shh, listen.$"

HoennSeek_Text_ChainMistySeafoam2:
	.string "Hear that? The water under these\n"
	.string "islands loops all the way around\l"
	.string "and comes back. Every single time.\p"
	.string "STARMIE spinning like that current.\n"
	.string "That's the finale!\p"
	.string "Here, I found this on the sea floor\n"
	.string "while I was swimming. You keep it.$"

HoennSeek_Text_ChainMistySeafoam3:
	.string "Next weekend, I'm rehearsing at my\n"
	.string "GYM. It's closed on weekends, so\l"
	.string "the pool's all mine.\p"
	.string "You can be my first audience!$"

HoennSeek_Text_ChainMistyWaitGym:
	.string "Next weekend, at the CERULEAN GYM.\n"
	.string "I'll save you the best seat!$"

HoennSeek_Text_ChainMistyGym1:
	.string "Welcome to the rehearsal! The\n"
	.string "current spin works. STARMIE nailed\l"
	.string "it on the first try.\p"
	.string "But I can't decide how the show\n"
	.string "should end. You pick!$"

HoennSeek_Text_ChainMistyFinale:
	.string "What should the finale be?$"

HoennSeek_Text_ChainMistySpin:
	.string "STARMIE's spin$"

HoennSeek_Text_ChainMistyRain:
	.string "A RAIN DANCE$"

HoennSeek_Text_ChainMistyPsyduck:
	.string "PSYDUCK$"

HoennSeek_Text_ChainMistySpinReply:
	.string "End on the spin itself? Simple and\n"
	.string "strong. I like the way you think.$"

HoennSeek_Text_ChainMistyRainReply:
	.string "Rain over the whole crowd! Everyone\n"
	.string "goes home soaked. Perfect!$"

HoennSeek_Text_ChainMistyPsyduckReply:
	.string "PSYDUCK? It can barely swim!\n"
	.string "…Then again, people love it.\l"
	.string "Fine. PSYDUCK closes the show.$"

HoennSeek_Text_ChainMistyGym2:
	.string "Thanks for watching. Here, a little\n"
	.string "something for my first audience.$"

HoennSeek_Text_ChainMistyGym3:
	.string "The show is next weekend. Come and\n"
	.string "find me at my beach afterwards!$"

HoennSeek_Text_ChainMistyWaitShow:
	.string "The show's next weekend! Come and\n"
	.string "find me at my beach afterwards.$"

HoennSeek_Text_ChainMistyStep4:
	.string "There you are! The show was a big\n"
	.string "hit. They want it again next year!\p"
	.string "My sisters sewed this for the show.\n"
	.string "They said you should have it.$"

HoennSeek_Text_ChainMistyStep4After:
	.string "It's in your PC. Don't let it\n"
	.string "get wet!\p"
	.string "Thanks, {PLAYER}. Maybe you're not\n"
	.string "so bad after all.$"

HoennSeek_Text_ChainMistyNoRoom:
	.string "Your PC's too full for a doll?\n"
	.string "Make some room. I'll keep it dry\l"
	.string "for you until then.$"

HoennSeek_Text_CallMistyChain:
	.string "{PLAYER}! It's MAY!\p"
	.string "I just watched the CERULEAN GYM's\n"
	.string "water show on TV! STARMIE spun\l"
	.string "like a whirlpool!\p"
	.string "And MISTY thanked you on air!\n"
	.string "She said you helped her plan it.\p"
	.string "You have to introduce me. I want\n"
	.string "to put on a show like that in a\l"
	.string "CONTEST someday!$"

@ ---------------------------------------------------------------- 2.1-23: BLUE's weekend chain
@ Same engine as BROCK's (src/hoenn_fan_chains.c). Four weekends: ROUTE 22 (his
@ grandpa and sister say he never visits; he'll go if you come), DAISY's house
@ in PALLET (her stories about him; a SOOTHE BELL), OAK's lab (OAK's question
@ about great trainers; a RARE CANDY), ROUTE 22 again (DAISY's PIDGEOT DOLL).

HoennSeek_EventScript_ChainSpot_BLUE::
	goto_if_ge VAR_HOENN_CHAIN_BLUE, HOENN_CHAIN_DONE, HoennSeek_EventScript_ChainBluePool
	setvar VAR_0x8004, HOENN_CHAIN_BLUE
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBlueSpotWait
	goto_if_eq VAR_HOENN_CHAIN_BLUE, 0, HoennSeek_EventScript_ChainBlueStep1
	goto_if_eq VAR_HOENN_CHAIN_BLUE, 3, HoennSeek_EventScript_ChainBlueStep4
	setvar VAR_RESULT, FALSE
	return

HoennSeek_EventScript_ChainBluePool:
	callnative HoennSeek_ChainPoolLine
	.2byte HOENN_CHAIN_BLUE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBlueReturn
	callstd MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
HoennSeek_EventScript_ChainBlueReturn:
	return

HoennSeek_EventScript_ChainBlueSpotWait:
	goto_if_ne VAR_HOENN_CHAIN_BLUE, 1, HoennSeek_EventScript_ChainBrockFalse
	msgbox HoennSeek_Text_ChainBlueWaitDaisy, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainBlueStep1:
	msgbox HoennSeek_Text_ChainBlueStep1, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_BLUE
	special HoennChainStepDone
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainBlueStep4:
	msgbox HoennSeek_Text_ChainBlueStep4, MSGBOX_DEFAULT
	givedecoration DECOR_PIDGEOT_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBlueNoRoom
	setvar VAR_0x8004, HOENN_CHAIN_BLUE
	special HoennChainStepDone
	msgbox HoennSeek_Text_ChainBlueStep4After, MSGBOX_DEFAULT
	call HoennSeek_EventScript_WallpaperNews @ 2.1-33: the chain's AWARDS wallpaper
	setvar VAR_RESULT, TRUE
	return

HoennSeek_EventScript_ChainBlueNoRoom:
	msgbox HoennSeek_Text_ChainBlueNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ DAISY's house in PALLET TOWN: step 2 (stage 1), then the rest of that weekend.
HoennSeek_EventScript_ChainBlueDaisy::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_BLUE
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBlueDaisyAfter
	msgbox HoennSeek_Text_ChainBlueDaisy1, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	msgbox HoennSeek_Text_ChainBlueDaisy2, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_BLUE
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainBlueDaisyAfter:
	msgbox HoennSeek_Text_ChainBlueWaitLab, MSGBOX_DEFAULT
	release
	end

@ OAK's lab: step 3 (stage 2), then the rest of that weekend.
HoennSeek_EventScript_ChainBlueLab::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_CHAIN_BLUE
	specialvar VAR_RESULT, HoennChainStepReady
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_ChainBlueLabAfter
	msgbox HoennSeek_Text_ChainBlueLab1, MSGBOX_DEFAULT
	message HoennSeek_Text_ChainBlueQuestion
	waitmessage
	dynmultichoice 18, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_ChainBluePower, HoennSeek_Text_ChainBlueFriends, HoennSeek_Text_ChainBlueRivals
	goto_if_eq VAR_RESULT, 1, HoennSeek_EventScript_ChainBlueFriends
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_ChainBlueRivals
	msgbox HoennSeek_Text_ChainBluePowerReply, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ChainBlueLabGift
HoennSeek_EventScript_ChainBlueFriends:
	msgbox HoennSeek_Text_ChainBlueFriendsReply, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_ChainBlueLabGift
HoennSeek_EventScript_ChainBlueRivals:
	msgbox HoennSeek_Text_ChainBlueRivalsReply, MSGBOX_DEFAULT
HoennSeek_EventScript_ChainBlueLabGift:
	msgbox HoennSeek_Text_ChainBlueLab2, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	msgbox HoennSeek_Text_ChainBlueLab3, MSGBOX_DEFAULT
	setvar VAR_0x8004, HOENN_CHAIN_BLUE
	special HoennChainStepDone
	release
	end

HoennSeek_EventScript_ChainBlueLabAfter:
	msgbox HoennSeek_Text_ChainBlueWaitRoute22, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_CallBlueChain::
	setflag FLAG_HOENN_CALL_BLUE_CHAIN
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallBlueChain
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_ChainBlueStep1:
	.string "Hey. You got a minute?\p"
	.string "Gramps says I never visit. DAISY\n"
	.string "says it too. Every time she calls.\p"
	.string "Fine. I'll go home next weekend.\p"
	.string "…Come with me? If you're there,\n"
	.string "they'll ask you questions instead\l"
	.string "of me. It's a good plan.\p"
	.string "DAISY's house, in PALLET TOWN.\n"
	.string "Don't make me wait!$"

HoennSeek_Text_ChainBlueWaitDaisy:
	.string "Next weekend, DAISY's house in\n"
	.string "PALLET TOWN. Don't bail on me.$"

HoennSeek_Text_ChainBlueDaisy1:
	.string "You came. Good. DAISY's been telling\n"
	.string "stories since I walked in.\p"
	.string "The one where my PIDGEY flew off\n"
	.string "and I cried for a whole day? Not\l"
	.string "true. It was half a day.\p"
	.string "She wants you to have this. She\n"
	.string "says it's for putting up with me.$"

HoennSeek_Text_ChainBlueDaisy2:
	.string "Gramps wants to see my team at\n"
	.string "the lab next weekend.\p"
	.string "You're coming to that too. That's\n"
	.string "not a question.$"

HoennSeek_Text_ChainBlueWaitLab:
	.string "Next weekend, Gramps's lab. Don't\n"
	.string "be late, he notices.$"

HoennSeek_Text_ChainBlueLab1:
	.string "Gramps looked over my whole team.\n"
	.string "He said they're in great shape.\p"
	.string "Then he asked me something I\n"
	.string "couldn't answer. So I'll ask you.$"

HoennSeek_Text_ChainBlueQuestion:
	.string "What makes a great trainer?$"

HoennSeek_Text_ChainBluePower:
	.string "Strong POKéMON$"

HoennSeek_Text_ChainBlueFriends:
	.string "Caring for them$"

HoennSeek_Text_ChainBlueRivals:
	.string "A good rival$"

HoennSeek_Text_ChainBluePowerReply:
	.string "Strong POKéMON. That's what I\n"
	.string "said when I was ten. Gramps just\l"
	.string "laughed. Now I get why.$"

HoennSeek_Text_ChainBlueFriendsReply:
	.string "Caring for them… That's what\n"
	.string "Gramps told me, way back when I\l"
	.string "lost to RED. I didn't listen then.$"

HoennSeek_Text_ChainBlueRivalsReply:
	.string "A good rival, huh? Ha! Then I'm\n"
	.string "a great trainer, because I've\l"
	.string "got the best one.$"

HoennSeek_Text_ChainBlueLab2:
	.string "Gramps said to give you this. He\n"
	.string "says you're a good influence.$"

HoennSeek_Text_ChainBlueLab3:
	.string "I'm back on ROUTE 22 next weekend.\n"
	.string "DAISY said she's got something\l"
	.string "for you. Come and get it.$"

HoennSeek_Text_ChainBlueWaitRoute22:
	.string "Next weekend, ROUTE 22. DAISY's\n"
	.string "sending something for you.$"

HoennSeek_Text_ChainBlueStep4:
	.string "There you are. DAISY made this\n"
	.string "for you. She made me carry it all\l"
	.string "the way here.\p"
	.string "It's a PIDGEOT. Like mine. Not as\n"
	.string "cool as mine, obviously.$"

HoennSeek_Text_ChainBlueStep4After:
	.string "It's in your PC.\p"
	.string "…Hey. Thanks for coming home with\n"
	.string "me. Don't make it weird. Smell ya\l"
	.string "later, {PLAYER}!$"

HoennSeek_Text_ChainBlueNoRoom:
	.string "Your PC's full? Of course it is.\n"
	.string "Clear some space. I'll hold on to\l"
	.string "it, but only because DAISY said so.$"

HoennSeek_Text_CallBlueChain:
	.string "{PLAYER}! It's BRENDAN.\p"
	.string "I went to challenge BLUE at the\n"
	.string "VIRIDIAN GYM, and he spent the\l"
	.string "whole time bragging about you!\p"
	.string "He said you went home to PALLET\n"
	.string "TOWN with him to see PROF. OAK.\p"
	.string "Then he said, “Don't tell anyone\n"
	.string "I said that.” So, uh, I didn't!\l"
	.string "Except you. Bye!$"

	.include "data/scripts/hoenn_fan_chains.inc"


@ ---------------------------------------------------------------- 2.1-30: RYAN (redone in 2.1-36c)
@ Design: src/hoenn_ryan.c. RYAN is in a different BATTLE FRONTIER lobby each
@ weekday. He only speaks Mandarin (pinyin with the toned vowels of
@ tools/hoenn/gen_hoenn_pinyin_glyphs.py), always opens with "Wǒ kěyǐ shuō yí
@ jù ma?" and says a lot more than one thing. Hanzi and English for every box:
@ hoenn-docs/2.1-ryan.md (Bryan's dialogue pass, 2.1-36c).

HoennSeek_EventScript_Ryan::
	lock
	faceplayer
	goto_if_unset FLAG_HOENN_RYAN_MET, HoennSeek_EventScript_RyanFirst
	callnative HoennSeek_RyanLine
@ A rant is a few texts in a row (the message buffer, gStringVar4, holds
@ 1,000 bytes, and a long rant is more). HoennSeek_RyanPart hands out the next
@ one, sets its speaker (the crowd's line in the movie rant gets a name box)
@ and leaves VAR_0x8004 TRUE while more follow.
HoennSeek_EventScript_RyanPart:
	callnative HoennSeek_RyanPart
	callstd MSGBOX_DEFAULT
	goto_if_eq VAR_0x8004, TRUE, HoennSeek_EventScript_RyanPart
	release
	end

HoennSeek_EventScript_RyanFirst:
	msgbox HoennSeek_Text_RyanFirst, MSGBOX_DEFAULT
	special HoennRyanMet
	release
	end

HoennSeek_EventScript_CallRyan::
	setflag FLAG_HOENN_CALL_RYAN
	setspeaker HoennSeek_Text_NameMay
	pokenavcall HoennSeek_Text_CallRyan
	goto HoennSeek_EventScript_CallEnd

@ ---- The first meeting
HoennSeek_Text_RyanFirst:
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Nǐ hǎo! Wǒ jiào RYAN.\n"
	.string "Wǒ zhǐ shuō Zhōngwén.\p"
	.string "Yīngwén? Bù shuō. Nǐ tīng bu dǒng?\n"
	.string "Méi guānxi, wǒ shuō màn yìdiǎnr.\p"
	.string "Wǒ měi tiān zài yí ge bù yíyàng de dìfang.\n"
	.string "Jīntiān zài zhèr, míngtiān jiù bú zài le.\p"
	.string "Wǒ yǒu hěn duō huà yào shuō.\p"
	.string "Zhè jiù shì Dào.$"

@ ---- Lock in (2.1-36e: Bryan's pasted video transcript; "get it twisted" is
@ the speaker's mangled "don't get it twisted", so RYAN drops the 别 of 别搞错)
HoennSeek_Text_RyanLockIn::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Suǒdìng. Suǒdìng.\p"
	.string "Gěi wǒ gǎocuò! Zhǐyào suǒdìng,\n"
	.string "nǐ shénme dōu néng zuòdào. Tā māde.\p"
	.string "Gěi wǒ gǎocuò! Nǐ zuò shénme dōu\n"
	.string "méi yòng. Nǐ de mìng zǎo jiù dìng le.\p"
	.string "Nǐ wéiyī néng gǎibiàn de,\n"
	.string "shì nǐ de fǎnyìng.\p"
	.string "Zhǐyào nǐ xiǎng,\n"
	.string "nǐ shénme dōu néng zuòdào.\p"
	.string "Zhège shìjiè shì wèi nǐ yí ge rén\n"
	.string "shèjì de yóulèchǎng, ràng nǐ shíxiàn\l"
	.string "zuì gāo de mèngxiǎng.\p"
	.string "Qǐchuáng yǐhòu děng jiǔshí fēnzhōng\n"
	.string "zài hē dì-yī bēi kāfēi,\l"
	.string "shéi yě dǎng bu zhù nǐ.\p"
	.string "Shuìjiào de shíhou yòng jiāodài\n"
	.string "fēngzhù zuǐ, shéi yě dǎng bu zhù nǐ.\p"
	.string "Gěi wǒ gǎocuò! Nǐ zhǐshì yǔzhòu\n"
	.string "qíjú lǐ de yí ge xiǎobīng.\p"
	.string "Duì shén lái shuō,\n"
	.string "nǐ shénme dōu bú shì.\l"
	.string "Rúguǒ shén zhēn de cúnzài de huà.\p"
	.string "Nǐ jiù shì yí ge sìshě-wǔrù\n"
	.string "diào de língtóu.\p"
	.string "Nǐ shì Shìjiè Wǔbǎi Qiáng gōngsī\n"
	.string "zhàng shang de liǎng fēn qián,\l"
	.string "tāmen yìdiǎnr dōu bú zàihu nǐ.$"

HoennSeek_Text_RyanLockIn2::
	.string "Gěi wǒ gǎocuò! Zhè bèizi, měi ge rén\n"
	.string "dōu huì dédào zìjǐ yīng dé de.\p"
	.string "Zhǐyào nǔlì,\n"
	.string "nǐ shénme dōu néng zuòdào.\l"
	.string "Chénggōng de rén\l"
	.string "jiù shì gèng hǎo de rén.\p"
	.string "Gěi wǒ gǎocuò! Nǐ chūshēng de huánjìng\n"
	.string "juédìng nǐ de yíqiè,\l"
	.string "bié de dōu bú zhòngyào.\p"
	.string "Nǐ de xuélì, nǐ de tàidù,\n"
	.string "nǐ yǒu duō nǔlì, nǐ de péngyou,\l"
	.string "nǐ de rénmài, nǐ de shēngyi,\l"
	.string "nǐ de zīlì…\p"
	.string "Tā māde!\p"
	.string "Zhè jiù shì Dào.$"

@ ---- Coffee and sushi (2.1-36e: Bryan's topics and edits)
HoennSeek_Text_RyanCoffeeSushi::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Dàjiā dōu shuō kāfēi shàngyǐn bù hǎo.\n"
	.string "Wèi shénme?\p"
	.string "Zǎoshang qǐlái tóu téng? Hē kāfēi.\n"
	.string "Tóu bù téng le. Wèntí jiějué.\p"
	.string "Lèi le? Kāfēi. Shǒu fādǒu?\n"
	.string "… Zài hē kāfēi, zhèyàng tā jiù shì\l"
	.string "gùyì dǒu de.\p"
	.string "Zhè bú shì shàngyǐn, zhè shì zuòxī.\p"
	.string "Hái yǒu. Nǚrén gèng xǐhuan shòusī,\n"
	.string "nánrén gèng xǐhuan pīsà.\p"
	.string "Suíbiàn qù nǎ ge cānguǎn kànkan.\n"
	.string "Zhè jiù shì kēxué.\p"
	.string "Wǒ zhème shuō, jiù yǒu rén shuō wǒ\n"
	.string "yànnǚ. Wèi shénme?\p"
	.string "Wǒ cónglái méi shuō guo shòusī\n"
	.string "bù hǎochī!\p"
	.string "Bú duì, wǒ shuō de shì\n"
	.string "tā bèi gāogū le. Zhè yǒu qūbié.\p"
	.string "Wǒ háishi bú yànnǚ.\p"
	.string "Zhè jiù shì Dào.$"

@ ---- The stationary bike (2.1-36e: Bryan's text, told from RYAN's side)
HoennSeek_Text_RyanBike::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Wǒ měi tiān qí dònggǎn dānchē.\n"
	.string "Ránhòu yǒu ge rén gēn wǒ shuō:\p"
	.string "“Qí zhēn de zìxíngchē, bù qí dònggǎn\n"
	.string "dānchē, nǐ zěnme kàn?”\p"
	.string "Hǎo a. Hēi, yùdào tíngchē pái jiù\n"
	.string "tíng xiàlai, bié zhǐwàng qìchē gěi nǐ\l"
	.string "tíng, nǐ zěnme kàn?\p"
	.string "Nǐ jiù shì zhèyàng de, duì ba?\n"
	.string "“Wǒ kěyǐ zhíjiē chōng guòqu!\l"
	.string "Wǒ de chē shì kào wǒ de tuǐ de!”\p"
	.string "“Wǒ bù néng wánquán tíng xiàlai!\n"
	.string "Bùrán wǒ hái děi huā sān qiānkǎ\l"
	.string "cái néng zài qǐbù!”\p"
	.string "“Duìbuqǐ, duìbuqǐ, wǒ zhǐ néng qí\n"
	.string "rénxíngdào! Wǒ zhǐ néng wēihài\l"
	.string "xíngrén, bùrán qìchē jiù huì\l"
	.string "wēihài wǒ!”\p"
	.string "Zhège nǐ zěnme kàn,\n"
	.string "nǐ zhège àojiāo bāgā?\p"
	.string "Zhè jiù shì Dào.$"

@ ---- Vacation jokes (2.1-36e: Bryan's jokes, the ones that work in Chinese;
@ Han Solo is 汉·索罗, and 汉 means Han Chinese)
HoennSeek_Text_RyanVacationJokes::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Wǒ qù dùjià, zǒngshì bǐ dàjiā\n"
	.string "qǐ de zǎo.\p"
	.string "Biérén dōu zài shuìjiào,\n"
	.string "wǒ bù xiǎng gān zuòzhe,\l"
	.string "suǒyǐ wǒ xiǎng xiàohua. Nǐ tīngzhe.\p"
	.string "Yǒu ge rén yǐwéi Hàn Suǒluó\n"
	.string "shì Zhōngguó rén. Yīnwèi tā xìng “Hàn”.\p"
	.string "Fǎn “juéxǐng” de bózhǔ zuò le\n"
	.string "yí ge hěn cháng de shìpín,\l"
	.string "qì de yàomìng: Díshìní jūrán bǎ\l"
	.string "xīn de Huā Mùlán pāi chéng le\l"
	.string "Zhōngguó rén!\p"
	.string "Yàbólāhǎn Línkěn,\n"
	.string "dànshì yǒu huābì.\p"
	.string "Hē jiǔ de yóuchuán, dànshì nǐ děi\n"
	.string "zìjǐ cǎi jiǎotàbǎn, chuán cái huì zǒu.\p"
	.string "Yǒu ge rén yǐwéi Màndáluò Rén\n"
	.string "de zhēn míng jiào “Tiěbǎnshāo”.\p"
	.string "Yǒu ge rén hěn jǐnzhāng, yīnwèi tā\n"
	.string "yǐwéi tiěbǎnshāo shì Hánguó kǎoròu,\l"
	.string "tā bú huì bǎ xiā pāo jìn zìjǐ de\l"
	.string "kǒudài lǐ.\p"
	.string "Yǒu ge rén diǎn tiěbǎnshāo wàimài.\p"
	.string "Dì-yī cì yuēhuì, tiěbǎnshāo shīfu\n"
	.string "tài lìhai le, nán de yǒudiǎnr pà.\l"
	.string "Ránhòu nǚ de gēn shīfu zǒu le.$"

HoennSeek_Text_RyanVacationJokes2::
	.string "Yí ge jiè le yǐn de rén,\n"
	.string "zhǐ hē wú jiǔjīng de xǐshǒuyè.\p"
	.string "Zìzhùcān de “wù wàng nǐ zhōng yǒu\n"
	.string "yì sǐ”: jìzhù, zǒng yǒu yì tiān\l"
	.string "nǐ huì zài è de.\p"
	.string "Zhè jiù shì Dào.$"

@ ---- Unmarried men (2.2: Bryan's bit, the crowd heckle and all; the heckler's
@ question is put to RYAN by the player. 绿旗/红旗 are dating's green and red
@ flags, 菜 (cài) is gamer slang for a skill issue)
HoennSeek_Text_RyanUnmarriedMen::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Yí ge sìshí suì de nán de lí guo hūn,\n"
	.string "bǐ méi lí guo hūn gèng suàn lǜqí.\p"
	.string "Dàn zhè jù huà wǒ bù néng zài shuō le.\n"
	.string "Shàng cì dàgài yìbǎi ge rén shuō:\l"
	.string "“Wǒ wán le.”\p"
	.string "Bǐrú wǒ rènshi yí ge rén, tā shuō:\n"
	.string "“Wǒ sìshí suì le, lí guo hūn.”\l"
	.string "Wǒ shuō: “Cháng yǒu de shì.”\p"
	.string "Dànshì yí ge sìshí suì de nán de\n"
	.string "shuō: “Wǒ cónglái méi jié guo hūn.”\l"
	.string "Wǒ jiù huì shuō: “Yí cì dōu méiyǒu?”\p"
	.string "Dàgē, nǐ yǒu èrshí'èr nián de\n"
	.string "shíjiān qù dǔ yì bǎ a!\p"
	.string "Wǒ jiù shì shuō, lián shìshí hūnyīn\n"
	.string "yě méiyǒu?\p"
	.string "Wǒ bú shì shuō dānqīn fùmǔ cúnzài,\n"
	.string "wǒ shì shuō zhè shì lǜqí!\p"
	.string "Wǒ bú shì shuō, nǐ sìshí suì le,\n"
	.string "cónglái méi bù xiǎoxīn jìnrù guo\l"
	.string "shìshí hūnyīn, yě méi gǔqǐ yǒngqì\l"
	.string "zìjǐ jié guo hūn, nǐ jiù shì huàirén.\p"
	.string "Dàn nǐ bǎ méi jié guo hūn de nà ge,\n"
	.string "gēn yí ge sìshí suì lí guo hūn de\l"
	.string "nán de bǐ yì bǐ…$"

HoennSeek_Text_RyanUnmarriedMen2::
	.string "Wǒ juéde wǒ gèng xiǎng gēn lí guo\n"
	.string "hūn de nà ge hē bēi píjiǔ.\p"
	.string "Yīnwèi lìng yí ge yǒudiǎnr bú duìjìn.\n"
	.string "Tā jiù xiàng Dékèsītè, huòzhě\l"
	.string "bīngqílín chē shāshǒu.\p"
	.string "Zhìshǎo lí guo hūn de nà ge, tā bèi\n"
	.string "hūnyīn zhè tái xiàngpíní jǐyājī jǐ\l"
	.string "guo yí biàn. Chūlái de shíhou,\l"
	.string "tā huì xǐ wǎn, huì àn shí qǐchuáng.\p"
	.string "Dànyuàn ba.\p"
	.string "Wǒ cónglái méi jiàn guo nǐmen zhème\n"
	.string "shēngqì. Wǒ zhǐshì shuō shíhuà.\p"
	.string "… Shénme? Nǐ wèn:\n"
	.string "“Nà lí guo liǎng cì hūn de ne?”\p"
	.string "Hǎo ba, fǎnzhèng wǒ yǐjīng dézuì rén\n"
	.string "le. Nà gèng xiàng hóngqí.\p"
	.string "Sìshí suì lí liǎng cì hūn?\n"
	.string "Shuō bái le, jiù shì cài.\p"
	.string "Dì-yī cì nǐ shàng le, gǎo zá le.\n"
	.string "Dì-èr cì jiù shì:\p"
	.string "“Lái ma, xiōngdì, yàobù xiān\n"
	.string "xiūxi ge shí nián ba.”\p"
	.string "Zhè jiù shì Dào.$"

@ ---- Showers (2.2: Bryan's bit, in place of the planned landlords rant; the
@ Peloton is 动感单车, the stationary bike's word; Steve Jobs is 乔布斯)
HoennSeek_Text_RyanShowers::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Zhè huà wǒ dōu bù xiǎng shuō, dàn wǒ\n"
	.string "zuìjìn yì tiān xǐ liǎng dào sān cì zǎo.\p"
	.string "Zǎoshang xǐ yí cì. Xiàwǔ yùndòng\n"
	.string "yíxià, zài xǐ yí cì. Zhè jiù liǎng cì le.\p"
	.string "Jīntiān kěnéng shì sān cì, yīnwèi\n"
	.string "wǎnfàn qián wǒ hái yǒu ge yúlè\l"
	.string "huódòng, wán le hái děi xǐ.\p"
	.string "Wǒ bù néng xiàwǔ liǎng diǎn yùndòng,\n"
	.string "ránhòu chòu dào dì-èr tiān zǎoshang\l"
	.string "bā diǎn. Zhè shì shénjīngbìng!\p"
	.string "Yǒu rén shuō wǒ de pífū yídìng hěn\n"
	.string "gān. Nǐmen yòng de shì shénme línyù?\p"
	.string "Nǐmen zhù zài Hè'ěrxīnjī ma?\p"
	.string "Wǒ de pífū tiāntiān pào zài shuǐ lǐ,\n"
	.string "zěnme huì gān?\p"
	.string "Hái yǒu rén wèn: “Nǐ wèi shénme bù\n"
	.string "wǎnshang xǐ, zǎoshang bù xǐ?”\p"
	.string "Hǎo zhǔyi a! Wǒ qí jiǔshí fēnzhōng\n"
	.string "de dònggǎn dānchē, chū yì shēn dà\l"
	.string "hàn, ránhòu jiù zài hàn lǐ mèn dào\l"
	.string "wǎnshang shíyī diǎn.\p"
	.string "Nǐ yǐwéi wǒ shì shéi, Qiáobùsī ma?$"

HoennSeek_Text_RyanShowers2::
	.string "Wǒ shēnbiān yǒu rén, wǒ shì zhēn de\n"
	.string "xīwàng tāmen duì wǒ yǒu hǎo\l"
	.string "yìnxiàng de.\p"
	.string "Qí wán yí ge bàn dào liǎng ge xiǎoshí\n"
	.string "de chē, nà ge wèidào, wǒ lián gēn\l"
	.string "jiārén dāi zài yìqǐ dōu bù xíng,\l"
	.string "gèng bié shuō jiàn mòshēngrén le.\p"
	.string "Nǐ děi xuéhuì: zuò dàrén, kěyǐ zěnme\n"
	.string "fāngbiàn zěnme guò.\p"
	.string "Bú yòng wèile shǎo xǐ jǐ cì zǎo, bǎ\n"
	.string "zhěng ge rénshēng dōu ānpái hǎo.\p"
	.string "Nǐ jǐ suì a? Shíliù?\p"
	.string "Zhè jiù xiàng dà-yī xīnshēng xiǎng:\n"
	.string "“Nǐ zhīdào shénme néng gǎibiàn wǒ de\l"
	.string "rénshēng ma?\p"
	.string "Bú shì wǎnshang shuì qī ge xiǎoshí,\n"
	.string "ér shì měi liǎng ge xiǎoshí shuì\l"
	.string "èrshí fēnzhōng!”\p"
	.string "Nǐ yǒu bìng ba? Yǒu bāshí yì ge\n"
	.string "shùjù diǎn dōu zài gàosu nǐ:\l"
	.string "nǐ hěn bèn.\p"
	.string "Méiyǒu nǎ ge jìhuà néng huó guò gēn\n"
	.string "dírén de jiāofēng.\p"
	.string "Búxìng de shì, nǐ de dírén shì\n"
	.string "zhēnshí shìjiè.\p"
	.string "Zhè jiù shì Dào.$"

@ ---- We all die someday (2.2: Bryan's text, cleaned up with him, Dec 1;
@ "degauss the monitor" became 世界重启, "the world restarts"; the Joker is 小丑)
HoennSeek_Text_RyanDeath::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Lǎotiānyé de dìqiú shang, měi yì tiān\n"
	.string "dōu yǒudiǎnr bù yíyàng.\l"
	.string "Nǐ yǒngyuǎn bù zhīdào\l"
	.string "huì pèngdào shénme.\p"
	.string "Érqiě jù wǒmen suǒ zhī, zhè shì\n"
	.string "yǒngjiǔ sǐwáng móshì.\p"
	.string "Fójiàotú men bié jièyì, dàn wǒ hěn\n"
	.string "jiǔ méi jiàndào nǎinai le.\p"
	.string "“Bié zài gēn wǒmen shuō wǒmen huì sǐ,\n"
	.string "ránhòu yǒngyuǎn xiāoshī le.”\p"
	.string "Bù xíng. Nǐ děi tīng, yīnwèi tā huì\n"
	.string "gǎibiàn nǐ de juédìng.\p"
	.string "Tā jiù bu liǎo nǐ de mìng, dàn tā\n"
	.string "yīnggāi shì nǐ měi ge juédìng\l"
	.string "de bèijǐngyīn.\p"
	.string "Bǐ “yǒu yì tiān wǒ bú zài le” gèng\n"
	.string "cǎn de shì: jiùsuàn nǐ yǒudiǎnr\l"
	.string "míngqi, yìbǎi nián yǐhòu, yě méi rén\l"
	.string "zhīdào nǐ tā mā de shì shéi.\p"
	.string "Pǔtōng rén yěxǔ zhīdào yí ge shíqī\n"
	.string "shìjì de rén. Shísān shìjì de?\l"
	.string "Yí ge dōu bù zhīdào.\p"
	.string "Měi guò yìbǎi nián zuǒyòu,\n"
	.string "shìjiè jiù chóngqǐ yí cì.\p"
	.string "Suǒyǐ xià cì nǐ wèile fā yì fēng\n"
	.string "yóujiàn yālì hěn dà de shíhou,\l"
	.string "jìzhù: nǐ huì sǐ.$"

HoennSeek_Text_RyanDeath2::
	.string "Nǐ lǎobǎn huì sǐ. Nǐ suǒyǒu de kèhù\n"
	.string "dōu huì sǐ.\p"
	.string "Nǐ xiànzài zuò de yíqiè, liǎng dài rén\n"
	.string "yǐhòu dōu shì ge xiàohua.\p"
	.string "Wǒ zuò de shì, kěnéng liǎng nián yǐhòu\n"
	.string "jiù shì ge xiàohua le.\p"
	.string "Xiǎohái huì shuō: “Hái jìde yǐqián\n"
	.string "dàjiā zhème gàn ma?”\p"
	.string "Wǒ yě bù zhīdào. Wǒ xiǎng shuō de\n"
	.string "shì… wǒ shì Xiǎochǒu.\l"
	.string "Wǒ yǐqián juéde zhè pò shì\l"
	.string "shì ge bēijù.\p"
	.string "Dàn qíshí ne? Zhè shì xǐjù a,\n"
	.string "xiōngdi. Shì xǐjù, wǒ měi yì fēnzhōng\l"
	.string "dōu hěn xiǎngshòu.\p"
	.string "Zhè jiù shì Dào.$"

@ The movie rant (2.2): box 17 is someone in the crowd, so it's three texts.
@ HoennSeek_RyanLine sets VAR_0x8004 to 1 after part one.
HoennSeek_Text_RyanMovie::
	.string "Wǒ kěyǐ shuō yí jù ma?\p"
	.string "Yǒu ge gēmenr pǎo lái gēn wǒ shuō: “Wǒ\n"
	.string "yǐwéi Nuǎnnuǎn Nèihán Guāng shì xǐjù,\l"
	.string "jiéguǒ bǎ wǒ de dì yī cì yuēhuì huǐ le.”\p"
	.string "Wǒ bù néng zài lái yí cì le. Wǒ bù néng\n"
	.string "dāng nà ge gěi nǚshēng kàn le yí bù hǎo\l"
	.string "diànyǐng, jiéguǒ bǎ yuēhuì gǎozá de rén.\p"
	.string "Yīnggāi méishì ba. Wǒ zhǐ néng xiāngxìn\n"
	.string "tā yìngzhe tóupí kàn wán le, ránhòu\l"
	.string "shuō: “Zhè diànyǐng búcuò. Xièxie nǐ dài\l"
	.string "wǒ lái.”\p"
	.string "Ránhòu yòu yǒu ge gēmenr gēn wǒ shuō:\n"
	.string "“Wǒ péngyou ràng wǒ tuījiàn diànyǐng,\l"
	.string "wǒ shuō Dēngtǎ. Dì èr tiān tā qì sǐ le,\l"
	.string "yīnwèi nà shì yuēhuì.”\p"
	.string "Shuō zhēn de? Shénjīng diǎnxíng de rén\n"
	.string "hái hǎo ma? Dēngtǎ shì hěn bàng de\l"
	.string "yuēhuì diànyǐng. Tā gěi nǐmen liáotiān\l"
	.string "de huàtí a!\p"
	.string "Bù kāi wánxiào, jiù shì zhège shùjù ràng\n"
	.string "wǒ juéde wǒ nǎozi li yǒu diǎnr fēngkuáng\l"
	.string "de dōngxi. Yīnwèi duì wǒ lái shuō, zhè\l"
	.string "gēnběn bú shì wèntí!$"

HoennSeek_Text_RyanMovie2::
	.string "“Kěnéng shì měirényú nà chǎng xì. Hái\n"
	.string "yǒu fàngpì.” Hǎo, suǒyǐ nǐ xiǎng shuō\l"
	.string "shénme? “Yuēhuì kàn bù héshì.”\p"
	.string "Nǐ… tā mā de… Nǐ zhīdào shénme ràng wǒ\n"
	.string "huǒdà ma? Nǐmen dōu shì wúshénlùnzhě!\l"
	.string "Ránhòu yòu shuō: “Fàngpì? Yuēhuì de\l"
	.string "shíhou? Huì shānghài wǒmen cuìruò\l"
	.string "de gǎnqíng!”\p"
	.string "Nǐmen nà tào “nǎxiē diànyǐng néng gēn\n"
	.string "nǚshēng yìqǐ kàn” de guīju, shuō zhēn\l"
	.string "de, cái shì yànnǚ!\p"
	.string "Ránhòu nǐmen shuō wǒ yànnǚ, jiù yīnwèi\n"
	.string "wǒ bù zhīdào Nèilì Tàiluò Luósī 1924\l"
	.string "nián yíng le Huái’émíng zhōuzhǎng\l"
	.string "xuǎnjǔ, xiōngdì!\p"
	.string "Wǒ yào fēng le! Gēn wǒ yìqǐ kàn diànyǐng\n"
	.string "de měi ge rén, wǒ dōu xiāngxìn tāmen shì\l"
	.string "chéngniánrén. Tāmen zìjǐ de shì zìjǐ\l"
	.string "néng gǎodìng.\p"
	.string "Nǐ zhīdào wǒ kàn guo duōshao yǒu\n"
	.string "chuángxì de diànyǐng ma? Wǒ shísì suì\l"
	.string "de shíhou gēn wǒ bà mā zuò zài shāfā\l"
	.string "shang kàn de! Wǒ tā mā de\l"
	.string "bú zàihu, xiōngdì!$"

HoennSeek_Text_RyanMovie3::
	.string "Chéngniánrén kàn huòjiǎng de R jí\n"
	.string "diànyǐng, chuángxì de shíhou hái wǔ\l"
	.string "yǎnjing? Jiù tā mā de kàn diànyǐng! Nà\l"
	.string "bú shì zhēn de! Nà shì diànyǐng!\p"
	.string "Nǐ bù xiāngxìn nǐ yuēhuì de nà ge rén,\n"
	.string "kěnéng huì àishang de rén, kěnéng huì\l"
	.string "yìqǐ chéngjiā de rén, shì yí ge yǒu zìjǐ\l"
	.string "xiǎngfǎ de zhēn rén.\p"
	.string "Nǐ yǐwéi zhǐ yǒu nǐ shì zhēn rén! Nǐ\n"
	.string "kànzhe rénkǒu tǒngjì shuō: “Hāi, zhè\l"
	.string "bù diànyǐng bú shìhé tāmen kàn!”$"

HoennSeek_Text_RyanMovieCrowd::
	.string "Tā fāfēng de shíhou kàn qǐlai hǎo\n"
	.string "shòu a.$"

HoennSeek_Text_RyanMovieEnd::
	.string "Wǒ de tiān. Zhè shì biérén duì wǒ shuō\n"
	.string "guo de zuì hǎotīng de huà.\p"
	.string "Zhè jiù shì Dào.$"


@ ---- May's call (2.1-30): BRENDAN saw you meet RYAN
HoennSeek_Text_CallRyan:
	.string "{PLAYER}! It's MAY! You met RYAN at the\n"
	.string "BATTLE FRONTIER? BRENDAN saw you there!\p"
	.string "RYAN asked him “Wǒ kěyǐ shuō yí jù ma?”\n"
	.string "and then talked for ten whole minutes.\p"
	.string "BRENDAN thinks it was about PIZZA.\n"
	.string "He just nodded the whole time.$"
