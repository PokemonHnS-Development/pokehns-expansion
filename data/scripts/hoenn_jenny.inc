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
@ The first region you finish gives the GROWLITHE DOLL (Aidan, Dec 4: a plush
@ instead of a GROWLITHE partner), the second a FIRE STONE, the third RARE CANDY.
@ If the PC has no room for the doll (or the BAG for an item) she keeps it until
@ you come back (HoennJennyFinaleOwed).
HoennSeek_EventScript_JennyFinale:
	specialvar VAR_RESULT, HoennJennyFinale
	switch VAR_RESULT
	case 0, HoennSeek_EventScript_JennyDoll
	case 1, HoennSeek_EventScript_JennyFireStone
	case 2, HoennSeek_EventScript_JennyThirdThanks
	release
	end

HoennSeek_EventScript_JennyDoll:
	msgbox HoennSeek_Text_JennyDollOffer, MSGBOX_DEFAULT
	givedecoration DECOR_GROWLITHE_DOLL
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_JennyDollNoRoom
	setflag FLAG_HOENN_JENNY_GOT_DOLL
	msgbox HoennSeek_Text_JennyDollAfter, MSGBOX_DEFAULT
	release
	end

HoennSeek_EventScript_JennyDollNoRoom:
	msgbox HoennSeek_Text_JennyDollNoRoom, MSGBOX_DEFAULT
	release
	end

@ A story NPC's mention (generated in hoenn_jenny_cases.inc) that isn't due.
HoennSeek_EventScript_JennyMentionReturn::
	return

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

@ ---------------------------------------------------------------- the takeover
@ While ROCKET holds GOLDENROD she's in the street with her ARCANINE, holding a
@ grunt and his KOFFING in front of the train station (HoennUpdateJenny shows
@ them; the grunt is HnS's own takeover grunt, turned to face her).
HoennSeek_EventScript_StandoffJenny::
	lock
	faceplayer
	goto_if_ge VAR_HOENN_JENNY_JOHTO, 1, HoennSeek_EventScript_StandoffJennyMet
	msgbox HoennSeek_Text_StandoffJenny, MSGBOX_DEFAULT
	goto HoennSeek_EventScript_StandoffJennyTurn
HoennSeek_EventScript_StandoffJennyMet:
	msgbox HoennSeek_Text_StandoffJennyMet, MSGBOX_DEFAULT
HoennSeek_EventScript_StandoffJennyTurn:
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceRight
	waitmovement 0
	release
	end

HoennSeek_EventScript_StandoffArcanine::
	lock
	playmoncry SPECIES_ARCANINE, CRY_MODE_ENCOUNTER
	msgbox HoennSeek_Text_StandoffArcanine, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_StandoffKoffing::
	lock
	playmoncry SPECIES_KOFFING, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_StandoffKoffing, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_EventScript_StandoffGrunt::
	lock
	msgbox HoennSeek_Text_StandoffGrunt, MSGBOX_DEFAULT
	release
	end

HoennSeek_Text_StandoffJenny:
	.string "I'm OFFICER JENNY! TEAM ROCKET has\n"
	.string "taken the RADIO TOWER, and this one\l"
	.string "tried to slip out by train.\p"
	.string "ARCANINE and I will hold the street.\n"
	.string "You look strong. Get inside!$"

HoennSeek_Text_StandoffJennyMet:
	.string "{PLAYER}, it's bad! ROCKET took the\n"
	.string "RADIO TOWER. They've got the DIRECTOR,\l"
	.string "and they're broadcasting for GIOVANNI.\p"
	.string "This one tried to slip out by train.\n"
	.string "ARCANINE has him pinned, and we'll\l"
	.string "hold the street. You get inside!\p"
	.string "Find me at the UNDERGROUND entrance\n"
	.string "when it's over.$"

HoennSeek_Text_StandoffArcanine:
	.string "ARCANINE: Grrrr!\p"
	.string "It doesn't take its eyes off the\n"
	.string "KOFFING for a second.$"

HoennSeek_Text_StandoffKoffing:
	.string "KOFFING: Kof... koffing...\p"
	.string "It's hiding behind its own smoke.$"

HoennSeek_Text_StandoffGrunt:
	.string "Don't look at me! That cop's ARCANINE\n"
	.string "has had us pinned here for an hour!\p"
	.string "KOFFING, if it moves, use SMOKESCREEN!\n"
	.string "...KOFFING? Come out from back there!$"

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

HoennSeek_Text_JennyDollOffer:
	.string "Every JENNY has a GROWLITHE partner,\n"
	.string "and every partner has a plush twin.\p"
	.string "My sisters and I give one to each\n"
	.string "TRAINER who helps us out. Here!$"

HoennSeek_Text_JennyDollAfter:
	.string "It's off duty now. Give it a good\n"
	.string "spot in your SECRET BASE, {PLAYER}.$"

HoennSeek_Text_JennyDollNoRoom:
	.string "Your PC has no room for decorations!\n"
	.string "I'll hang on to it. Come back once\l"
	.string "you've made some space.$"

HoennSeek_Text_JennyFireStoneOffer:
	.string "My sister told me about you! You've\n"
	.string "got one of our GROWLITHE plushies.\p"
	.string "If you ever raise a real GROWLITHE,\n"
	.string "it'll want this one day.$"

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

	.include "data/scripts/hoenn_jenny_kanto.inc"
	.include "data/scripts/hoenn_jenny_cases.inc"
