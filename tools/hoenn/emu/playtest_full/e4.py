from gymrun import *
TEAM=[('SPECIES_TYPHLOSION',56,'ITEM_CHARCOAL',['MOVE_FLAMETHROWER','MOVE_SWIFT','MOVE_QUICK_ATTACK','MOVE_SMOKESCREEN']),
('SPECIES_HOUNDOOM',56,'ITEM_BLACK_GLASSES',['MOVE_CRUNCH','MOVE_FLAMETHROWER','MOVE_ROAR','MOVE_LEER']),
('SPECIES_LAPRAS',56,'ITEM_NEVER_MELT_ICE',['MOVE_ICE_BEAM','MOVE_SURF','MOVE_BODY_SLAM','MOVE_CONFUSE_RAY']),
('SPECIES_AMPHAROS',56,'ITEM_SITRUS_BERRY',['MOVE_THUNDERBOLT','MOVE_TACKLE','MOVE_THUNDER_WAVE','MOVE_GROWL']),
('SPECIES_ALAKAZAM',56,'ITEM_TWISTED_SPOON',['MOVE_PSYCHIC','MOVE_SHADOW_BALL','MOVE_DISABLE','MOVE_KINESIS']),
('SPECIES_MAMOSWINE',56,'ITEM_SITRUS_BERRY',['MOVE_EARTHQUAKE','MOVE_ICE_FANG','MOVE_AMNESIA','MOVE_MIST'])]
def order(lead):
    t=list(TEAM); i=[x[0] for x in t].index(lead); return [t[i]]+t[:i]+t[i+1:]
def room(prev, tag, team, m, ex, ey, ups, talkn=10):
    d = f"full/gym/{tag}"
    set_party(prev, f"{d}_party.ss", team)
    warp(f"{d}_party.ss", f"{d}_w.ss", m, ex, ey, settle=400)
    run(f"{d}_w.ss", [f"shot {d}_00in.png"] + ["press UP 16", "wait 8"] * ups + ["wait 30", f"shot {d}_01front.png"], f"{d}_in.ss")
    print(tag, "at", T.where(f"{d}_in.ss"))
    talk_up(f"{d}_in.ss", f"{d}_talk.ss", f"{d}_t", n=talkn)
    if not mash_until_battle(f"{d}_talk.ss", d): print("no battle"); return None
    s = f"{d}_talk.ss"
    for k in range(3):
        import smart
        won, texts = smart.battle(s, f"{d}_after.ss", tag=f"gym/{tag}b{k}", max_chunks=40)
        s = f"{d}_after.ss"
        if not fp.in_battle(s): break
    print(tag, "won?", won, "party", fp.party(s))
    print("\n".join(t for t in texts if "What will" not in t and "TYPE/" not in t)[-700:])
    c = []
    for i in range(14): c += ["press A 4", "wait 70", f"shot {d}z_{i:02d}.png"]
    c += ["press B 4", "wait 60"] * 10
    run(s, c, f"{d}_done.ss")
    print(tag, "where", T.where(f"{d}_done.ss"))
    return f"{d}_done.ss"
