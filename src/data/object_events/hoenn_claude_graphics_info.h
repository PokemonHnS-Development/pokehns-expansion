// Hoenn & Seek 2.2-30: CLAUDE's frame table and graphics info (pic in hoenn_claude.h).
static const struct SpriteFrameImage sPicTable_Claude[] = {
    overworld_frame(gObjectEventPic_Claude, 2, 4, 0),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 1),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 2),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 3),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 4),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 5),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 6),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 7),
    overworld_frame(gObjectEventPic_Claude, 2, 4, 8),
};
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Claude = {TAG_NONE, OBJ_EVENT_PAL_TAG_CLAUDE, OBJ_EVENT_PAL_TAG_NONE, 256, 16, 32, 5, SHADOW_SIZE_S, FALSE, FALSE, TRACKS_NONE, &gObjectEventBaseOam_16x32, sOamTables_16x32, sAnimTable_Standard, sPicTable_Claude, gDummySpriteAffineAnimTable};
