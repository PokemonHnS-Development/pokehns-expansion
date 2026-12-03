@ Hoenn & Seek 2.3 P16: unique Pokémon come back (Brock, Dec 3).
@ src/hoenn_respawn.c explains the design. Each one-time encounter's battle
@ script has two lines right after the battle:
@     setvar VAR_0x8004, FLAG_HOENN_RESPAWN_<NAME>
@     special HoennRespawnBattleEnded
@ which set the flag after a knockout (or if it fled) and clear it after a catch;
@ the midnight reset brings back every encounter whose flag is set. This file
@ only holds what doesn't fit in those two lines.

@ The GS BALL Celebi's scene ends the same way whether you caught it, knocked
@ it out or ran (KURT takes the ball and the shrine goes quiet), so anything
@ but a catch counts: the next day HnS's "second" Celebi waits at the shrine.
@ Called from IlexForest_EventScript_Celebi_Event (one line).
HoennSeek_EventScript_CelebiComesBack::
	setflag FLAG_HOENN_RESPAWN_CELEBI
	return
