@ Hoenn & Seek 2.3 P10: post-Emerald Hoenn on display.
@ Three things the player can see a year after Emerald's story: TEAM AQUA's sea
@ rescue crews (ROUTE 109's south islet, ROUTE 124's east island, ROUTE 132's
@ island in the currents), TEAM MAGMA's research camp on MT. CHIMNEY's summit
@ with one of PROF. BIRCH's aides, and SOOTOPOLIS rebuilding after the clash
@ (two workers and a VIGOROTH mover by the lake). Objects only, no flags: each
@ is always there. Their own lines are here; npc_hints.json gives each group
@ extra lines that follow your progress (ARCHIE's and MAXIE's quests, the
@ titans, JUAN's badge), taking turns with these like any hint NPC.

@ ---------------------------------------------------------------- TEAM AQUA's rescue crews

HoennSeek_EventScript_AquaRescue109::
	msgbox HoennSeek_Text_AquaRescue109, MSGBOX_NPC
	end

HoennSeek_EventScript_AquaRescue124::
	msgbox HoennSeek_Text_AquaRescue124, MSGBOX_NPC
	end

HoennSeek_EventScript_AquaRescue132::
	msgbox HoennSeek_Text_AquaRescue132, MSGBOX_NPC
	end

HoennSeek_Text_AquaRescue109:
	.string "TEAM AQUA RESCUE, ROUTE 109 post!\p"
	.string "We used to want the whole world\n"
	.string "under the sea. Now we pull people\l"
	.string "out of it.\p"
	.string "Swimmers, sailors, a TENTACOOL\n"
	.string "stuck in a fishing net.\l"
	.string "We take anyone.$"

HoennSeek_Text_AquaRescue124:
	.string "Shh. I'm watching the water.\p"
	.string "Divers come out here for the deep\n"
	.string "spots and forget how far\l"
	.string "they've gone.\p"
	.string "If you DIVE, come up slowly. And\n"
	.string "wave at me when you do.$"

HoennSeek_Text_AquaRescue132:
	.string "The currents out here could carry\n"
	.string "a WAILORD off course.\p"
	.string "We've fished out two surfers and a\n"
	.string "very embarrassed PELIPPER this week.\p"
	.string "ARCHIE says it's the most honest\n"
	.string "work TEAM AQUA has ever done.\l"
	.string "I think he's right.$"

@ ---------------------------------------------------------------- TEAM MAGMA's research camp

HoennSeek_EventScript_MagmaCampScientist::
	msgbox HoennSeek_Text_MagmaCampScientist, MSGBOX_NPC
	end

HoennSeek_EventScript_MagmaCampGrunt::
	msgbox HoennSeek_Text_MagmaCampGrunt, MSGBOX_NPC
	end

HoennSeek_EventScript_MagmaCampAide::
	msgbox HoennSeek_Text_MagmaCampAide, MSGBOX_NPC
	end

HoennSeek_Text_MagmaCampScientist:
	.string "Temperature, up two degrees since\n"
	.string "dawn. Gas, normal. Mood of the\l"
	.string "mountain, grumpy.\p"
	.string "TEAM MAGMA's camp measures the\n"
	.string "crater every hour, day and night.\p"
	.string "We once tried to make the land\n"
	.string "bigger. Now we just try to know\l"
	.string "when it wants to.$"

HoennSeek_Text_MagmaCampGrunt:
	.string "Careful near the edge. The ash\n"
	.string "gets everywhere.\p"
	.string "LAVARIDGE TOWN gets our readings\n"
	.string "first now. If the mountain wakes,\l"
	.string "they'll know before anyone.\p"
	.string "It feels good, being the ones who\n"
	.string "warn people.$"

HoennSeek_Text_MagmaCampAide:
	.string "I'm one of PROF. BIRCH's aides.\n"
	.string "He comes up here with MAXIE to\l"
	.string "measure the volcano.\p"
	.string "Today it's just me and the\n"
	.string "thermometers. And the ash.\p"
	.string "Lots of ash.$"

@ ---------------------------------------------------------------- SOOTOPOLIS, rebuilding

HoennSeek_EventScript_SootopolisWorkerM::
	msgbox HoennSeek_Text_SootopolisWorkerM, MSGBOX_NPC
	end

HoennSeek_EventScript_SootopolisWorkerF::
	msgbox HoennSeek_Text_SootopolisWorkerF, MSGBOX_NPC
	end

HoennSeek_EventScript_SootopolisMover::
	lock
	faceplayer
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
	msgbox HoennSeek_Text_SootopolisMover, MSGBOX_DEFAULT
	waitmoncry
	release
	end

HoennSeek_Text_SootopolisWorkerM:
	.string "When the two giants fought, the\n"
	.string "rain came down so hard it cracked\l"
	.string "the stone.\p"
	.string "We're fixing the walls one block at\n"
	.string "a time. Sootopolis stone, cut from\l"
	.string "the crater itself.\p"
	.string "It took a thousand years to build\n"
	.string "this city. It can take us a few to\l"
	.string "fix it.$"

HoennSeek_Text_SootopolisWorkerF:
	.string "Half the houses on this side still\n"
	.string "leak when it rains.\p"
	.string "We hired VIGOROTH movers from\n"
	.string "LITTLEROOT to carry the stone. They\l"
	.string "never get tired.\p"
	.string "...I do, though.$"

HoennSeek_Text_SootopolisMover:
	.string "VIGOROTH: Vigo! Vigo!\p"
	.string "It's carrying a block of white\n"
	.string "stone twice its size, and grinning.$"
