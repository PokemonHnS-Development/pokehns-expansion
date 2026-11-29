import re
import fp
from enumval import ev
T_ = "NONE NORMAL FIGHTING FLYING POISON GROUND ROCK BUG GHOST STEEL MYSTERY FIRE WATER GRASS ELECTRIC PSYCHIC ICE DRAGON DARK FAIRY".split()
# attacker -> {defender: mult}
CH = {
 'NORMAL': {'ROCK':.5,'GHOST':0,'STEEL':.5},
 'FIRE': {'FIRE':.5,'WATER':.5,'GRASS':2,'ICE':2,'BUG':2,'ROCK':.5,'DRAGON':.5,'STEEL':2},
 'WATER': {'FIRE':2,'WATER':.5,'GRASS':.5,'GROUND':2,'ROCK':2,'DRAGON':.5},
 'ELECTRIC': {'WATER':2,'ELECTRIC':.5,'GRASS':.5,'GROUND':0,'FLYING':2,'DRAGON':.5},
 'GRASS': {'FIRE':.5,'WATER':2,'GRASS':.5,'POISON':.5,'GROUND':2,'FLYING':.5,'BUG':.5,'ROCK':2,'DRAGON':.5,'STEEL':.5},
 'ICE': {'FIRE':.5,'WATER':.5,'GRASS':2,'ICE':.5,'GROUND':2,'FLYING':2,'DRAGON':2,'STEEL':.5},
 'FIGHTING': {'NORMAL':2,'ICE':2,'POISON':.5,'FLYING':.5,'PSYCHIC':.5,'BUG':.5,'ROCK':2,'GHOST':0,'DARK':2,'STEEL':2,'FAIRY':.5},
 'POISON': {'GRASS':2,'POISON':.5,'GROUND':.5,'ROCK':.5,'GHOST':.5,'STEEL':0,'FAIRY':2},
 'GROUND': {'FIRE':2,'ELECTRIC':2,'GRASS':.5,'POISON':2,'FLYING':0,'BUG':.5,'ROCK':2,'STEEL':2},
 'FLYING': {'ELECTRIC':.5,'GRASS':2,'FIGHTING':2,'BUG':2,'ROCK':.5,'STEEL':.5},
 'PSYCHIC': {'FIGHTING':2,'POISON':2,'PSYCHIC':.5,'DARK':0,'STEEL':.5},
 'BUG': {'FIRE':.5,'GRASS':2,'FIGHTING':.5,'POISON':.5,'FLYING':.5,'PSYCHIC':2,'GHOST':.5,'DARK':2,'STEEL':.5,'FAIRY':.5},
 'ROCK': {'FIRE':2,'ICE':2,'FIGHTING':.5,'GROUND':.5,'FLYING':2,'BUG':2,'STEEL':.5},
 'GHOST': {'NORMAL':0,'PSYCHIC':2,'GHOST':2,'DARK':.5},
 'DRAGON': {'DRAGON':2,'STEEL':.5,'FAIRY':0},
 'DARK': {'FIGHTING':.5,'PSYCHIC':2,'GHOST':2,'DARK':.5,'FAIRY':.5},
 'STEEL': {'FIRE':.5,'WATER':.5,'ELECTRIC':.5,'ICE':2,'ROCK':2,'STEEL':.5,'FAIRY':2},
 'FAIRY': {'FIRE':.5,'FIGHTING':2,'POISON':.5,'DRAGON':2,'DARK':2,'STEEL':.5},
}
MOVES = {  # name: (type, power)
 'FLAMETHROWER':('FIRE',90),'EARTHQUAKE':('GROUND',100),'QUICK_ATTACK':('NORMAL',40),'SURF':('WATER',90),
 'ICE_BEAM':('ICE',90),'BODY_SLAM':('NORMAL',85),'THUNDERBOLT':('ELECTRIC',90),'POWER_GEM':('ROCK',80),
 'PSYCHIC':('PSYCHIC',90),'SHADOW_BALL':('GHOST',80),'ENERGY_BALL':('GRASS',90),'ICE_FANG':('ICE',65),
 'STONE_EDGE':('ROCK',100),'CRUNCH':('DARK',80),'SLUDGE_BOMB':('POISON',90),'CROSS_CHOP':('FIGHTING',100),
 'CLOSE_COMBAT':('FIGHTING',120),'DRAGON_CLAW':('DRAGON',80),'DRAGON_PULSE':('DRAGON',85),'AIR_SLASH':('FLYING',75),
 'FLASH_CANNON':('STEEL',80),'IRON_HEAD':('STEEL',80),'X_SCISSOR':('BUG',80),'MOONBLAST':('FAIRY',95),
 'DAZZLING_GLEAM':('FAIRY',80),'HYDRO_PUMP':('WATER',110),'FIRE_BLAST':('FIRE',110),'BRAVE_BIRD':('FLYING',120),
 'ROCK_SLIDE':('ROCK',75),'GIGA_DRAIN':('GRASS',75),'AURA_SPHERE':('FIGHTING',80),'DARK_PULSE':('DARK',80),
 'THUNDER_PUNCH':('ELECTRIC',75),'FIRE_PUNCH':('FIRE',75),'ICE_PUNCH':('ICE',75),'OUTRAGE':('DRAGON',120),
 'DRILL_PECK':('FLYING',80),'SEED_BOMB':('GRASS',80),'POISON_JAB':('POISON',80),'WATERFALL':('WATER',80),
 'AERIAL_ACE':('FLYING',60),'BRICK_BREAK':('FIGHTING',75),'EARTH_POWER':('GROUND',90),'BUG_BUZZ':('BUG',90),
 'IRON_TAIL':('STEEL',100),'SHADOW_CLAW':('GHOST',70),'NIGHT_SLASH':('DARK',70),'AQUA_TAIL':('WATER',90),
 'DRAIN_PUNCH':('FIGHTING',75),'ZEN_HEADBUTT':('PSYCHIC',80),'PLAY_ROUGH':('FAIRY',90),'HURRICANE':('FLYING',110),
}
_ids = None
def ids():
    global _ids
    if _ids is None:
        names = ['MOVE_' + m for m in MOVES]
        vals = ev(*names)
        _ids = {v: m for m, v in zip(MOVES, vals)}
    return _ids
def mult(mt, dtypes):
    r = 1.0
    for d in set(dtypes):
        r *= CH.get(mt, {}).get(d, 1.0)
    return r
def pick(state):
    E = fp.E; bm = E.s("gBattleMons")
    out = E.run([f"loadstate {state}"] + [f"r16 {bm + 12 + 2*i:x}" for i in range(4)] + [f"r8 {bm + 34 + i:x}" for i in range(3)] + [f"r8 {bm + 136 + 34 + i:x}" for i in range(3)] + [f"r8 {bm + 37 + i:x}" for i in range(4)])
    v = [int(l.split(": ")[1], 16) for l in out]
    pps = v[10:14]
    moves, mytypes, ftypes = v[:4], [T_[x] if x < len(T_) else '?' for x in v[4:7]], [T_[x] if x < len(T_) else '?' for x in v[7:10]]
    best, bi = -1, 0
    for i, m in enumerate(moves):
        nm = ids().get(m)
        if pps[i] == 0: continue
        if not nm:
            if best < 0: best, bi = 0, i
            continue
        t, p = MOVES[nm]
        sc = p * mult(t, ftypes) * (1.5 if t in mytypes else 1)
        if sc > best: best, bi = sc, i
    return [[], ["RIGHT"], ["DOWN"], ["DOWN", "RIGHT"]][bi]
def battle(state_in, state_out, tag, max_chunks=40):
    s, texts = state_in, []
    E = fp.E
    for k in range(max_chunks):
        if not fp.in_battle(s): return True, texts
        mk = pick(s)
        # wait for the action menu first: an A eaten by text sends the move keys to the action
        # menu, and DOWN+RIGHT there is RUN (a forfeit prompt in friend and League battles)
        c = ["wait 60", "press UP 2", "wait 3", "press LEFT 2", "wait 3", "press A 4", "wait 25", "press UP 2", "wait 3", "press LEFT 2", "wait 3"]
        c += sum([[f"press {m} 2", "wait 3"] for m in mk], []) + ["press A 4", "wait 60"]
        c += sum([["press A 4", "wait 45"] + E.text_cmds(48) for _ in range(6)], [])
        c += ["shot"]
        out = fp.run(s, c, state_out, f"{tag}{k:02d}")
        vals = [int(l.split(": ")[1], 16) for l in out.splitlines() if re.match(r"^[0-9a-f]{8}: ", l)]
        for j in range(len(vals) // 96):
            t, bt = E.parse_text(vals[j * 96:(j + 1) * 96], 48)
            if bt and (not texts or texts[-1] != bt): texts.append(bt)
        s = state_out
        E.unstick_party(s)
    return not fp.in_battle(s), texts
