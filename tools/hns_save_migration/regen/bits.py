"""Write ../data/bits_<v>.json: bit offset and width of every BoxPokemon / substruct field, read from the
initialised data devkitARM emits for each field set to all ones (so the real bitfield packing is used).
usage: python3 bits.py v1|v2"""
import re,subprocess,sys,json
v=sys.argv[1]
src=open(f'{v}/include/pokemon.h').read()
out={}
lines=['#include "global.h"','#include "pokemon.h"']
fields=[]
for st in ['PokemonSubstruct0','PokemonSubstruct1','PokemonSubstruct2','PokemonSubstruct3','BoxPokemon']:
    body=re.search(r'struct '+st+r'\s*\{(.*?)\n\};',src,re.S).group(1)
    body=re.sub(r'//.*','',body); body=re.sub(r'/\*.*?\*/','',body,flags=re.S)
    if st=='BoxPokemon': body=body.split('union')[0]
    for m in re.finditer(r'^\s*(?:enum\s+)?\w+\s+(\w+)(\[[^\]]+\])?\s*(?::\s*\d+)?;',body,re.M):
        f,arr=m.group(1),m.group(2)
        if f.startswith('unused') or f.startswith('padding'): continue
        sym=f'p_{st}_{f}'
        init=f'{{.{f}={{0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF}}}}' if arr else f'{{.{f}=-1}}'
        lines.append(f'const struct {st} {sym} = {init};'); fields.append((st,f,sym))
open(f'b_{v}.c','w').write('\n'.join(lines)+'\n')
r=subprocess.run(['/opt/devkitpro/devkitARM/bin/arm-none-eabi-gcc','-mthumb','-mabi=apcs-gnu','-march=armv4t','-std=gnu17','-DMODERN=1','-DPOKEMON_HNS=1','-w','-S','-o',f'b_{v}.s','-iquote',f'{v}/include','-iquote',f'{v}/gflib','-iquote',v,f'b_{v}.c'],capture_output=True,text=True)
if r.returncode: print(r.stderr[:3000]); sys.exit(1)
asm=open(f'b_{v}.s').read()
for st,f,sym in fields:
    blk=re.search(rf'^{sym}:\n(.*?)(?=^\s*\.(?:global|section|size|type)|\Z|^\w+:)',asm,re.S|re.M).group(1)
    data=bytearray()
    for kind,val in re.findall(r'\.(byte|short|word|space|ascii)\s+(.+)',blk):
        if kind=='byte': data+=bytes([int(val,0)&0xff])
        elif kind=='short': data+=(int(val,0)&0xffff).to_bytes(2,'little')
        elif kind=='word': data+=(int(val,0)&0xffffffff).to_bytes(4,'little')
        elif kind=='space': data+=bytes(int(val.split(',')[0],0))
    n=int.from_bytes(data,'little'); bits=[i for i in range(len(data)*8) if n>>i&1]
    out[f'{st}.{f}']=(bits[0],len(bits)) if bits else None
json.dump(out,open(f'../data/bits_{v}.json','w'),indent=0)
for k,val in out.items(): print(k,val)
