#ifndef GUARD_HOENN_PANGEA_H
#define GUARD_HOENN_PANGEA_H

// Hoenn & Seek 2.2 (Pangea): the tables tools/hoenn/gen_hoenn_pangea.py writes
// (src/data/hoenn_pangea_vignettes.h), shared by the scene stream
// (src/hoenn_pangea_stream.c, 2.2-07) and the behaviours
// (src/hoenn_pangea_behaviour.c, 2.2-08).

// What a member does. ENGINE members just use their template's movement type
// (wander, look around, face a way); the rest are driven every frame by
// src/hoenn_pangea_behaviour.c, which explains each one.
enum HoennPangeaBehaviour
{
    HOENN_PANGEA_BEH_ENGINE,
    HOENN_PANGEA_BEH_GRAZE,      // stop, look about, nibble, take a step
    HOENN_PANGEA_BEH_FOLLOW,     // trail the vignette's leader
    HOENN_PANGEA_BEH_PATROL,     // walk a path of waypoints, pausing at each
    HOENN_PANGEA_BEH_SWIM_LAPS,  // swim a closed path without stopping
    HOENN_PANGEA_BEH_FLY,        // fly between perches, sit a while at each
    HOENN_PANGEA_BEH_CHASE,      // run after a partner; it scampers off when caught
    HOENN_PANGEA_BEH_COUNT,
};

#define HOENN_PANGEA_NO_PARTNER 0xFF

struct HoennPangeaMember
{
    u16 graphicsId;
    u8 x, y;
    u8 elevation;
    u8 movementType;     // the template's; MOVEMENT_TYPE_NONE for driven behaviours
    u8 range;            // engine wander range, or how far a grazer strays from (x, y)
    u8 behaviour;        // enum HoennPangeaBehaviour
    u16 flagId;          // 0, FLAG_DAY_POKEMON (day only) or FLAG_NIGHT_POKEMON (night only)
    u16 vignette;        // index into the map's vignettes
    u8 partner;          // FOLLOW: the one ahead in the line; CHASE: the one chased (member index within the vignette)
    u8 pathLen;          // PATROL, SWIM_LAPS: waypoints; FLY: perches
    u16 path;            // first waypoint in the map's waypoint table
};

struct HoennPangeaVignette
{
    u8 x0, y0, x1, y1;   // its area: driven members stay inside (fliers go perch to perch)
    u16 first;           // its members: members[first ..]
    u8 count;
};

struct HoennPangeaZone
{
    u8 x0, y0, x1, y1;   // inclusive, in map tiles
    u16 first, count;    // its members: members[first .. first + count - 1]
    u32 neighbours;      // a bit per zone of the same map
};

struct HoennPangeaStreamMap
{
    u16 mapId;           // MAP_GROUP << 8 | MAP_NUM, as the MAP_* constants
    const struct HoennPangeaZone *zones;
    const struct HoennPangeaMember *members;
    const struct HoennPangeaVignette *vignettes;
    const u8 (*waypoints)[2];
    u8 zoneCount;
    u8 firstSlot;        // the first pool slot's template index (after the fixed objects)
};

// src/hoenn_pangea_behaviour.c
void HoennPangeaBehaviourReset(u32 slot);
void HoennPangeaBehaviourUpdate(const struct HoennPangeaStreamMap *map);

#endif // GUARD_HOENN_PANGEA_H
