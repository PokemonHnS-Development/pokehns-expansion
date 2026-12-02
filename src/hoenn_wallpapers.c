// Hoenn & Seek 2.1-33: the box wallpapers Hoenn & Seek adds (a lane B part,
// built by lane A, so it uses lane A's IDs).
//
// The pictures are data: data/hoenn/wallpapers.json -> tools/hoenn/gen_hoenn_wallpapers.py
// -> graphics/pokemon_storage/wallpapers/hoenn/<key>/ + include/constants/hoenn_wallpapers.h
// + src/data/hoenn_wallpapers.h. They get IDs 17 on, after Emerald's 16 and
// WALDA's FRIENDS (16): a box saves its wallpaper as one byte, so the list is
// append only.
//
// The storage menu (src/pokemon_storage_system.c) gets three more sets after
// ETCETERA: JOHTO-KANTO and HOENN (always there, four places each) and AWARDS,
// shown once something in it is unlocked:
//   ONIX, STARMIE, PIDGEOT  BROCK's, MISTY's and BLUE's weekend chains done
//   GARCHOMP, SALAMENCE, MACHAMP  first win over BRIDGETTE, AIDAN, BROCK (the friends)
//   PANGEA   (in HOENN, 2.2-37) the heart's gate in SUNKEN RUINS opened
//   FRIENDS  WALDA's wallpaper moves here from the set list, so the set menu
//            stays at seven rows (the most the menu window fits).
// Every wallpaper's menu ID is MENU_FOREST + its wallpaper ID, so the storage
// code's own "menu ID - MENU_WALLPAPERS_START" works for them unchanged.
//
// The news: when an award unlocks, the scene that unlocked it runs
// HoennSeek_EventScript_WallpaperNews, which names it once
// (VAR_HOENN_WALLPAPER_NEWS keeps a bit per award).
#include "global.h"
#include "event_data.h"
#include "hoenn.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "constants/hoenn_events_2_1.h"
#include "constants/hoenn_events_2_2.h"
#include "constants/hoenn_wallpapers.h"

#if IS_HNS

#define HOENN_WALLPAPER_SETS
#include "data/hoenn_wallpapers.h"

#define WALLPAPER_FRIENDS_ID 16 // Emerald's WALLPAPER_FRIENDS (src/data/wallpapers.h keeps that enum private)

static const u8 sText_Awards[] = _("AWARDS");
static const u8 sText_Hoenn[] = _("HOENN");

STATIC_ASSERT(HOENN_WALLPAPER_COUNT <= 16, HoennWallpaperNewsFitsAVar);

bool32 HoennWallpaperUnlocked(u32 wallpaper)
{
    switch (wallpaper)
    {
    case HOENN_WALLPAPER_ONIX:
        return VarGet(VAR_HOENN_CHAIN_BROCK) >= HOENN_CHAIN_DONE;
    case HOENN_WALLPAPER_STARMIE:
        return VarGet(VAR_HOENN_CHAIN_MISTY) >= HOENN_CHAIN_DONE;
    case HOENN_WALLPAPER_PIDGEOT:
        return VarGet(VAR_HOENN_CHAIN_BLUE) >= HOENN_CHAIN_DONE;
    // A friend's level var is set by every normal win (0 = never won);
    // a HARD win sets its own flag instead.
    case HOENN_WALLPAPER_GARCHOMP:
        return VarGet(VAR_HOENN_FRIEND_LV_BRIDGETTE) != 0 || FlagGet(FLAG_HOENN_HARD_BEAT_BRIDGETTE);
    case HOENN_WALLPAPER_SALAMENCE:
        return VarGet(VAR_HOENN_FRIEND_LV_AIDAN) != 0 || FlagGet(FLAG_HOENN_HARD_BEAT_AIDAN);
    case HOENN_WALLPAPER_MACHAMP:
        return VarGet(VAR_HOENN_FRIEND_LV_BROCK) != 0 || FlagGet(FLAG_HOENN_HARD_BEAT_BROCK);
    // 2.2-37: HOENN's fifth, once the heart's gate in SUNKEN RUINS has opened.
    case HOENN_WALLPAPER_PANGEA:
        return FlagGet(FLAG_HOENN_PANGEA_GATE_OPENED);
    default:
        return TRUE;
    }
}

// Fills out[] (room for 7) with the wallpaper IDs set `set` shows now, in menu
// order, and returns how many.
u32 HoennWallpaperSetList(u32 set, u8 *out)
{
    u32 i, n = 0;

    if (set >= HOENN_WALLPAPER_SET_COUNT)
        return 0;
    for (i = 0; i < sHoennWallpaperSetSizes[set] && n < 7; i++)
    {
        if (HoennWallpaperUnlocked(sHoennWallpaperSets[set][i]))
            out[n++] = sHoennWallpaperSets[set][i];
    }
    if (set == HOENN_WALLPAPER_SET_AWARDS && IsWaldaWallpaperUnlocked() && n < 7)
        out[n++] = WALLPAPER_FRIENDS_ID;
    return n;
}

bool32 HoennWallpaperSetShown(u32 set)
{
    u8 list[7];
    return HoennWallpaperSetList(set, list) != 0;
}

// specialvar VAR_RESULT, HoennWallpaperTakeNews: TRUE (and the wallpaper's
// name in STR_VAR_1, its set in STR_VAR_2) for the first unlocked award (or
// PANGEA, 2.2-37) not announced yet, which is then marked announced.
u16 HoennWallpaperTakeNews(void)
{
    u32 i, news = VarGet(VAR_HOENN_WALLPAPER_NEWS);

    for (i = 0; i < HOENN_WALLPAPER_COUNT; i++)
    {
        u32 id = HOENN_WALLPAPER_FIRST + i;
        if (!(news & (1 << i)) && HoennWallpaperUnlocked(id))
        {
            bool32 award = FALSE;
            u32 k;
            for (k = 0; k < sHoennWallpaperSetSizes[HOENN_WALLPAPER_SET_AWARDS]; k++)
                award |= (sHoennWallpaperSets[HOENN_WALLPAPER_SET_AWARDS][k] == id);
            if (!award && id != HOENN_WALLPAPER_PANGEA)
                continue;
            VarSet(VAR_HOENN_WALLPAPER_NEWS, news | (1 << i));
            StringCopy(gStringVar1, sHoennWallpaperNames[i]);
            StringCopy(gStringVar2, award ? sText_Awards : sText_Hoenn);
            return TRUE;
        }
    }
    return FALSE;
}

#endif // IS_HNS
