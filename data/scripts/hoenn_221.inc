@ Hoenn & Seek 2.2.1: fixes from Brock's v2.2 playtest (hoenn-docs/2.2.1-fixes.md).
@
@ Three rewards for the trade evolutions that were too easy to miss. Every
@ item already had a source (SILPH CO.'s guard gives an UP-GRADE, a DUBIOUS DISC
@ is hidden on ROUTE 42 and sold in MAHOGANY after the hideout, the DAY-CARE
@ son's ODD EGG can be a HAPPINY), but none of them said what it was for.
@ These hand them over where the Pokémon themselves come from, once each:
@   UP-GRADE      the GOLDENROD GAME CORNER, with the PORYGON prize (SILPH CO.
@                 makes both)
@   DUBIOUS DISC  the RADIO TOWER DIRECTOR, once Team Rocket is gone: they left
@                 a disc of scrambled data in the studio
@   HAPPINY EGG   the ROUTE 34 DAY-CARE lady, once you've hatched an egg: her
@                 CHANSEY laid it. With an OVAL STONE, so it can grow up.

@ ---- UP-GRADE: called right after the PORYGON prize is given ----------------
@ VAR_RESULT is givemon's result (0 party, 1 PC, 2 no room); kept for the
@ prize counter's own messages.
HoennSeek_EventScript_PrizeUpgrade::
	goto_if_eq VAR_RESULT, 2, HoennSeek_EventScript_221Return
	goto_if_set FLAG_HOENN_GOT_PRIZE_UPGRADE, HoennSeek_EventScript_221Return
	copyvar VAR_TEMP_3, VAR_RESULT
	msgbox HoennSeek_Text_PrizeUpgrade, MSGBOX_DEFAULT
	giveitem ITEM_UP_GRADE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_PrizeUpgradeNoRoom
	setflag FLAG_HOENN_GOT_PRIZE_UPGRADE
	msgbox HoennSeek_Text_PrizeUpgradeHow, MSGBOX_DEFAULT
HoennSeek_EventScript_PrizeUpgradeNoRoom:
	copyvar VAR_RESULT, VAR_TEMP_3
HoennSeek_EventScript_221Return::
	return

HoennSeek_Text_PrizeUpgrade:
	.string "Oh, and SILPH CO. sends one of\n"
	.string "these with every PORYGON prize.$"

HoennSeek_Text_PrizeUpgradeHow:
	.string "Let PORYGON hold the UP-GRADE, or\n"
	.string "use it on PORYGON, and it gets an\l"
	.string "upgrade of its own!$"

@ ---- DUBIOUS DISC: the RADIO TOWER DIRECTOR in his office -------------------
@ VAR_GOLDENROD_CITY_STATE 10+: the tower is free (the same check that turns
@ PETREL's object into the DIRECTOR).
HoennSeek_EventScript_DirectorDisc::
	goto_if_set FLAG_HOENN_GOT_DIRECTOR_DISC, HoennSeek_EventScript_221Return
	goto_if_lt VAR_GOLDENROD_CITY_STATE, 10, HoennSeek_EventScript_221Return
	msgbox HoennSeek_Text_DirectorDisc, MSGBOX_DEFAULT
	giveitem ITEM_DUBIOUS_DISC
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_221Return
	setflag FLAG_HOENN_GOT_DIRECTOR_DISC
	msgbox HoennSeek_Text_DirectorDiscHow, MSGBOX_DEFAULT
	return

HoennSeek_Text_DirectorDisc:
	.string "DIRECTOR: Oh, one more thing.\p"
	.string "TEAM ROCKET left this disc in\n"
	.string "the studio.\p"
	.string "It's full of scrambled data. None\n"
	.string "of our machines can read it.\p"
	.string "You saved the tower. You should\n"
	.string "have it.$"

HoennSeek_Text_DirectorDiscHow:
	.string "They say a PORYGON2 that reads a\n"
	.string "disc like that changes. Strangely.$"

@ ---- HAPPINY EGG: the ROUTE 34 DAY-CARE lady ---------------------------------
@ Called first when you talk to her: gives the egg and returns to her usual
@ script once you've hatched one, have room, and haven't had it yet.
HoennSeek_EventScript_DaycareHappiny::
	goto_if_set FLAG_HOENN_GOT_HAPPINY_EGG, HoennSeek_EventScript_221Return
	specialvar VAR_RESULT, HoennHatchedEggCount
	goto_if_eq VAR_RESULT, 0, HoennSeek_EventScript_221Return
	specialvar VAR_0x8004, GetMaxPartySize @ tx_randomizer_and_challenges
	getpartysize
	goto_if_eq VAR_RESULT, VAR_0x8004, HoennSeek_EventScript_221Return
	msgbox HoennSeek_Text_DaycareHappiny, MSGBOX_DEFAULT
	giveegg SPECIES_HAPPINY
	setflag FLAG_HOENN_GOT_HAPPINY_EGG
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_DaycareHappinyGot
	waitfanfare
	msgbox HoennSeek_Text_DaycareHappinyStone, MSGBOX_DEFAULT
	giveitem ITEM_OVAL_STONE
	msgbox HoennSeek_Text_DaycareHappinyHow, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_DaycareHappiny:
	.string "Oh, you've hatched an EGG of your\n"
	.string "own! Then you know how it's done.\p"
	.string "Our CHANSEY laid this one. Would\n"
	.string "you raise it for us?$"

HoennSeek_Text_DaycareHappinyGot:
	.string "{PLAYER} received the EGG!$"

HoennSeek_Text_DaycareHappinyStone:
	.string "And take this round stone too.$"

HoennSeek_Text_DaycareHappinyHow:
	.string "A baby that holds an OVAL STONE\n"
	.string "grows up during the day. That's how\l"
	.string "our CHANSEY did.$"
