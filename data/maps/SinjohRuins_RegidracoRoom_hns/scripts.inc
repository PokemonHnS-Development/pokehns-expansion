SinjohRuins_RegidracoRoom_hns_MapScripts::
	.byte 0

SinjohRuins_RegidragoRoom_EventScript_Regidrago::
	lock
	faceplayer
	playmoncry SPECIES_REGIDRAGO, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_REGIDRAGO, 80
	special BattleSetup_StartLegendaryBattle
	waitstate
	setvar VAR_0x8004, FLAG_HOENN_RESPAWN_REGIDRAGO @ Hoenn & Seek 2.3 P15: knocked out = back tomorrow
	special HoennRespawnBattleEnded
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SinjohRuins_RegidragoRoom_EventScript_RegidragoRan
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SINJOHRUINS_REGIDRAGO
	setflag FLAG_HIDE_SINJOHRUINS_REGIDRAGO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SinjohRuins_RegidragoRoom_EventScript_RegidragoRan::
	release
	end
