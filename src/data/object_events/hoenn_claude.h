// Hoenn & Seek 2.2-30: CLAUDE, the warm light in THE HEART (2.2-06's option C, the Spark).
// graphics/hoenn/claude/claude_overworld.png comes from tools/hoenn/install_claude_sprite.py:
// 10 frames of 16x32 stacked vertically, with a palette of its own (tag 0x11A0). CLAUDE never
// walks; MOVEMENT_TYPE_WALK_IN_PLACE_DOWN plays frames 3, 0, 4, 0, which bob and pulse the light.
const u32 gObjectEventPic_Claude[] = INCBIN_U32("graphics/hoenn/claude/claude_overworld.4bpp");
const u16 gObjectEventPal_Claude[] = INCBIN_U16("graphics/hoenn/claude/claude_overworld.gbapal");

