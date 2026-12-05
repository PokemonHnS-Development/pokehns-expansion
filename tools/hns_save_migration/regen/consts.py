"""Write ../data/consts_<v>.json: value of every SPECIES_/MOVE_/ITEM_/FLAG_/VAR_/TRAINER_/... constant, evaluated by
compiling the headers of checkout <v> (v1 = pokemonHnS Release-v1.2.1, v2 = pokehns-expansion Release-v2.0.6) with devkitARM.
usage: python3 consts.py v1|v2"""
import re,subprocess,sys,json,pathlib
v=sys.argv[1]
PFX='TRAINER|SPECIES|MOVE|ITEM|FLAG|VAR|GAME_STAT|BALL|ABILITY|NATIONAL_DEX|NATURE'
hdrs=['constants/species.h','constants/moves.h','constants/items.h','constants/flags.h','constants/vars.h','constants/game_stat.h','constants/pokeball.h','constants/abilities.h','constants/pokedex.h','constants/pokemon.h','constants/opponents.h','constants/trainers.h','constants/flags_hns.h','constants/vars_hns.h','constants/opponents_hns.h']
names=set()
for h in hdrs:
    p=pathlib.Path(v,'include',h)
    if not p.exists(): continue
    t=p.read_text(errors='replace')
    names|=set(re.findall(rf'^\s*#define\s+((?:{PFX})_[A-Z0-9_]+)\s+\S',t,re.M))
    names|=set(re.findall(rf'^\s*((?:{PFX})_[A-Z0-9_]+)\s*(?:=[^,\n]*)?,',t,re.M))
names=sorted(names)
inc=''.join(f'#include "{h}"\n' for h in hdrs if pathlib.Path(v,'include',h).exists())
for attempt in range(6):
    src='#include "global.h"\n'+inc+'const unsigned int probe[] = {\n'+''.join(f' (unsigned int)({n}),\n' for n in names)+'};\n'
    pathlib.Path(f'c_{v}.c').write_text(src)
    r=subprocess.run(['/opt/devkitpro/devkitARM/bin/arm-none-eabi-gcc','-mthumb','-mabi=apcs-gnu','-march=armv4t','-std=gnu17','-DMODERN=1','-DPOKEMON_HNS=1','-S','-o',f'c_{v}.s','-iquote',f'{v}/include','-iquote',f'{v}/gflib','-iquote',v,f'c_{v}.c'],capture_output=True,text=True)
    bad=set(int(m) for m in re.findall(rf'c_{v}\.c:(\d+):\d+: error',r.stderr))
    if not bad: break
    hdr=len(src.split('const unsigned')[0].splitlines())+1
    names=[n for i,n in enumerate(names) if (hdr+1+i) not in bad]
else: print(r.stderr[:2000]); sys.exit(1)
vals=re.findall(r'\.word\s+(-?\d+)',pathlib.Path(f'c_{v}.s').read_text().split('probe:')[1])
d=dict(zip(names,map(int,vals))); assert len(vals)==len(names)
json.dump(d,open(f'../data/consts_{v}.json','w'),indent=0); print(v,len(d))
