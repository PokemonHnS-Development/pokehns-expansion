@ Hoenn & Seek 2.1, lane A (hoenn-docs/lanes/2.1-lanes.md; status in 2.1-lane-a.md).
@ Lane A's 2.1 scenes, phone calls and texts go in this file (or a new
@ data/scripts/hoenn_*.inc of its own). C code: src/hoenn_2_1_lane_a.c.

@ ---------------------------------------------------------------- event calls

@ The PokéGear event-call switch falls through 2.0's lanes, then 2.1's lane A,
@ then 2.1's lane B. Add one case per call:
@ 	case HOENN_CALL_X, HoennSeek_EventScript_CallX
HoennSeek_EventScript_PhoneEvent21LaneA::
	switch VAR_0x8004
	case HOENN_CALL_JOURNAL_JOHTO, HoennSeek_EventScript_CallJournalJohto @ 2.1-06
	case HOENN_CALL_JOURNAL_KANTO, HoennSeek_EventScript_CallJournalKanto
	case HOENN_CALL_JOURNAL_HOENN, HoennSeek_EventScript_CallJournalHoenn
	case HOENN_CALL_NEIGHBOR_BADGE4, HoennSeek_EventScript_CallNeighborBadge4
	case HOENN_CALL_NEIGHBOR_CHAMPION, HoennSeek_EventScript_CallNeighborChampion
	case HOENN_CALL_NEIGHBOR_KANTO2, HoennSeek_EventScript_CallNeighborKanto2
	case HOENN_CALL_NEIGHBOR_KANTO6, HoennSeek_EventScript_CallNeighborKanto6
	case HOENN_CALL_NEIGHBOR_WALLACE, HoennSeek_EventScript_CallNeighborWallace
	case HOENN_CALL_DAN, HoennSeek_EventScript_CallDan @ 2.1-31 (hoenn_dan.inc)
	case HOENN_CALL_MEDIUMS, HoennSeek_EventScript_CallMediums @ Nov 29 (hoenn_ev_editor.inc)
	case HOENN_CALL_MAVIS, HoennSeek_EventScript_CallMavis @ Nov 29 (hoenn_move_tutor.inc)
	goto HoennSeek_EventScript_PhoneEvent21LaneB @ lane B's 2.1 calls (hoenn_2_1_lane_b.inc)

@ ==== 2.1-05: the SEEKER'S JOURNAL ====
@ Since 2.1-06b the journal is a POKéGEAR page (src/hoenn_journal_page.c), not
@ a key item: Elm's aide adds it, and the JOURNAL button shows once
@ FLAG_HOENN_GOT_SEEKERS_JOURNAL is set.

@ Elm's aide (NewBarkTown_Lab_hns): the first thing she does once you have a
@ Johto badge is hand over the journal. Called first by her hint wrapper
@ (npc_hints.json "first"), so it ends the talk when it gives the journal and
@ returns otherwise. Elm's escapee call (hoenn_phone.inc) sends you to her.
HoennSeek_EventScript_ElmAideJournal::
	goto_if_unset FLAG_BADGE01_GET, HoennSeek_EventScript_ElmAideJournalReturn
	goto_if_set FLAG_HOENN_GOT_SEEKERS_JOURNAL, HoennSeek_EventScript_ElmAideJournalReturn
	lock
	faceplayer
	msgbox HoennSeek_Text_ElmAideJournal, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GOT_SEEKERS_JOURNAL
	playfanfare MUS_HG_OBTAIN_KEY_ITEM
	message HoennSeek_Text_ElmAideJournalAdded
	waitfanfare
	waitmessage
	msgbox HoennSeek_Text_ElmAideJournalHowTo, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_ElmAideJournalReturn::
	return

@ 2.2.1 (Brock's v2.2 playtest: "the journal is too easy to miss"): she no
@ longer waits to be talked to. Once you have a Johto badge and no journal,
@ entering the lab puts her by the door (OnTransition calls the arm), and on
@ the first frame she spots you and walks up to hand it over. VAR_TEMP_5 = 1
@ while she's waiting (NewBarkTown_Lab_hns's OnFrame table). Talking to her
@ still works the old way (ElmAideJournal above), e.g. after a warp in.
HoennSeek_EventScript_ElmAideJournalArm::
	goto_if_unset FLAG_BADGE01_GET, HoennSeek_EventScript_ElmAideJournalReturn
	goto_if_set FLAG_HOENN_GOT_SEEKERS_JOURNAL, HoennSeek_EventScript_ElmAideJournalReturn
	goto_if_lt VAR_NEWBARKTOWN_LABSTATE, 6, HoennSeek_EventScript_ElmAideJournalReturn
	setobjectxyperm LOCALID_AIDE2, 6, 10
	setobjectmovementtype LOCALID_AIDE2, MOVEMENT_TYPE_FACE_DOWN
	setvar VAR_TEMP_5, 1
	return

HoennSeek_EventScript_ElmAideJournalWalkUp::
	lockall
	setvar VAR_TEMP_5, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 6, HoennSeek_EventScript_ElmAideJournalWalkUpEnd
	goto_if_ne VAR_0x8005, 12, HoennSeek_EventScript_ElmAideJournalWalkUpEnd
	playse SE_PIN
	applymovement LOCALID_AIDE2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AIDE2, HoennSeek_Movement_ElmAideToDoor
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	msgbox HoennSeek_Text_ElmAideJournal, MSGBOX_DEFAULT
	setflag FLAG_HOENN_GOT_SEEKERS_JOURNAL
	playfanfare MUS_HG_OBTAIN_KEY_ITEM
	message HoennSeek_Text_ElmAideJournalAdded
	waitfanfare
	waitmessage
	msgbox HoennSeek_Text_ElmAideJournalHowTo, MSGBOX_DEFAULT
	closemessage
	setobjectmovementtype LOCALID_AIDE2, MOVEMENT_TYPE_WANDER_AROUND
HoennSeek_EventScript_ElmAideJournalWalkUpEnd:
	releaseall
	end

HoennSeek_Movement_ElmAideToDoor:
	walk_down
	step_end

HoennSeek_Text_ElmAideJournal:
	.string "Oh, {PLAYER}! Congratulations on\n"
	.string "your first BADGE!\p"
	.string "PROF. BIRCH's lab in HOENN made\n"
	.string "their field notes into a notebook\l"
	.string "for TRAINERS, and sent us one.\p"
	.string "The PROF. wants you to have it.\n"
	.string "Let me add it to your POKéGEAR!$"

HoennSeek_Text_ElmAideJournalAdded:
	.string "{PLAYER} added the SEEKER'S\n"
	.string "JOURNAL to the POKéGEAR!$"

HoennSeek_Text_ElmAideJournalHowTo:
	.string "You'll hear about all sorts of\n"
	.string "rare POKéMON on your travels.\p"
	.string "Whenever someone tells you about\n"
	.string "something strange, it goes in\l"
	.string "the JOURNAL.\p"
	.string "Once you've seen it for yourself,\n"
	.string "it's written up as found.\p"
	.string "Open your POKéGEAR and pick\n"
	.string "JOURNAL to read it!$"

@ ==== 2.1-06: the SEEKER'S JOURNAL's rewards ====
@ When a region's page is all found, its professor calls (Hoenn21LaneADueCall,
@ src/hoenn_2_1_lane_a.c) and gives a doll at the lab: Elm a CELEBI DOLL, Oak a
@ MEW DOLL, Birch a JIRACHI DOLL (2.1 plan, round 5). The gift doesn't wait
@ for the call: talk to the professor any time once the page is done. Elm's
@ and Oak's objects run the wrappers below (map.json swaps), which fall back
@ to HnS's own scripts; Birch's script calls HoennSeek_EventScript_BirchJournal
@ first. Each professor knows because Oak reads your POKéDEX data and phones
@ the other two (as his weekly calls with Birch already say).

HoennSeek_EventScript_CallJournalJohto::
	setflag FLAG_HOENN_CALL_JOURNAL_JOHTO
	setspeaker HoennSeek_Text_NameElm
	pokenavcall HoennSeek_Text_CallJournalJohto
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallJournalKanto::
	setflag FLAG_HOENN_CALL_JOURNAL_KANTO
	setspeaker HoennSeek_Text_NameOak
	pokenavcall HoennSeek_Text_CallJournalKanto
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallJournalHoenn::
	setflag FLAG_HOENN_CALL_JOURNAL_HOENN
	setspeaker HoennSeek_Text_NameBirch
	pokenavcall HoennSeek_Text_CallJournalHoenn
	goto HoennSeek_EventScript_CallEnd

HoennSeek_EventScript_ElmJournal::
	call HoennSeek_EventScript_JennyMention_SENTRET_0 @ 2.3 P11: OFFICER JENNY phoned him
	call HoennSeek_EventScript_ElmJournalDoll
	goto NewBarkTown_Lab_EventScript_Elm
HoennSeek_EventScript_ElmJournalDoll:
	goto_if_set FLAG_HOENN_JOURNAL_DOLL_JOHTO, HoennSeek_EventScript_JournalDollReturn
	setvar VAR_0x8004, HOENN_JOURNAL_PAGE_JOHTO
	specialvar VAR_RESULT, HoennJournalPageDone
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JournalDollReturn
	lock
	faceplayer
	msgbox HoennSeek_Text_ElmJournalDoll, MSGBOX_DEFAULT
	givedecoration DECOR_CELEBI_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JournalDollNoRoom
	setflag FLAG_HOENN_JOURNAL_DOLL_JOHTO
	setflag FLAG_HOENN_CALL_JOURNAL_JOHTO
	msgbox HoennSeek_Text_ElmJournalDollAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_OakJournal::
	call HoennSeek_EventScript_OakJournalDoll
	goto PalletTown_Lab_EventScript_Oak
HoennSeek_EventScript_OakJournalDoll:
	goto_if_set FLAG_HOENN_JOURNAL_DOLL_KANTO, HoennSeek_EventScript_JournalDollReturn
	setvar VAR_0x8004, HOENN_JOURNAL_PAGE_KANTO
	specialvar VAR_RESULT, HoennJournalPageDone
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JournalDollReturn
	lock
	faceplayer
	msgbox HoennSeek_Text_OakJournalDoll, MSGBOX_DEFAULT
	givedecoration DECOR_MEW_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JournalDollNoRoom
	setflag FLAG_HOENN_JOURNAL_DOLL_KANTO
	setflag FLAG_HOENN_CALL_JOURNAL_KANTO
	msgbox HoennSeek_Text_OakJournalDollAfter, MSGBOX_DEFAULT
	release
	end

@ Called by HoennSeek_EventScript_Birch (hoenn_arrival.inc) after faceplayer.
HoennSeek_EventScript_BirchJournal::
	goto_if_set FLAG_HOENN_JOURNAL_DOLL_HOENN, HoennSeek_EventScript_JournalDollReturn
	goto_if_unset FLAG_HOENN_RECEIVED_MUDKIP, HoennSeek_EventScript_JournalDollReturn @ his welcome and MUDKIP come first
	setvar VAR_0x8004, HOENN_JOURNAL_PAGE_HOENN
	specialvar VAR_RESULT, HoennJournalPageDone
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JournalDollReturn
	msgbox HoennSeek_Text_BirchJournalDoll, MSGBOX_DEFAULT
	givedecoration DECOR_JIRACHI_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JournalDollNoRoom
	setflag FLAG_HOENN_JOURNAL_DOLL_HOENN
	setflag FLAG_HOENN_CALL_JOURNAL_HOENN
	msgbox HoennSeek_Text_BirchJournalDollAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JournalDollNoRoom:
	msgbox HoennSeek_Text_JournalDollNoRoom, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_JournalDollReturn:
	return

HoennSeek_Text_NameOak:
	.string "PROF. OAK$"
HoennSeek_Text_NameBirch:
	.string "PROF. BIRCH$"

HoennSeek_Text_CallJournalJohto:
	.string "Hello, {PLAYER}? It's PROF. ELM!\p"
	.string "PROF. OAK was going over your\n"
	.string "POKéDEX data, and he called me.\p"
	.string "You've seen everything on the\n"
	.string "JOHTO page of your JOURNAL!\p"
	.string "Come by my lab in NEW BARK TOWN.\n"
	.string "I have something for you!$"

HoennSeek_Text_CallJournalKanto:
	.string "Hello, {PLAYER}! PROF. OAK here.\p"
	.string "I was reading your POKéDEX data\n"
	.string "just now, and what do I see?\p"
	.string "Every rumor on the KANTO page of\n"
	.string "your JOURNAL, seen for yourself!\p"
	.string "Drop by my lab in PALLET TOWN.\n"
	.string "I've put something aside for you.$"

HoennSeek_Text_CallJournalHoenn:
	.string "{PLAYER}? PROF. BIRCH here!\p"
	.string "PROF. OAK just phoned me about\n"
	.string "your POKéDEX data. Incredible!\p"
	.string "You've filled in the whole HOENN\n"
	.string "page of the JOURNAL my lab made!\p"
	.string "Come see me in LITTLEROOT TOWN.\n"
	.string "I have a little thank-you gift!$"

HoennSeek_Text_ElmJournalDoll:
	.string "ELM: {PLAYER}! The whole JOHTO\n"
	.string "page of your JOURNAL, found!\p"
	.string "When I was a boy, everyone talked\n"
	.string "about the CELEBI of ILEX FOREST.\p"
	.string "I had a doll made of it. I think\n"
	.string "it belongs in your secret base.$"

HoennSeek_Text_ElmJournalDollAfter:
	.string "ELM: Every rumor in JOHTO, seen\n"
	.string "with your own eyes. Amazing!$"

HoennSeek_Text_OakJournalDoll:
	.string "OAK: Ah, {PLAYER}! Every page of\n"
	.string "KANTO's rumors, seen for yourself!\p"
	.string "Some still say MEW is only a\n"
	.string "legend. You know better.\p"
	.string "Here, this doll is for you. Put it\n"
	.string "somewhere it can keep you company!$"

HoennSeek_Text_OakJournalDollAfter:
	.string "OAK: A TRAINER who hears a rumor\n"
	.string "and goes to see it. Wonderful!$"

HoennSeek_Text_BirchJournalDoll:
	.string "BIRCH: {PLAYER}! The whole HOENN\n"
	.string "page, found! My aides are amazed.\p"
	.string "They say JIRACHI grants wishes.\n"
	.string "Well, you granted one of mine!\p"
	.string "Here's a JIRACHI DOLL for your\n"
	.string "secret base. Thank you!$"

HoennSeek_Text_BirchJournalDollAfter:
	.string "BIRCH: Fieldwork like that is what\n"
	.string "my lab is all about!$"

HoennSeek_Text_JournalDollNoRoom:
	.string "Your PC has no room for it? Make\n"
	.string "some space and come back!$"

@ ==== 2.1-07: the daily swarm ====
@ src/hoenn_swarm.c explains it. Every TV opens with today's swarm (before the
@ forecast and the normal show; hoenn_story.inc's TV news calls this), which
@ puts it in the SEEKER'S JOURNAL as heard.
HoennSeek_EventScript_TVSwarm::
	special HoennSwarmBufferNames
	setflag FLAG_HOENN_HEARD_DAILY_SWARM
	msgbox HoennSeek_Text_TVSwarm, MSGBOX_DEFAULT
	return

@ The berry check (2.1 plan section 2). HnS's berry tree script only picks
@ (and replants the same berry): it has no planting, so Hoenn's 8 empty soil
@ patches (Routes 104, 118, 121, 123) said "not ripe yet" forever. Empty soil
@ now asks for a BERRY from the bag (berry_tree.inc's NO_BERRY case comes
@ here); the tree then grows and replants like every HnS tree. Watering stays
@ off, as in HnS (the WAILMER PAIL still has no use).
HoennSeek_EventScript_BerrySoil::
	lock
	msgbox HoennSeek_Text_BerrySoil, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_BerrySoilEnd
	special Bag_ChooseBerry
	waitstate
	goto_if_eq VAR_ITEM_ID, ITEM_NONE, HoennSeek_EventScript_BerrySoilEnd
	special HoennPlantBerryInSoil @ removes the BERRY
	bufferitemname STR_VAR_1, VAR_ITEM_ID
	msgbox HoennSeek_Text_BerryPlanted, MSGBOX_DEFAULT
HoennSeek_EventScript_BerrySoilEnd:
	release
	end

HoennSeek_Text_BerrySoil:
	.string "It's soft, loamy soil.\n"
	.string "Want to plant a BERRY?$"

HoennSeek_Text_BerryPlanted:
	.string "{PLAYER} planted one {STR_VAR_1}\n"
	.string "in the soil.$"

HoennSeek_Text_TVSwarm:
	.string "Today's POKéMON news: a swarm of\n"
	.string "{STR_VAR_1} has been spotted\l"
	.string "on {STR_VAR_2}!$"

	.include "data/scripts/hoenn_journal_texts.inc"

@ ==== 2.1-08: SILVER keeps up ====
@ src/hoenn_silver.c explains the ladder and the milestone teams. His Indigo
@ Plateau object is a hint NPC (npc_hints.json): its wrapper calls
@ SilverCelebiLine first, and its own script is IndigoSilver, which hands
@ HnS's team (tier 0) to HnS's script and plays the milestone teams itself.
HoennSeek_EventScript_IndigoSilver::
	specialvar VAR_RESULT, HoennSilverTierForScript
	goto_if_eq VAR_RESULT, 0, IndigoPlateau_EventScript_Silver
	lock
	faceplayer
	goto_if_set FLAG_DAILY_BEAT_SILVER, HoennSeek_EventScript_SilverBeatToday
	call HoennSeek_EventScript_SilverTierIntro
	call HoennSeek_EventScript_SilverBattle
	msgbox HoennSeek_Text_SilverAfter, MSGBOX_DEFAULT
	setflag FLAG_DAILY_BEAT_SILVER
	release
	end

HoennSeek_EventScript_SilverBeatToday::
	msgbox HoennSeek_Text_SilverBeatToday, MSGBOX_DEFAULT
	release
	end

@ The milestone's line (VAR_RESULT = his tier, 1-4).
HoennSeek_EventScript_SilverTierIntro::
	switch VAR_RESULT
	case 1, HoennSeek_EventScript_SilverIntro1
	case 2, HoennSeek_EventScript_SilverIntro2
	case 3, HoennSeek_EventScript_SilverIntro3
	msgbox HoennSeek_Text_SilverIntro4, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_SilverIntro1:
	msgbox HoennSeek_Text_SilverIntro1, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_SilverIntro2:
	msgbox HoennSeek_Text_SilverIntro2, MSGBOX_DEFAULT
	return
HoennSeek_EventScript_SilverIntro3:
	msgbox HoennSeek_Text_SilverIntro3, MSGBOX_DEFAULT
	return

@ HnS's Indigo battle IDs by your starter (his team is the counter-pick);
@ HoennTrainerOverride swaps in the milestone team.
HoennSeek_EventScript_SilverBattle::
	call_if_eq VAR_STARTER_MON, 0, IndigoPlateau_Silver_Battle_Cyndaquil
	call_if_eq VAR_STARTER_MON, 1, IndigoPlateau_Silver_Battle_Totodile
	call_if_eq VAR_STARTER_MON, 2, IndigoPlateau_Silver_Battle_Chikorita
	return

@ Once the Route 22 scene has played (Celebi showed you GIOVANNI and young
@ SILVER), he says what he remembered, once. Called first by his hint wrapper:
@ ends the talk when it speaks, returns otherwise.
HoennSeek_EventScript_SilverCelebiLine::
	goto_if_set FLAG_HOENN_SILVER_CELEBI_LINE, HoennSeek_EventScript_SilverCelebiReturn
	goto_if_lt VAR_ROUTE22_GIOVANNI_STATE, 2, HoennSeek_EventScript_SilverCelebiReturn
	lock
	faceplayer
	msgbox HoennSeek_Text_SilverCelebi, MSGBOX_DEFAULT
	setflag FLAG_HOENN_SILVER_CELEBI_LINE
	release
	end
HoennSeek_EventScript_SilverCelebiReturn::
	return

@ The Ever Grande POKéMON LEAGUE, after you beat WALLACE: he followed you to
@ HOENN. Same battle and daily flag as at INDIGO. The lobby's OnTransition
@ calls LeagueSilverArm.
HoennSeek_EventScript_LeagueSilverArm::
	setflag FLAG_HOENN_HIDE_SILVER_LEAGUE
	goto_if_unset FLAG_HOENN_STAMP_WALLACE, HoennSeek_EventScript_LeagueSilverArmDone
	clearflag FLAG_HOENN_HIDE_SILVER_LEAGUE
HoennSeek_EventScript_LeagueSilverArmDone:
	return

HoennSeek_EventScript_LeagueSilver::
	lock
	faceplayer
	goto_if_set FLAG_HOENN_MET_SILVER_HOENN, HoennSeek_EventScript_LeagueSilverAgain
	msgbox HoennSeek_Text_LeagueSilverMeet, MSGBOX_DEFAULT
	setflag FLAG_HOENN_MET_SILVER_HOENN
HoennSeek_EventScript_LeagueSilverAgain:
	goto_if_set FLAG_DAILY_BEAT_SILVER, HoennSeek_EventScript_SilverBeatToday
	msgbox HoennSeek_Text_LeagueSilverChallenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_LeagueSilverLater
	call HoennSeek_EventScript_SilverBattle
	msgbox HoennSeek_Text_SilverAfter, MSGBOX_DEFAULT
	setflag FLAG_DAILY_BEAT_SILVER
	release
	end
HoennSeek_EventScript_LeagueSilverLater:
	msgbox HoennSeek_Text_LeagueSilverLater, MSGBOX_DEFAULT
	release
	end

@ Brendan and May at home (hoenn_teams.inc calls this): they met him at the
@ LEAGUE. Once.
HoennSeek_EventScript_BMSilverLine::
	goto_if_set FLAG_HOENN_BM_SILVER_LINE, HoennSeek_EventScript_SilverCelebiReturn
	msgbox HoennSeek_Text_BMSilverLine, MSGBOX_DEFAULT
	setflag FLAG_HOENN_BM_SILVER_LINE
	return

HoennSeek_Text_SilverIntro1:
	.string "Hmph. So you beat the KANTO\n"
	.string "LEAGUE too.\p"
	.string "I've been training where you\n"
	.string "weren't looking.\p"
	.string "My team's new. Let's see if you\n"
	.string "can keep up!$"

HoennSeek_Text_SilverIntro2:
	.string "{PLAYER}. They say you're winning\n"
	.string "BADGES in HOENN now.\p"
	.string "Don't think I've just been\n"
	.string "standing around.\p"
	.string "My POKéMON listen to me now.\n"
	.string "Every last one. Come on!$"

HoennSeek_Text_SilverIntro3:
	.string "You beat HOENN's champion…\p"
	.string "I went there too. I found a BELDUM\n"
	.string "in a cave and raised it myself.\p"
	.string "Now it's a METAGROSS. Let's go!$"

HoennSeek_Text_SilverIntro4:
	.string "I heard you beat BRENDAN and MAY.\n"
	.string "Both at once.\p"
	.string "Everyone keeps saying your name.\n"
	.string "I'm sick of it.\p"
	.string "Today I'm the one who wins!$"

HoennSeek_Text_SilverAfter:
	.string "…I lost again.\p"
	.string "But it was closer than last time.\n"
	.string "I could feel it.\p"
	.string "Come back tomorrow. Don't you dare\n"
	.string "skip it.$"

HoennSeek_Text_SilverBeatToday:
	.string "We already battled today.\p"
	.string "My POKéMON need rest. Even I know\n"
	.string "that much now.$"

HoennSeek_Text_SilverCelebi:
	.string "…Hey. Something weird happened.\p"
	.string "I remembered a day I'd forgotten.\n"
	.string "ROUTE 22, three years ago.\p"
	.string "My father asked me what made a\n"
	.string "trainer number one.\p"
	.string "I didn't have an answer then.\n"
	.string "I think I do now.\p"
	.string "…It's my POKéMON.\n"
	.string "Don't tell anyone I said that.$"

HoennSeek_Text_LeagueSilverMeet:
	.string "…What are you looking at?\p"
	.string "Yeah, I came to HOENN. You weren't\n"
	.string "getting the strong trainers here\l"
	.string "all to yourself.\p"
	.string "You beat their champion, WALLACE?\n"
	.string "Then you're still the one I have\l"
	.string "to beat. Same as always.$"

HoennSeek_Text_LeagueSilverChallenge:
	.string "Battle me, {PLAYER}.\n"
	.string "Right here.$"

HoennSeek_Text_LeagueSilverLater:
	.string "Hmph. I'll be here.$"

HoennSeek_Text_BMSilverLine:
	.string "Oh! A red-haired trainer from\n"
	.string "JOHTO was at the POKéMON LEAGUE.\p"
	.string "He battled us both without saying\n"
	.string "a word, then asked if we knew you.\p"
	.string "Friend of yours?$"

@ ==== 2.1-09: SILVER's starter follows him ====
@ The object is spawned by src/hoenn_silver_starter.c (no template); talking
@ to it runs this through GetObjectEventScriptPointerByLocalIdAndMap.
HoennSeek_EventScript_SilverStarter::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennSilverStarterForScript
	playmoncry VAR_RESULT, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SilverStarter, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_Text_SilverStarter:
	.string "SILVER's {STR_VAR_1} gives you\n"
	.string "a long look.\p"
	.string "It doesn't stray far\n"
	.string "from its trainer.$"

@ ==== 2.1-12/14: the friend trainers ====
@ src/hoenn_friends.c explains the system. One script for all three; each
@ friend's lines are picked in C by VAR_0x8004 (friendmsg). Only the battle
@ itself needs one stub per friend (trainerbattle takes a constant).
	.macro friendmsg which:req, type=MSGBOX_DEFAULT
	callnative HoennSeek_FriendText
	.byte \which
	callstd \type
	.endm

HoennSeek_EventScript_FriendBridgette::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_FRIEND_BRIDGETTE
	goto HoennSeek_EventScript_FriendTalk

HoennSeek_EventScript_FriendAidan::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_FRIEND_AIDAN
	goto HoennSeek_EventScript_FriendTalk

HoennSeek_EventScript_FriendBrock::
	lock
	faceplayer
	setvar VAR_0x8004, HOENN_FRIEND_BROCK
	goto HoennSeek_EventScript_FriendTalk

HoennSeek_EventScript_FriendTalk::
	specialvar VAR_RESULT, HoennFriendTalkState
	goto_if_eq VAR_RESULT, HOENN_FRIEND_STATE_TODAY, HoennSeek_EventScript_FriendToday
	goto_if_eq VAR_RESULT, HOENN_FRIEND_STATE_FIRST, HoennSeek_EventScript_FriendFirst
	goto_if_eq VAR_RESULT, HOENN_FRIEND_STATE_STRONGER, HoennSeek_EventScript_FriendStronger
	callnative HoennSeek_FriendText
	.byte HOENN_FRIEND_TEXT_AGAIN
	goto HoennSeek_EventScript_FriendAsk

HoennSeek_EventScript_FriendStronger::
	callnative HoennSeek_FriendText
	.byte HOENN_FRIEND_TEXT_STRONGER
	goto HoennSeek_EventScript_FriendAsk

HoennSeek_EventScript_FriendFirst::
	friendmsg HOENN_FRIEND_TEXT_MEET
	specialvar VAR_RESULT, HoennFriendHasNameLine
	call_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_FriendNameLine
	call_if_eq VAR_0x8004, HOENN_FRIEND_BROCK, HoennSeek_EventScript_BrockTypeQuestion
	callnative HoennSeek_FriendText
	.byte HOENN_FRIEND_TEXT_ASK
@ data[0] holds the question: YES/NO, or NORMAL/HARD/NO after the final Red.
HoennSeek_EventScript_FriendAsk::
	specialvar VAR_RESULT, HoennFriendHardUnlocked
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_FriendAskHard
	callstd MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennSeek_EventScript_FriendDecline
	setvar VAR_0x8005, FALSE
	goto HoennSeek_EventScript_FriendBattle

HoennSeek_EventScript_FriendAskHard::
	message NULL
	waitmessage
	dynmultichoice 21, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_FriendNormal, HoennSeek_Text_FriendHard, gText_No
	goto_if_eq VAR_RESULT, HOENN_FRIEND_CHOICE_NORMAL, HoennSeek_EventScript_FriendNormal
	goto_if_eq VAR_RESULT, HOENN_FRIEND_CHOICE_HARD, HoennSeek_EventScript_FriendHard
	goto HoennSeek_EventScript_FriendDecline

HoennSeek_EventScript_FriendNormal::
	setvar VAR_0x8005, FALSE
	goto HoennSeek_EventScript_FriendBattle

HoennSeek_EventScript_FriendHard::
	setvar VAR_0x8005, TRUE
HoennSeek_EventScript_FriendBattle::
	friendmsg HOENN_FRIEND_TEXT_GO
	closemessage
	special HoennFriendSetHard
	setdynamicswitchaifunc HoennFriendSwitchFunc
	goto_if_eq VAR_0x8004, HOENN_FRIEND_AIDAN, HoennSeek_EventScript_FriendBattleAidan
	goto_if_eq VAR_0x8004, HOENN_FRIEND_BROCK, HoennSeek_EventScript_FriendBattleBrock
	cleartrainerflag TRAINER_KAYLEE
	trainerbattle_no_intro TRAINER_KAYLEE, HoennSeek_Text_BridgetteDefeat
	goto HoennSeek_EventScript_FriendBattleEnded

HoennSeek_EventScript_FriendBattleAidan::
	cleartrainerflag TRAINER_DUDLEY
	trainerbattle_no_intro TRAINER_DUDLEY, HoennSeek_Text_AidanDefeat
	goto HoennSeek_EventScript_FriendBattleEnded

HoennSeek_EventScript_FriendBattleBrock::
	cleartrainerflag TRAINER_TERRY
	trainerbattle_no_intro TRAINER_TERRY, HoennSeek_Text_BrockDefeat
@ HoennFriendBattleEnded puts the friend back in VAR_0x8004 and HARD in 0x8005.
HoennSeek_EventScript_FriendBattleEnded::
	specialvar VAR_RESULT, HoennFriendBattleEnded
	goto_if_eq VAR_RESULT, B_OUTCOME_FORFEITED, HoennSeek_EventScript_FriendRan
	goto_if_eq VAR_0x8005, TRUE, HoennSeek_EventScript_FriendHardWon
	friendmsg HOENN_FRIEND_TEXT_WON
	call HoennSeek_EventScript_WallpaperNews @ 2.1-33: the friend's AWARDS wallpaper (first win)
	release
	end

HoennSeek_EventScript_FriendHardWon::
	friendmsg HOENN_FRIEND_TEXT_HARD_WON
	call HoennSeek_EventScript_WallpaperNews @ 2.1-33: the friend's AWARDS wallpaper (first win)
	release
	end

HoennSeek_EventScript_FriendRan::
	friendmsg HOENN_FRIEND_TEXT_RAN
	release
	end

HoennSeek_EventScript_FriendDecline::
	friendmsg HOENN_FRIEND_TEXT_DECLINE
	release
	end

HoennSeek_EventScript_FriendToday::
	friendmsg HOENN_FRIEND_TEXT_TODAY
	release
	end

HoennSeek_EventScript_FriendNameLine::
	friendmsg HOENN_FRIEND_TEXT_NAME
	return

@ BROCK sizes you up: what type of Pokémon are you into? (B picks NORMAL's
@ answer too: he doesn't take no for an answer.)
HoennSeek_EventScript_BrockTypeQuestion::
	message HoennSeek_Text_BrockTypeQuestion
	waitmessage
	dynmultichoice 18, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, HoennSeek_Text_TypeNormal, HoennSeek_Text_TypeFire, HoennSeek_Text_TypeWater, HoennSeek_Text_TypeGrass, HoennSeek_Text_TypeElectric, HoennSeek_Text_TypeIce, HoennSeek_Text_TypeFighting, HoennSeek_Text_TypePoison, HoennSeek_Text_TypeGround, HoennSeek_Text_TypeFlying, HoennSeek_Text_TypePsychic, HoennSeek_Text_TypeBug, HoennSeek_Text_TypeRock, HoennSeek_Text_TypeGhost, HoennSeek_Text_TypeDragon, HoennSeek_Text_TypeDark, HoennSeek_Text_TypeSteel, HoennSeek_Text_TypeFairy
	copyvar VAR_0x8005, VAR_RESULT
	specialvar VAR_RESULT, HoennFriendTypeReaction
	call_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_BrockTypeShared
	call_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BrockTypeOther
	setvar VAR_0x8004, HOENN_FRIEND_BROCK
	return

HoennSeek_EventScript_BrockTypeShared::
	msgbox HoennSeek_Text_BrockTypeShared, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_BrockTypeOther::
	msgbox HoennSeek_Text_BrockTypeOther, MSGBOX_DEFAULT
	return

HoennSeek_Text_FriendNormal:
	.string "NORMAL$"

HoennSeek_Text_FriendHard:
	.string "HARD$"

HoennSeek_Text_TypeNormal:
	.string "NORMAL$"
HoennSeek_Text_TypeFire:
	.string "FIRE$"
HoennSeek_Text_TypeWater:
	.string "WATER$"
HoennSeek_Text_TypeGrass:
	.string "GRASS$"
HoennSeek_Text_TypeElectric:
	.string "ELECTRIC$"
HoennSeek_Text_TypeIce:
	.string "ICE$"
HoennSeek_Text_TypeFighting:
	.string "FIGHTING$"
HoennSeek_Text_TypePoison:
	.string "POISON$"
HoennSeek_Text_TypeGround:
	.string "GROUND$"
HoennSeek_Text_TypeFlying:
	.string "FLYING$"
HoennSeek_Text_TypePsychic:
	.string "PSYCHIC$"
HoennSeek_Text_TypeBug:
	.string "BUG$"
HoennSeek_Text_TypeRock:
	.string "ROCK$"
HoennSeek_Text_TypeGhost:
	.string "GHOST$"
HoennSeek_Text_TypeDragon:
	.string "DRAGON$"
HoennSeek_Text_TypeDark:
	.string "DARK$"
HoennSeek_Text_TypeSteel:
	.string "STEEL$"
HoennSeek_Text_TypeFairy:
	.string "FAIRY$"

@ ---- HYPE BEAST BRIDGETTE (Lilycove City, by the DEPT. STORE door) ----
@ Brock (Dec 2): she was an explorer from SINNOH by the DESERT RUINS; now she's
@ from LILYCOVE and hangs out by the DEPT. STORE. Same team, same voice: Brock
@ asked to keep his wording, so his jokes stay word for word. Dec 2 later: "just
@ a normal Gen Z person", so no sneakers or slang-heavy hype, only the setting
@ bits changed. The class is still HYPE BEAST (one line to rename).
HoennSeek_Text_BridgetteMeet::
	.string "Oh! Hi, sorry. I was on my POKéGEAR.\p"
	.string "Name's BRIDGETTE. I'm from SINNOH,\n"
	.string "which is quite far away.\p"
	.string "I'm waiting for my friends, who said\n"
	.string "they'd be here by {STR_VAR_1}.\p"
	.string "It's been {STR_VAR_2}.\n"
	.string "I'm sure they're on their way.$"

HoennSeek_Text_BridgetteNameAidan::
	.string "Wait, your name's {PLAYER}? My boyfriend's\n"
	.string "named AIDAN too! He's a total chud.$"

HoennSeek_Text_BridgetteNameBridget::
	.string "{PLAYER}? Hey, that's my name! Total\n"
	.string "knockoff energy, but I respect it.$"

HoennSeek_Text_BridgetteAgain::
	.string "Oh hey, you again. Honestly the highlight\n"
	.string "of my week.\p"
	.string "Wanna battle?$"

HoennSeek_Text_BridgetteStronger::
	.string "I locked in and been grindmaxxing\n"
	.string "my team.\p"
	.string "My team got mad aura now, wanna see?$"

HoennSeek_Text_BridgetteAsk::
	.string "You look like you could take me. Wanna\n"
	.string "find out?$"

HoennSeek_Text_BridgetteGo::
	.string "Okay, let's go! No hard feelings if I win!$"

HoennSeek_Text_BridgetteDefeat::
	.string "AHHHHHHHHHHHHH! I'm crashing out!!!!!!!$"

HoennSeek_Text_BridgetteWon::
	.string "That was so fun. I'm gonna replay that\n"
	.string "in my head all night.\p"
	.string "Come back tomorrow, we go again.$"

HoennSeek_Text_BridgetteRan::
	.string "You ran? In front of me? That's chud\n"
	.string "behavior, honestly.\p"
	.string "Come back when you're ready. I'll pretend\n"
	.string "I didn't see that.$"

HoennSeek_Text_BridgetteDecline::
	.string "What? Why?\p"
	.string "Did I give you the ick or something?$"

HoennSeek_Text_BridgetteToday::
	.string "I'm all battled out for today.\p"
	.string "Gotta get out and touch some grass,\n"
	.string "fr fr.$"

HoennSeek_Text_BridgetteHardWon::
	.string "Wow, I just got mogged.\p"
	.string "You got me beat, fr fr.$"

@ ---- SKYDIVER AIDAN (Route 119, the ledge above the Weather Institute) ----
HoennSeek_Text_AidanMeet::
	.string "Oh, hey. Didn't hear you come up. Careful\n"
	.string "by the edge.\p"
	.string "I'm AIDAN. I jump off this ledge, mostly.\n"
	.string "Best wind reads in HOENN, lowkey.\p"
	.string "The INSTITUTE folks ping me when the\n"
	.string "updrafts are good. Today's looking\l"
	.string "pretty clean.$"

HoennSeek_Text_AidanNameAidan::
	.string "Wait, you're {PLAYER} too? Okay, that's\n"
	.string "kind of sick.$"

HoennSeek_Text_AidanNameBridget::
	.string "{PLAYER}? No way. My girlfriend's\n"
	.string "BRIDGETTE. She's gonna think that's\l"
	.string "so funny.$"

HoennSeek_Text_AidanAgain::
	.string "Oh, you're back. The climb's brutal, huh?\n"
	.string "Worth it though.\p"
	.string "Wanna battle before I head out?$"

HoennSeek_Text_AidanStronger::
	.string "Yo. I've been putting in work with my team\n"
	.string "since last time.\p"
	.string "Not to be dramatic, but we're kind of\n"
	.string "different now. Wanna see?$"

HoennSeek_Text_AidanAsk::
	.string "You look like you know what you're doing.\n"
	.string "Down to battle?$"

HoennSeek_Text_AidanGo::
	.string "Alright. Let's send it.$"

HoennSeek_Text_AidanDefeat::
	.string "Okay, yeah. That's fair. Good battle.$"

HoennSeek_Text_AidanWon::
	.string "That was actually so fun. You're good,\n"
	.string "for real.\p"
	.string "I'm done for today though. Come find\n"
	.string "me tomorrow?$"

HoennSeek_Text_AidanHardWon::
	.string "Everyone at full strength and you still\n"
	.string "beat me? Okay.\p"
	.string "That's genuinely impressive. I'm gonna be\n"
	.string "thinking about that one.$"

HoennSeek_Text_AidanRan::
	.string "Hey, bailing is valid. Knowing when to call\n"
	.string "it is the whole sport, honestly.$"

HoennSeek_Text_AidanDecline::
	.string "No worries. I'll be up here for a while.$"

HoennSeek_Text_AidanToday::
	.string "I'm good on battles for today. Gonna\n"
	.string "catch a jump before the wind turns.\p"
	.string "Come back tomorrow, yeah?$"

@ ---- ATHLETE BROCK (Route 115, the north end of the beach) ----
HoennSeek_Text_BrockMeet::
	.string "HEY. You. Yeah, you. Stop right there.\p"
	.string "I'm BROCK. Not the GYM LEADER. The\n"
	.string "better BROCK.\p"
	.string "Will you be able to deal with my hunger?$"

HoennSeek_Text_BrockNameBrock::
	.string "Wait, your name's {PLAYER}?!\p"
	.string "Are you strong because you're a BROCK…\n"
	.string "or are you a BROCK because\l"
	.string "you're strong?$"

HoennSeek_Text_BrockTypeQuestion::
	.string "Hold on. Before anything else, I need to\n"
	.string "know what's on the menu.\p"
	.string "What type of POKéMON are you into?$"

HoennSeek_Text_BrockTypeShared::
	.string "{STR_VAR_1}!! Now THAT sounds filling! My\n"
	.string "{STR_VAR_2} has been waiting for someone\l"
	.string "like you!$"

HoennSeek_Text_BrockTypeOther::
	.string "{STR_VAR_1}? None of mine are. Huh.\p"
	.string "Maybe that's the flavor I've\n"
	.string "been missing.$"

HoennSeek_Text_BrockAgain::
	.string "You hungry for more?$"

HoennSeek_Text_BrockAgainBest::
	.string "The bells of the Gion Shoja temple echo\n"
	.string "the impermanence of all things.\p"
	.string "The color of the sala flowers reveals the\n"
	.string "truth that the prosperous must decline.\p"
	.string "However! We are the exception!$"

HoennSeek_Text_BrockStronger::
	.string "Since our last battle, I've been starving.\n"
	.string "You're the only one who can get rid of\l"
	.string "this hunger.\p"
	.string "My team's on another level now. Let's\n"
	.string "go again.$"

HoennSeek_Text_BrockAsk::
	.string "Now that we know each other… words\n"
	.string "are unnecessary!$"

HoennSeek_Text_BrockGo::
	.string "Nah. I'd win.$"

HoennSeek_Text_BrockDefeat::
	.string "…Stand proud. You're strong.$"

HoennSeek_Text_BrockWon::
	.string "Thank you, I'm full now.\p"
	.string "Come back tomorrow! Next time, I'll win.$"

HoennSeek_Text_BrockHardWon::
	.string "Ah… you seriously are way too sweet.$"

HoennSeek_Text_BrockRan::
	.string "Running already? That's how losers think.$"

HoennSeek_Text_BrockDecline::
	.string "No? Don't worry. Everyone's scared of the\n"
	.string "strongest at first.$"

HoennSeek_Text_BrockToday::
	.string "Sorry, I'm full now.\p"
	.string "Come back tomorrow!$"

@ ==== 2.1-15: your childhood friend, ETHAN or LYRA ====
@ The neighbor you grew up with (the other gender from the player; Gold and
@ Kris are only the sprite names). They help PROF. ELM with his research, know
@ more than you do and teach you things: types before you pick a starter,
@ running from wild battles, your walking POKéMON and the POKéGEAR's phone
@ after you get it (their number), how to catch on ROUTE 29 on the way back
@ from MR. POKéMON (with POKé BALLS), then two calls a region since 2.1-36c
@ (Bryan): four BADGES and the Johto title, two and six KANTO BADGES, and
@ WALLACE (NeighborDueCall, src/hoenn_2_1_lane_a.c). After the Kanto title they decide,
@ in a scene with PROF. OAK in his lab (2.1-16), to stay on as his field aide,
@ which is why they're seldom heard from in Hoenn. VAR_HOENN_NEIGHBOR_STATE is
@ HOENN_NEIGHBOR_*. Their objects take VAR_OBJ_GFX_ID_E, set on arrival.
@ Contact lines: the ETHAN/LYRA headers in src/pokenav_match_call_data.c.

@ VAR_OBJ_GFX_ID_E = the neighbor's sprite (Kris for a boy, Gold for a girl).
HoennSeek_EventScript_NeighborSetGfx::
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_GOLD_NORMAL_HNS
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, HoennSeek_EventScript_NeighborSetGfxDone
	setvar VAR_OBJ_GFX_ID_E, OBJ_EVENT_GFX_KRIS_NORMAL_HNS
HoennSeek_EventScript_NeighborSetGfxDone:
	return

@ Called first in NewBarkTown_Lab_OnTransition: they're in the lab from your
@ first visit until they've given you their number.
HoennSeek_EventScript_LabNeighborArm::
	setflag FLAG_HOENN_HIDE_LAB_NEIGHBOR
	call HoennSeek_EventScript_NeighborSetGfx
	goto_if_ge VAR_HOENN_NEIGHBOR_STATE, HOENN_NEIGHBOR_PHONE, HoennSeek_EventScript_LabNeighborArmDone
	clearflag FLAG_HOENN_HIDE_LAB_NEIGHBOR
HoennSeek_EventScript_LabNeighborArmDone:
	return

@ STR_VAR_1 = the neighbor's name.
HoennSeek_EventScript_NeighborBufferName::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, HoennSeek_EventScript_NeighborBufferEthan
	bufferstring STR_VAR_1, HoennSeek_Text_NameLyra
	return
HoennSeek_EventScript_NeighborBufferEthan:
	bufferstring STR_VAR_1, HoennSeek_Text_NameEthan
	return

HoennSeek_EventScript_NeighborSpeaker::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, HoennSeek_EventScript_NeighborSpeakerEthan
	setspeaker HoennSeek_Text_NameLyra
	return
HoennSeek_EventScript_NeighborSpeakerEthan:
	setspeaker HoennSeek_Text_NameEthan
	return

@ Talking to them in the lab.
HoennSeek_EventScript_LabNeighbor::
	lock
	faceplayer
	call HoennSeek_EventScript_NeighborSpeaker
	goto_if_eq VAR_HOENN_NEIGHBOR_STATE, HOENN_NEIGHBOR_WAITING, HoennSeek_EventScript_NeighborTutorial
	goto_if_ge VAR_HOENN_NEIGHBOR_STATE, HOENN_NEIGHBOR_PHONE, HoennSeek_EventScript_LabNeighborLater
	goto_if_set FLAG_SYS_POKEMON_GET, HoennSeek_EventScript_LabNeighborShowElm
	goto_if_eq VAR_NEWBARKTOWN_LABSTATE, 1, HoennSeek_EventScript_LabNeighborChoose
	msgbox HoennSeek_Text_NeighborBeforeElm, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LabNeighborChoose:
	msgbox HoennSeek_Text_NeighborChoose, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LabNeighborShowElm:
	msgbox HoennSeek_Text_NeighborShowElm, MSGBOX_DEFAULT
	release
	end
HoennSeek_EventScript_LabNeighborLater:
	msgbox HoennSeek_Text_NeighborStillHere, MSGBOX_DEFAULT
	release
	end

@ Called at the end of PROF. ELM's errand scene (NewBarkTown_Lab_EventScript_MrPokemon).
HoennSeek_EventScript_NeighborAfterElm::
	goto_if_ne VAR_HOENN_NEIGHBOR_STATE, HOENN_NEIGHBOR_NOT_MET, HoennSeek_EventScript_NeighborAfterElmDone
	setvar VAR_HOENN_NEIGHBOR_STATE, HOENN_NEIGHBOR_WAITING
	call HoennSeek_EventScript_NeighborSpeaker
	playse SE_PIN
	applymovement LOCALID_HOENN_LAB_NEIGHBOR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox HoennSeek_Text_NeighborWaitUp, MSGBOX_DEFAULT
	closemessage
HoennSeek_EventScript_NeighborAfterElmDone:
	return

@ Row 8 (the way out of the middle room) while they're WAITING: you're moved
@ to (6,8) and they come over to (6,7).
HoennSeek_EventScript_LabNeighborStopLeft::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_NeighborStepRight
	waitmovement 0
	goto HoennSeek_EventScript_LabNeighborStop
HoennSeek_EventScript_LabNeighborStopRight::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_NeighborStepLeft
	waitmovement 0
	goto HoennSeek_EventScript_LabNeighborStop
HoennSeek_EventScript_LabNeighborStop::
	lockall
	call HoennSeek_EventScript_NeighborSpeaker
	applymovement LOCALID_HOENN_LAB_NEIGHBOR, HoennSeek_Movement_NeighborToExit
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call HoennSeek_EventScript_NeighborTutorialTalk
	@ They step past you and head out first.
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_NeighborStepLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_HOENN_LAB_NEIGHBOR, HoennSeek_Movement_NeighborLeaveLab
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_HOENN_LAB_NEIGHBOR
	releaseall
	end

HoennSeek_EventScript_NeighborTutorial:
	call HoennSeek_EventScript_NeighborTutorialTalk
	release
	end

HoennSeek_EventScript_NeighborTutorialTalk::
	call HoennSeek_EventScript_NeighborBufferName
	msgbox HoennSeek_Text_NeighborTutorial, MSGBOX_DEFAULT
	closemessage
	delay 30
	checkplayergender
	call_if_eq VAR_RESULT, MALE, HoennSeek_EventScript_NeighborSetLyra
	call_if_eq VAR_RESULT, FEMALE, HoennSeek_EventScript_NeighborSetEthan
	setvar VAR_HOENN_NEIGHBOR_STATE, HOENN_NEIGHBOR_PHONE
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox HoennSeek_Text_NeighborRegistered, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 20
	msgbox HoennSeek_Text_NeighborTutorial2, MSGBOX_DEFAULT
	closemessage
	return
HoennSeek_EventScript_NeighborSetLyra:
	setflag FLAG_HOENN_NEIGHBOR_PHONE_LYRA
	return
HoennSeek_EventScript_NeighborSetEthan:
	setflag FLAG_HOENN_NEIGHBOR_PHONE_ETHAN
	return

HoennSeek_Movement_NeighborStepRight:
	walk_right
	step_end
HoennSeek_Movement_NeighborStepLeft:
	walk_left
	step_end
HoennSeek_Movement_NeighborToExit: @ (9,6) -> (6,7)
	walk_left
	walk_left
	walk_left
	walk_down
	step_end
HoennSeek_Movement_NeighborLeaveLab: @ (6,7) -> the door (6,12)
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ ---- ROUTE 29: the catching demo ----
@ Called from Route29_OnTransition.
HoennSeek_EventScript_Route29NeighborArm::
	setflag FLAG_HOENN_HIDE_ROUTE29_NEIGHBOR
	call HoennSeek_EventScript_NeighborSetGfx
	return

@ Coord triggers on column 19 (rows 15-17, 19-21, every way east), armed
@ while VAR_HOENN_NEIGHBOR_STATE is PHONE; the demo plays once you're on your
@ way back from MR. POKéMON (lab state 4 or later). They run up from the west
@ (off screen) along your row.
HoennSeek_EventScript_Route29Demo::
	goto_if_lt VAR_NEWBARKTOWN_LABSTATE, 4, HoennSeek_EventScript_Route29DemoNotYet
	lockall
	call HoennSeek_EventScript_NeighborSpeaker
	getplayerxy VAR_0x8008, VAR_0x8009
	setvar VAR_0x8008, 11
	setobjectxyperm LOCALID_HOENN_ROUTE29_NEIGHBOR, VAR_0x8008, VAR_0x8009
	clearflag FLAG_HOENN_HIDE_ROUTE29_NEIGHBOR
	addobject LOCALID_HOENN_ROUTE29_NEIGHBOR
	msgbox HoennSeek_Text_R29WaitUp, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_HOENN_ROUTE29_NEIGHBOR, HoennSeek_Movement_NeighborRunUp
	waitmovement 0
	msgbox HoennSeek_Text_R29Hello, MSGBOX_DEFAULT
	goto_if_lt VAR_0x8009, 19, HoennSeek_EventScript_Route29DemoInGrass @ rows 15-17 are tall grass already
	msgbox HoennSeek_Text_R29ToGrass, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8009, 19, HoennSeek_EventScript_Route29ToGrass19
	call_if_eq VAR_0x8009, 20, HoennSeek_EventScript_Route29ToGrass20
	call_if_eq VAR_0x8009, 21, HoennSeek_EventScript_Route29ToGrass21
HoennSeek_EventScript_Route29DemoInGrass:
	msgbox HoennSeek_Text_R29Watch, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, SPECIES_SENTRET
	gettimeofday
	call_if_eq VAR_0x8000, HOENN_TIME_NIGHT, HoennSeek_EventScript_Route29DemoNight
	special SavePlayerParty
	special HoennLoadNeighborMarill
	special HoennStartNeighborDemo
	waitstate
	special HoennEndNeighborDemo
	special LoadPlayerParty
	callnative UpdateFollowingPokemon
	msgbox HoennSeek_Text_R29After, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	msgbox HoennSeek_Text_R29Bye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOENN_ROUTE29_NEIGHBOR, HoennSeek_Movement_NeighborRunOff
	waitmovement 0
	removeobject LOCALID_HOENN_ROUTE29_NEIGHBOR
	setvar VAR_HOENN_NEIGHBOR_STATE, HOENN_NEIGHBOR_DEMO_DONE
	releaseall
	end
HoennSeek_EventScript_Route29DemoNotYet:
	end
HoennSeek_EventScript_Route29DemoNight:
	setvar VAR_0x8004, SPECIES_HOOTHOOT
	return

@ 2.1.1 (Bryan): from the path (rows 19-21) they lead you into the tall grass at
@ (12-13, 22) first: six steps west along your row, then down. They walk ahead of you.
HoennSeek_EventScript_Route29ToGrass19:
	applymovement LOCALID_HOENN_ROUTE29_NEIGHBOR, HoennSeek_Movement_NeighborToGrass19
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_PlayerToGrass19
	waitmovement 0
	return
HoennSeek_EventScript_Route29ToGrass20:
	applymovement LOCALID_HOENN_ROUTE29_NEIGHBOR, HoennSeek_Movement_NeighborToGrass20
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_PlayerToGrass20
	waitmovement 0
	return
HoennSeek_EventScript_Route29ToGrass21:
	applymovement LOCALID_HOENN_ROUTE29_NEIGHBOR, HoennSeek_Movement_NeighborToGrass21
	applymovement OBJ_EVENT_ID_PLAYER, HoennSeek_Movement_PlayerToGrass21
	waitmovement 0
	return
HoennSeek_Movement_NeighborToGrass19:
	walk_down
HoennSeek_Movement_NeighborToGrass20:
	walk_down
HoennSeek_Movement_NeighborToGrass21:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	face_right
	step_end
HoennSeek_Movement_PlayerToGrass19:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	face_left
	step_end
HoennSeek_Movement_PlayerToGrass20:
	delay_16
	walk_left
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	face_left
	step_end
HoennSeek_Movement_PlayerToGrass21:
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	face_left
	step_end

HoennSeek_Movement_NeighborRunUp: @ x 11 -> 18, beside you
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end
HoennSeek_Movement_NeighborRunOff:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

@ ---- event calls (lower milestones are marked done when a higher one rings) ----
HoennSeek_EventScript_CallNeighborBadge4::
	setflag (FLAG_HOENN_CALL_NEIGHBOR_FIRST + 1)
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallNeighborBadge4
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallNeighborChampion::
	setflag (FLAG_HOENN_CALL_NEIGHBOR_FIRST + 4)
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallNeighborChampion
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallNeighborKanto2::
	setflag (FLAG_HOENN_CALL_NEIGHBOR_FIRST + 5)
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallNeighborKanto2
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallNeighborKanto6::
	setflag (FLAG_HOENN_CALL_NEIGHBOR_FIRST + 7)
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallNeighborKanto6
	goto HoennSeek_EventScript_CallEnd
HoennSeek_EventScript_CallNeighborWallace::
	setflag (FLAG_HOENN_CALL_NEIGHBOR_FIRST + 8)
	call HoennSeek_EventScript_NeighborSpeaker
	pokenavcall HoennSeek_Text_CallNeighborWallace
	goto HoennSeek_EventScript_CallEnd

HoennSeek_Text_NameEthan::
	.string "ETHAN$"
HoennSeek_Text_NameLyra::
	.string "LYRA$"

HoennSeek_Text_NeighborBeforeElm:
	.string "{PLAYER}! Took you long enough!\p"
	.string "PROF. ELM has been pacing all\n"
	.string "morning. Go on, he's waiting!$"

HoennSeek_Text_NeighborChoose:
	.string "Can't pick? I've watched these\n"
	.string "three all week, so here's a tip.\p"
	.string "GRASS beats WATER, WATER beats\n"
	.string "FIRE and FIRE beats GRASS.\p"
	.string "Whichever one you choose, I'll\n"
	.string "help you look after it. Promise!$"

HoennSeek_Text_NeighborShowElm:
	.string "It's so cute! Go show PROF. ELM.\n"
	.string "He'll want to see you two together.$"

HoennSeek_Text_NeighborWaitUp:
	.string "{PLAYER}! Before you go, come\n"
	.string "here for a second!$"

HoennSeek_Text_NeighborTutorial:
	.string "Your very first POKéMON! I still\n"
	.string "remember the day I got MARILL.\p"
	.string "I've helped PROF. ELM with his\n"
	.string "research for a year now, so here's\l"
	.string "what he always forgets to say.\p"
	.string "If a battle goes badly, you can\n"
	.string "RUN from wild POKéMON. That's\l"
	.string "not giving up, it's being smart!\p"
	.string "Your POKéMON walks with you, too.\n"
	.string "Talk to it now and then to see\l"
	.string "how it's feeling.\p"
	.string "Oh, and give me your POKéGEAR\n"
	.string "for a second…$"

HoennSeek_Text_NeighborRegistered:
	.string "Registered {STR_VAR_1}'s number\n"
	.string "in the POKéGEAR.$"

HoennSeek_Text_NeighborTutorial2:
	.string "There! Pick PHONE and then my\n"
	.string "name, and you can call me.\p"
	.string "I'll call you when there's big\n"
	.string "news. And I'm always out\l"
	.string "exploring, so look for me in\l"
	.string "new towns!\p"
	.string "PROF. ELM wants notes on MR.\n"
	.string "POKéMON's find too, so I'm going\l"
	.string "there first. Race you!$"

HoennSeek_Text_NeighborStillHere:
	.string "I'm off to MR. POKéMON's for PROF.\n"
	.string "ELM. See you there!$"

HoennSeek_Text_R29WaitUp:
	.string "{PLAYER}! Wait up!$"

HoennSeek_Text_R29Hello:
	.string "Phew… I was looking for HOOTHOOT\n"
	.string "nests and saw you go by.\p"
	.string "I told PROF. ELM about the EGG.\n"
	.string "He can't wait to see it!\p"
	.string "Hey, you haven't caught a POKéMON\n"
	.string "yet, right? I'll show you how.$"

HoennSeek_Text_R29ToGrass:
	.string "Wild POKéMON hide in tall grass.\n"
	.string "Come on, there's some over here!$"

HoennSeek_Text_R29Watch:
	.string "Watch me and MARILL!$"

HoennSeek_Text_R29After:
	.string "See? Weaken it first, then throw\n"
	.string "a POKé BALL. The weaker it is,\l"
	.string "the easier it is to catch.\p"
	.string "I'll let that one go. I only\n"
	.string "needed it for PROF. ELM's notes.\p"
	.string "Here, these are for you!$"

HoennSeek_Text_R29Bye:
	.string "Now you can fill up that\n"
	.string "POKéDEX. Don't let me win\l"
	.string "our race!\p"
	.string "I'm off to check the trees by\n"
	.string "CHERRYGROVE. Call me anytime!$"


HoennSeek_Text_CallNeighborBadge4:
	.string "You beat MORTY! That's four\n"
	.string "BADGES, and I was in ECRUTEAK\l"
	.string "when it happened!\p"
	.string "GHOST moves can't hit NORMAL\n"
	.string "types, and NORMAL moves can't\l"
	.string "hit GHOSTs. I wrote it down.\p"
	.string "The BURNED TOWER is in PROF.\n"
	.string "ELM's next report, thanks to me!$"



HoennSeek_Text_CallNeighborChampion:
	.string "You're the CHAMPION?! PROF. OAK\n"
	.string "called PROF. ELM from the LEAGUE,\l"
	.string "and ELM ran over to tell me!\p"
	.string "Oh, and guess what? PROF. ELM is\n"
	.string "sending me to KANTO to help\l"
	.string "PROF. OAK for a while.\p"
	.string "KANTO has BADGES too, you know.\n"
	.string "See you over there!$"

HoennSeek_Text_CallNeighborKanto2:
	.string "Two KANTO BADGES! PROF. OAK\n"
	.string "reads me every note the LEAGUE\l"
	.string "sends him.\p"
	.string "I'm helping at his lab in PALLET\n"
	.string "TOWN. KANTO has POKéMON that\l"
	.string "don't live in JOHTO at all!\p"
	.string "Catch some for your POKéDEX.\n"
	.string "PROF. OAK will love that.$"


HoennSeek_Text_CallNeighborKanto6:
	.string "Six KANTO BADGES! Only two to go.\p"
	.string "Hey, {PLAYER}… PROF. OAK says I'm\n"
	.string "the best field helper he's ever\l"
	.string "had. He asked me to stay on.\p"
	.string "I haven't told PROF. ELM yet.\n"
	.string "I'm still thinking about it.$"

HoennSeek_Text_CallNeighborWallace:
	.string "You beat WALLACE! PROF. BIRCH\n"
	.string "called PROF. OAK, and he ran into\l"
	.string "the lab to tell me!\p"
	.string "A CHAMPION in two regions…\n"
	.string "Remember when we said we'd go\l"
	.string "on an adventure together?\p"
	.string "You really did it. I'm writing\n"
	.string "it all down for the lab's records!$"

@ Contact lines (one set per name; the highest stage you've reached is used).
HoennSeek_Text_EthanPhone0::
	.string "ETHAN: I'm out on ROUTE 29 taking notes\n"
	.string "for PROF. ELM. How's your\l"
	.string "POKéMON doing?$"
HoennSeek_Text_EthanPhone1::
	.string "ETHAN: GOLDENROD next! The DEPT. STORE\n"
	.string "there has everything. I always\l"
	.string "get lost on the fifth floor.$"
HoennSeek_Text_EthanPhone2::
	.string "ETHAN: I'm writing up the towers in\n"
	.string "ECRUTEAK for PROF. ELM. Some say\l"
	.string "legendary POKéMON lived there!$"
HoennSeek_Text_EthanPhone3::
	.string "ETHAN: Have you been to the LIGHTHOUSE\n"
	.string "in OLIVINE? I counted the steps\l"
	.string "for PROF. ELM. There are a lot!$"
HoennSeek_Text_EthanPhone4::
	.string "ETHAN: All eight BADGES… I still can't\n"
	.string "believe it. The LEAGUE is next!\l"
	.string "Remember to stock up!$"
HoennSeek_Text_EthanPhone5::
	.string "ETHAN: CHAMPION {PLAYER}! I'm packing\n"
	.string "for KANTO. PROF. OAK's lab, here\l"
	.string "I come!$"
HoennSeek_Text_EthanPhone6::
	.string "ETHAN: I'm at PROF. OAK's lab in PALLET\n"
	.string "TOWN. It's so quiet here, but\l"
	.string "the POKéMON are amazing!$"
HoennSeek_Text_EthanPhone7::
	.string "ETHAN: PROF. OAK has me out on every\n"
	.string "route. My notebook is almost\l"
	.string "full again!$"
HoennSeek_Text_EthanPhone8::
	.string "ETHAN: PROF. OAK asked me to stay on\n"
	.string "after this. KANTO, or home…\l"
	.string "What would you do?$"
HoennSeek_Text_EthanPhone9::
	.string "ETHAN: I'm PROF. OAK's field aide now!\n"
	.string "PROF. ELM says he's proud of me.\l"
	.string "Go show HOENN what you can do!$"
HoennSeek_Text_EthanPhone10::
	.string "ETHAN: What's HOENN like? PROF. BIRCH\n"
	.string "sends PROF. OAK photos. The sea\l"
	.string "there looks so blue!$"
HoennSeek_Text_EthanPhone11::
	.string "ETHAN: Champion of two regions! I tell\n"
	.string "everyone at PROF. OAK's lab we\l"
	.string "grew up together.$"
HoennSeek_Text_LyraPhone0::
	.string "LYRA: I'm out on ROUTE 29 taking notes\n"
	.string "for PROF. ELM. How's your\l"
	.string "POKéMON doing?$"
HoennSeek_Text_LyraPhone1::
	.string "LYRA: GOLDENROD next! The DEPT. STORE\n"
	.string "there has everything. I always\l"
	.string "get lost on the fifth floor.$"
HoennSeek_Text_LyraPhone2::
	.string "LYRA: I'm writing up the towers in\n"
	.string "ECRUTEAK for PROF. ELM. Some say\l"
	.string "legendary POKéMON lived there!$"
HoennSeek_Text_LyraPhone3::
	.string "LYRA: Have you been to the LIGHTHOUSE\n"
	.string "in OLIVINE? I counted the steps\l"
	.string "for PROF. ELM. There are a lot!$"
HoennSeek_Text_LyraPhone4::
	.string "LYRA: All eight BADGES… I still can't\n"
	.string "believe it. The LEAGUE is next!\l"
	.string "Remember to stock up!$"
HoennSeek_Text_LyraPhone5::
	.string "LYRA: CHAMPION {PLAYER}! I'm packing\n"
	.string "for KANTO. PROF. OAK's lab, here\l"
	.string "I come!$"
HoennSeek_Text_LyraPhone6::
	.string "LYRA: I'm at PROF. OAK's lab in PALLET\n"
	.string "TOWN. It's so quiet here, but\l"
	.string "the POKéMON are amazing!$"
HoennSeek_Text_LyraPhone7::
	.string "LYRA: PROF. OAK has me out on every\n"
	.string "route. My notebook is almost\l"
	.string "full again!$"
HoennSeek_Text_LyraPhone8::
	.string "LYRA: PROF. OAK asked me to stay on\n"
	.string "after this. KANTO, or home…\l"
	.string "What would you do?$"
HoennSeek_Text_LyraPhone9::
	.string "LYRA: I'm PROF. OAK's field aide now!\n"
	.string "PROF. ELM says he's proud of me.\l"
	.string "Go show HOENN what you can do!$"
HoennSeek_Text_LyraPhone10::
	.string "LYRA: What's HOENN like? PROF. BIRCH\n"
	.string "sends PROF. OAK photos. The sea\l"
	.string "there looks so blue!$"
HoennSeek_Text_LyraPhone11::
	.string "LYRA: Champion of two regions! I tell\n"
	.string "everyone at PROF. OAK's lab we\l"
	.string "grew up together.$"
