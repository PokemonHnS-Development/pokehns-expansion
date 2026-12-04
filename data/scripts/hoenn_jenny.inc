@ Hoenn & Seek 2.3 P11: OFFICER JENNY's city cases. Design: src/hoenn_jenny.c and
@ hoenn-docs/2.3-jenny.md. Every case's texts and its lead's script are generated
@ (tools/hoenn/gen_hoenn_jenny.py → hoenn_jenny_cases.inc, included at the end);
@ this file is her talk script, which is the same for every case and sister.

@ ---------------------------------------------------------------- her objects
@ One script per sister (her objects in every city of her region run it).
HoennSeek_EventScript_Jenny_JOHTO::
	setvar VAR_0x8004, HOENN_JENNY_JOHTO
	goto HoennSeek_EventScript_Jenny

HoennSeek_EventScript_Jenny_KANTO::
	setvar VAR_0x8004, HOENN_JENNY_KANTO
	goto HoennSeek_EventScript_Jenny

HoennSeek_EventScript_Jenny_HOENN::
	setvar VAR_0x8004, HOENN_JENNY_HOENN
	goto HoennSeek_EventScript_Jenny

@ VAR_0x8004 = the region. HoennJennyState says what this talk does.
HoennSeek_EventScript_Jenny::
	lock
	faceplayer
	specialvar VAR_RESULT, HoennJennyState
	switch VAR_RESULT
	case HOENN_JENNY_WAIT, HoennSeek_EventScript_JennyWait
	case HOENN_JENNY_BRIEF, HoennSeek_EventScript_JennyBrief
	case HOENN_JENNY_BRIEF_DONE, HoennSeek_EventScript_JennyBriefDone
	case HOENN_JENNY_REMIND, HoennSeek_EventScript_JennyRemind
	case HOENN_JENNY_REPORT, HoennSeek_EventScript_JennyReport
	goto HoennSeek_EventScript_JennyDone

HoennSeek_EventScript_JennyWait:
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_WAIT
	callstd MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennyBrief:
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_BRIEF
	callstd MSGBOX_DEFAULT
	special HoennJennyBriefed
	release
	end

@ An event lead that's already done (the ICE PATH's SNEASEL found before she
@ asked): "you already did it?", then straight to the report.
HoennSeek_EventScript_JennyBriefDone:
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_ALREADY
	callstd MSGBOX_DEFAULT
	special HoennJennyBriefed
	goto HoennSeek_EventScript_JennyReport

HoennSeek_EventScript_JennyRemind:
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_REMIND
	callstd MSGBOX_DEFAULT
	release
	end

@ The report: her thanks, the reward, the case solved, then where she's off to.
@ She leaves on foot (fades out); the next map load keeps her away. After the
@ region's last case she stays, and the finale gives the sisters' thank-you.
HoennSeek_EventScript_JennyReport:
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_REPORT
	callstd MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennJennyReward
	call_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_JennyGiveReward
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_MOVE
	callstd MSGBOX_DEFAULT
	specialvar VAR_RESULT, HoennJennySolve
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_JennyFinale
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

@ giveitem with VAR_0x8005 (item) and VAR_0x8006 (count). The bag can be full: the
@ case is still solved (the reward is small); she says so.
HoennSeek_EventScript_JennyGiveReward:
	giveitem VAR_0x8005, VAR_0x8006
	call_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JennyBagFull
	return

HoennSeek_EventScript_JennyBagFull:
	msgbox HoennSeek_Text_JennyBagFull, MSGBOX_DEFAULT
	return

@ Every case of the region is solved. She stays in this city for good.
HoennSeek_EventScript_JennyDone:
	specialvar VAR_RESULT, HoennJennyFinaleOwed
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_JennyFinale
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_DONE
	callstd MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- the finale
@ The first region you finish gives the GROWLITHE partner, the second a FIRE
@ STONE, the third RARE CANDY. If there's no room for the GROWLITHE she keeps it
@ until you come back (HoennJennyFinaleOwed).
HoennSeek_EventScript_JennyFinale:
	specialvar VAR_RESULT, HoennJennyFinale
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_JennyGrowlithe
	case 1, HoennSeek_EventScript_JennyFireStone
	case 2, HoennSeek_EventScript_JennyThirdThanks
	release
	end

HoennSeek_EventScript_JennyGrowlithe:
	msgbox HoennSeek_Text_JennyGrowlitheOffer, MSGBOX_DEFAULT
	bufferspeciesname STR_VAR_1, SPECIES_GROWLITHE
	givemon SPECIES_GROWLITHE, VAR_0x8005, ball=ITEM_LUXURY_BALL, abilityNum=0, move1=MOVE_EXTREME_SPEED, move2=MOVE_FLAME_WHEEL, move3=MOVE_BITE, move4=MOVE_ODOR_SLEUTH
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennSeek_EventScript_JennyGrowlitheNoRoom
	setflag FLAG_HOENN_JENNY_GOT_GROWLITHE
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_GROWLITHE
	call Common_EventScript_GiftMon
	msgbox HoennSeek_Text_JennyGrowlitheJoined, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennyGrowlitheNoRoom:
	msgbox HoennSeek_Text_JennyGrowlitheNoRoom, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennyFireStone:
	msgbox HoennSeek_Text_JennyFireStoneOffer, MSGBOX_DEFAULT
	giveitem ITEM_FIRE_STONE
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JennyThanksBagFull
	setflag FLAG_HOENN_JENNY_GOT_SECOND
	msgbox HoennSeek_Text_JennyFireStoneAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennyThirdThanks:
	msgbox HoennSeek_Text_JennyThirdOffer, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JennyThanksBagFull
	setflag FLAG_HOENN_JENNY_GOT_THIRD
	msgbox HoennSeek_Text_JennyThirdAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennyThanksBagFull:
	msgbox HoennSeek_Text_JennyThanksBagFull, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- leads
@ Every generated lead script ends here (VAR_0x8004 = the region): the lead is
@ done and its object leaves.
HoennSeek_EventScript_JennyLeadDone::
	special HoennJennyLeadDone
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

@ ---------------------------------------------------------------- the call
@ HOENN_CALL_JENNY (from HoennSeek_EventScript_PhoneEvent21LaneB): she calls from
@ the city she's just moved to.
HoennSeek_EventScript_CallJenny::
	special HoennJennyCallBegin
	callnative HoennSeek_JennyText
	.byte HOENN_JENNY_TEXT_CALL
	setspeaker HoennSeek_Text_NameJenny
	pokenavcall 0
	goto HoennSeek_EventScript_CallEnd

@ ---------------------------------------------------------------- texts
HoennSeek_Text_NameJenny:
	.string "JENNY$"

HoennSeek_Text_JennyBagFull:
	.string "Your BAG's full? Then I'll owe you one.\n"
	.string "Case closed all the same!$"

HoennSeek_Text_JennyGrowlitheOffer:
	.string "Every JENNY has a GROWLITHE partner.\n"
	.string "My sisters and I raise the pups.\p"
	.string "This one's trained, and it's picked you.\n"
	.string "It already knows EXTREMESPEED!$"

HoennSeek_Text_JennyGrowlitheJoined:
	.string "Look after it, {PLAYER}. And if it\n"
	.string "growls at someone, trust its nose.$"

HoennSeek_Text_JennyGrowlitheNoRoom:
	.string "Your party and your BOXES are full!\n"
	.string "I'll keep the pup here until you\l"
	.string "make some room. Come back for it.$"

HoennSeek_Text_JennyFireStoneOffer:
	.string "My sister told me about you! Her\n"
	.string "GROWLITHE pup went home with you.\p"
	.string "When it's ready, it'll want this.$"

HoennSeek_Text_JennyFireStoneAfter:
	.string "A FIRE STONE makes a GROWLITHE an\n"
	.string "ARCANINE. Only when it's ready, OK?$"

HoennSeek_Text_JennyThirdOffer:
	.string "That's all three of us you've helped.\n"
	.string "My sisters said to give you these.$"

HoennSeek_Text_JennyThirdAfter:
	.string "Three regions, three JENNYs. If you\n"
	.string "ever want a badge, just say the word!$"

HoennSeek_Text_JennyThanksBagFull:
	.string "Your BAG's full! Make some room and\n"
	.string "come back. I'll keep it for you.$"

	.include "data/scripts/hoenn_jenny_cases.inc"
