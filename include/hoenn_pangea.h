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
    // 2.2-09 (src/hoenn_pangea_behaviour_b.c, which explains each one):
    HOENN_PANGEA_BEH_POP,        // pop up and sink again (Diglett)
    HOENN_PANGEA_BEH_SPLASH,     // hop on the water with a splash (Magikarp)
    HOENN_PANGEA_BEH_DOZE,       // asleep, a breath now and then (Snorlax)
    HOENN_PANGEA_BEH_BOUNCE,     // never stops hopping (Spoink)
    HOENN_PANGEA_BEH_FACEOFF,    // keep a partner at a distance and bristle (Zangoose and Seviper)
    HOENN_PANGEA_BEH_PLAY,       // skip round a partner (Plusle and Minun)
    HOENN_PANGEA_BEH_RIDE,       // ride on a carrier's back (Lotad on Lapras)
    HOENN_PANGEA_BEH_COUNT,
};

#define HOENN_PANGEA_NO_PARTNER 0xFF

enum { HOENN_PANGEA_SPEED_SLOW, HOENN_PANGEA_SPEED_NORMAL, HOENN_PANGEA_SPEED_FAST };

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
    u8 partner;          // FOLLOW: the one ahead in the line; CHASE: the one chased; FACEOFF, PLAY: the other one; RIDE: the carrier (member index within the vignette)
    u8 pathLen;          // PATROL, SWIM_LAPS: waypoints; FLY: perches
    u16 path;            // first waypoint in the map's waypoint table
};

struct HoennPangeaVignette
{
    u8 x0, y0, x1, y1;   // its area: driven members stay inside (fliers go perch to perch)
    u16 first;           // its members: members[first ..]
    u8 count;
    u8 group;            // its species group (2.2-04), numbered per map: a group's vignettes share a spot (2.2 review: follower reactions)
    const u8 *line;      // what talking to one of them says (2.2-09), or NULL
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
    const u16 *shinies;  // 2.2-37: members that may be the shiny of the day (alone in their species on their spot)
    u8 shinyCount;
    u8 vignetteCount;    // 2.2 review: the reactions mark a whole group at once
};

// src/hoenn_pangea_behaviour.c
void HoennPangeaBehaviourReset(u32 slot);
void HoennPangeaBehaviourUpdate(const struct HoennPangeaStreamMap *map);
// ...and what 2.2-09's behaviours build on
struct ObjectEvent;
struct ObjectEventTemplate;
bool32 HoennPangeaClaimTile(s32 x, s32 y);
bool32 HoennPangeaTryStep(struct ObjectEvent *obj, const struct HoennPangeaVignette *v, u32 dir, u32 speed, bool32 flying);
bool32 HoennPangeaStepToward(struct ObjectEvent *obj, const struct HoennPangeaVignette *v, s32 tx, s32 ty, u32 speed, bool32 flying);
struct ObjectEvent *HoennPangeaObjectOfMember(const struct HoennPangeaStreamMap *map, u32 member);
s32 HoennPangeaDistance(const struct ObjectEvent *obj, s32 x, s32 y);
u32 HoennPangeaDirectionToward(const struct ObjectEvent *obj, s32 tx, s32 ty);

// src/hoenn_pangea_stream.c
const struct HoennPangeaStreamMap *HoennPangeaCurrentStreamMap(void);

// src/hoenn_pangea_behaviour_b.c (2.2-09)
void HoennPangeaBehaviourB(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                           const struct HoennPangeaVignette *v, u8 *wait, u8 *step);
void HoennPangeaRide(const struct HoennPangeaStreamMap *map, struct ObjectEvent *obj, const struct HoennPangeaMember *m,
                     struct ObjectEventTemplate *template);

// src/hoenn_pangea_reactions.c (2.2-10)
void HoennPangeaReactionsReset(void);
bool32 HoennPangeaReactionBusy(void); // 2.2 fixes (Dec 4)
void HoennPangeaReactionsUpdate(const struct HoennPangeaStreamMap *map);

#endif // GUARD_HOENN_PANGEA_H
