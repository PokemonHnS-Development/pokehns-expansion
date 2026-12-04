@ Hoenn & Seek 2.3 P6: festival days. Design and schedule: src/hoenn_festivals.c.
@ Each festival's people share one hide flag that HoennUpdateFestivals sets on
@ every map load; each script asks HoennFestivalOn again before it sells or
@ gives anything, so a festival that ends while you stand there packs up.

@ ---------------------------------------------------------------- GOLDENROD: the weekend market
HoennSeek_EventScript_FestivalMerchant::
	lock
	faceplayer
	setflag FLAG_HOENN_FESTIVAL_SEEN_MARKET
	setvar VAR_0x8004, HOENN_FESTIVAL_MARKET
	specialvar VAR_RESULT, HoennFestivalOn
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_FestivalMerchantClosed
	msgbox HoennSeek_Text_FestivalMerchant, MSGBOX_DEFAULT
	message gText_HowMayIServeYou
	waitmessage
	pokemart HoennSeek_FestivalMerchant_Items
	msgbox HoennSeek_Text_FestivalMerchantBye, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FestivalMerchantClosed::
	msgbox HoennSeek_Text_FestivalMerchantClosed, MSGBOX_DEFAULT
	release
	end

	.align 2
HoennSeek_FestivalMerchant_Items:
	.2byte ITEM_SHELL_BELL
	.2byte ITEM_SCOPE_LENS
	.2byte ITEM_WIDE_LENS
	.2byte ITEM_ZOOM_LENS
	.2byte ITEM_QUICK_CLAW
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_METRONOME
	.2byte ITEM_BIG_ROOT
	.2byte ITEM_LAVA_COOKIE
	.2byte ITEM_OLD_GATEAU
	.2byte ITEM_CASTELIACONE
	.2byte ITEM_LUMIOSE_GALETTE
	.2byte ITEM_SHALOUR_SABLE
	.2byte ITEM_BIG_MALASADA
	pokemartlistend

HoennSeek_EventScript_FestivalShopper::
	msgbox HoennSeek_Text_FestivalShopper, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- ECRUTEAK: the Friday dance
HoennSeek_EventScript_FestivalDancer::
	lock
	faceplayer
	setflag FLAG_HOENN_FESTIVAL_SEEN_DANCE
	setvar VAR_0x8004, HOENN_FESTIVAL_DANCE
	specialvar VAR_RESULT, HoennFestivalOn
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_FestivalDancerDone
	goto_if_set FLAG_HOENN_WEEKLY_FESTIVAL_DANCE, HoennSeek_EventScript_FestivalDancerAgain
	msgbox HoennSeek_Text_FestivalDancer, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennFestivalDanceFriendship
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_FestivalDancerAgain
	setflag FLAG_HOENN_WEEKLY_FESTIVAL_DANCE
	playfanfare MUS_LEVEL_UP
	message HoennSeek_Text_FestivalDancerWarm
	waitfanfare
	waitmessage
	waitbuttonpress
	release
	end

HoennSeek_EventScript_FestivalDancerAgain::
	msgbox HoennSeek_Text_FestivalDancerAgain, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FestivalDancerDone::
	msgbox HoennSeek_Text_FestivalDancerDone, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FestivalDancerSide::
	msgbox HoennSeek_Text_FestivalDancerSide, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- MT. PYRE: Monday's lantern night
HoennSeek_EventScript_FestivalKeeper::
	lock
	faceplayer
	setflag FLAG_HOENN_FESTIVAL_SEEN_LANTERNS
	setvar VAR_0x8004, HOENN_FESTIVAL_LANTERNS
	specialvar VAR_RESULT, HoennFestivalOn
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_FestivalKeeperDone
	goto_if_set FLAG_HOENN_WEEKLY_FESTIVAL_LANTERN, HoennSeek_EventScript_FestivalKeeperAgain
	msgbox HoennSeek_Text_FestivalKeeper, MSGBOX_DEFAULT
	specialvar VAR_0x8005, HoennFestivalLanternGift
	giveitem VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HOENN_WEEKLY_FESTIVAL_LANTERN
	msgbox HoennSeek_Text_FestivalKeeperAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FestivalKeeperAgain::
	msgbox HoennSeek_Text_FestivalKeeperAgain, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FestivalKeeperDone::
	msgbox HoennSeek_Text_FestivalKeeperDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- SLATEPORT: the fish market
HoennSeek_EventScript_FestivalFishmonger::
	lock
	faceplayer
	setflag FLAG_HOENN_FESTIVAL_SEEN_FISH
	setvar VAR_0x8004, HOENN_FESTIVAL_FISH
	specialvar VAR_RESULT, HoennFestivalOn
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_FestivalFishmongerClosed
	msgbox HoennSeek_Text_FestivalFishmonger, MSGBOX_DEFAULT
	message gText_HowMayIServeYou
	waitmessage
	pokemart HoennSeek_FestivalFishmonger_Items
	msgbox HoennSeek_Text_FestivalFishmongerBye, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_FestivalFishmongerClosed::
	msgbox HoennSeek_Text_FestivalFishmongerClosed, MSGBOX_DEFAULT
	release
	end

	.align 2
HoennSeek_FestivalFishmonger_Items:
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_MYSTIC_WATER
	.2byte ITEM_SPLASH_PLATE
	.2byte ITEM_SHOAL_SALT
	.2byte ITEM_FRESH_WATER
	pokemartlistend

HoennSeek_EventScript_FestivalFisher::
	msgbox HoennSeek_Text_FestivalFisher, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- Brendan's call
HoennSeek_EventScript_CallFestivals::
	setflag FLAG_HOENN_CALL_FESTIVALS
	setflag FLAG_HOENN_HEARD_FESTIVAL_FISH
	setspeaker HoennSeek_Text_NameBrendan
	pokenavcall HoennSeek_Text_CallFestivals
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------- Texts
HoennSeek_Text_FestivalMerchant:
	.string "Step right up! Every weekend I bring\n"
	.string "wares GOLDENROD's shops don't carry.\p"
	.string "Lenses from KALOS, bells from HOENN,\n"
	.string "and treats from every corner of the map!$"

HoennSeek_Text_FestivalMerchantBye:
	.string "Same stall next weekend, rain or shine!$"

HoennSeek_Text_FestivalMerchantClosed:
	.string "The market's packing up for today.\n"
	.string "Come back while the sun's still up!$"

HoennSeek_Text_FestivalShopper:
	.string "The weekend market only comes on\n"
	.string "SATURDAYS and SUNDAYS.\p"
	.string "I'm here for the CASTELIACONES.\n"
	.string "Don't tell my dentist.$"

HoennSeek_Text_FestivalDancer:
	.string "Welcome! On FRIDAY evenings we dance\n"
	.string "out here under the lanterns.\p"
	.string "Every POKéMON that watches feels\n"
	.string "a little closer to its trainer.$"

HoennSeek_Text_FestivalDancerWarm:
	.string "{STR_VAR_1} watched the dance\n"
	.string "and looks happier with you!$"

HoennSeek_Text_FestivalDancerAgain:
	.string "Thank you for watching!\n"
	.string "We dance again next FRIDAY.$"

HoennSeek_Text_FestivalDancerDone:
	.string "The dance is over for tonight.\n"
	.string "We'll be back next FRIDAY evening.$"

HoennSeek_Text_FestivalDancerSide:
	.string "One, two, turn… One, two, turn…\p"
	.string "Shh! I'm counting!$"

HoennSeek_Text_FestivalKeeper:
	.string "On MONDAY nights we light lanterns\n"
	.string "for every POKéMON resting on MT. PYRE.\p"
	.string "You came all the way up here?\n"
	.string "Then take this, from all of us.$"

HoennSeek_Text_FestivalKeeperAfter:
	.string "The lanterns burn until dawn.\n"
	.string "Come again next MONDAY night.$"

HoennSeek_Text_FestivalKeeperAgain:
	.string "Look how far the lanterns carry.\n"
	.string "You can see them from LILYCOVE.\p"
	.string "My GROWLITHE loved the dark, so I\n"
	.string "light one for her every week.$"

HoennSeek_Text_FestivalKeeperDone:
	.string "The last lantern has gone out.\n"
	.string "We'll light them again next MONDAY.$"

HoennSeek_Text_FestivalFishmonger:
	.string "Morning! The boats came in at dawn,\n"
	.string "so get it while it's fresh!$"

HoennSeek_Text_FestivalFishmongerBye:
	.string "Market's on TUESDAYS, THURSDAYS and\n"
	.string "SATURDAYS, six to ten in the morning!$"

HoennSeek_Text_FestivalFishmongerClosed:
	.string "Sold out! The fish market closes\n"
	.string "at ten. Try again next time!$"

HoennSeek_Text_FestivalFisher:
	.string "I've been fishing since four.\n"
	.string "All I caught was a TENTACOOL.\p"
	.string "It's mad at me now.$"

HoennSeek_Text_CallFestivals:
	.string "{PLAYER}? It's BRENDAN! You made it\n"
	.string "to SLATEPORT, right? Then listen!\p"
	.string "The fish market there opens TUESDAYS,\n"
	.string "THURSDAYS and SATURDAYS at dawn.\p"
	.string "And on MONDAY nights, the whole of\n"
	.string "MT. PYRE fills with lanterns.\p"
	.string "PROF. BIRCH took me up every year.\n"
	.string "MAY came last year and cried. Twice!$"
