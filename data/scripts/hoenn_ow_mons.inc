@ Hoenn & Seek (part 20a): overworld Pokémon placed by tools/hoenn/gen_hoenn_ow_mons.py.
@ Talking to one turns it toward you, plays its cry and shows its line ("PIDGEY: Gey! Gey!",
@ 2.1.1). Pokémon objects with no script of their own run this too (HoennMonTalkScript).
HoennSeek_EventScript_OWMon::
	lock
	faceplayer
	special HoennOWMonCry
	callnative HoennSeek_MonTalkText
	callstd MSGBOX_DEFAULT
	waitmoncry
	release
	end
