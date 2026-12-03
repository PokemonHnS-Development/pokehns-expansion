SinjohRuins_RegielekiRoom_hns_MapScripts::
	.byte 0

SinjohRuins_RegielekiRoom_EventScript_Regieleki::
	lock
	faceplayer
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_REGIELEKI, 80
	special BattleSetup_StartLegendaryBattle
	waitstate
	setvar VAR_0x8004, FLAG_HOENN_RESPAWN_REGIELEKI @ Hoenn & Seek 2.3 P16: knocked out = back tomorrow
	special HoennRespawnBattleEnded
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SinjohRuins_RegielekiRoom_EventScript_RegielekiRan
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SINJOHRUINS_REGIELEKI
	setflag FLAG_HIDE_SINJOHRUINS_REGIELEKI
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SinjohRuins_RegielekiRoom_EventScript_RegielekiRan::
	release
	end
