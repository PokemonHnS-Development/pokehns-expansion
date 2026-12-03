@ Hoenn & Seek 2.3 P13: HM10 TELEPORT, SABRINA's gift.
@
@ TELEPORT is appended to HnS's HM list (include/constants/tms_hms.h), so it
@ is ITEM_HM10 (912, the slot after the SEEKER'S JOURNAL) and every species
@ that learns TELEPORT in any game can be taught it. HMs here can be
@ forgotten (P_CAN_FORGET_HIDDEN_MOVE), so it costs a player nothing.
@
@ No flag: the HM can't be tossed or sold, so owning it is the record.
@ SaffronCity_Gym_hns calls HoennSeek_EventScript_SabrinaHM10 right after her
@ own TM, and HoennSeek_EventScript_SabrinaHM10Late at the top of her
@ after-battle talk, which hands it over to anyone who beat her before 2.3.

HoennSeek_EventScript_SabrinaHM10::
	msgbox HoennSeek_Text_SabrinaGiveHM10, MSGBOX_DEFAULT
	giveitem ITEM_HM_TELEPORT
	msgbox HoennSeek_Text_SabrinaExplainHM10, MSGBOX_DEFAULT
	return

HoennSeek_EventScript_SabrinaHM10Late::
	checkitem ITEM_HM_TELEPORT
	goto_if_eq VAR_RESULT, TRUE, HoennSeek_EventScript_SabrinaHM10Return
	msgbox HoennSeek_Text_SabrinaHM10Late, MSGBOX_DEFAULT
	giveitem ITEM_HM_TELEPORT
	msgbox HoennSeek_Text_SabrinaExplainHM10, MSGBOX_DEFAULT
HoennSeek_EventScript_SabrinaHM10Return::
	return

HoennSeek_Text_SabrinaGiveHM10:
	.string "And one thing more.\p"
	.string "I have seen where your road goes:\n"
	.string "far from KANTO, and back again.\p"
	.string "Take this HIDDEN MACHINE with it.$"

HoennSeek_Text_SabrinaHM10Late:
	.string "SABRINA: I knew you would come back.\p"
	.string "I have seen where your road goes:\n"
	.string "far from KANTO, and back again.\p"
	.string "Take this HIDDEN MACHINE.$"

HoennSeek_Text_SabrinaExplainHM10:
	.string "HM10 holds TELEPORT.\p"
	.string "Outside of battle, it takes you back\n"
	.string "to the last POKéMON CENTER you\l"
	.string "rested at.\p"
	.string "If you keep a SECRET BASE, it can\n"
	.string "take you there instead.$"
