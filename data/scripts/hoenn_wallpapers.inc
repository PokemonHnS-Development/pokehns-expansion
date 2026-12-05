@ ==== 2.1-33: box wallpapers ====
@ The scene that unlocks an AWARDS wallpaper (a fan-favorite chain's last step,
@ a friend's battle; 2.2-37: the heart's gate, for PANGEA) calls this; it names each newly unlocked one once.
@ The rules are in src/hoenn_wallpapers.c.

HoennSeek_EventScript_WallpaperNews::
	specialvar VAR_RESULT, HoennWallpaperTakeNews
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_WallpaperNewsEnd
	playfanfare MUS_OBTAIN_ITEM
	message HoennSeek_Text_WallpaperNews
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	goto HoennSeek_EventScript_WallpaperNews @ 2.2-32: then the next one, so two unlocked together are both announced
HoennSeek_EventScript_WallpaperNewsEnd:
	return

HoennSeek_Text_WallpaperNews::
	.string "A new box wallpaper, {STR_VAR_1},\n"
	.string "was added to your PC's {STR_VAR_2}!$"
