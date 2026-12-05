@ Hoenn & Seek (part 20a): overworld Pokémon placed by tools/hoenn/gen_hoenn_ow_mons.py.
@ Talking to one turns it toward you, plays its cry and shows its line ("PIDGEY: Gey! Gey!",
@ 2.1.1). Pokémon objects with no script of their own run this too (HoennMonTalkScript).
HoennSeek_EventScript_OWMon::
	lock
	faceplayer
	special HoennOWMonCry
	callnative HoennSeek_MonTalkText
	callstd MSGBOX_DEFAULT
	call HoennSeek_EventScript_MonTalkNarration
	waitmoncry
	release
	end

@ 2.2-40: what the Pokémon is doing, in a box of its own after its sound (HnS's own
@ Pokémon only say "NAME: cry"; HGSS's followers are described without a label).
@ Sound-only talks have none. Called after the sound's `callstd MSGBOX_DEFAULT`.
HoennSeek_EventScript_MonTalkNarration::
	callnative HoennSeek_MonTalkNarration
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_MonTalkNarrationNone
	callstd MSGBOX_DEFAULT
HoennSeek_EventScript_MonTalkNarrationNone:
	return
