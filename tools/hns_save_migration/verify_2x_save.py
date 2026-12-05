#!/usr/bin/env python3
"""Read back a migrated v2.0.6 save: sector checksums, party, boxes, key flags/vars.
usage: python3 verify_2x_save.py OUT.sav"""
import os,sys,json,struct; HERE=os.path.dirname(os.path.abspath(__file__))
C2=json.load(open(os.path.join(HERE,'data','consts_v2.json')))
B2=json.load(open(os.path.join(HERE,'data','bits_v2.json')))
d=open(sys.argv[1],'rb').read()
def chk(data):
    s=sum(struct.unpack('<%dI'%(len(data)//4),data))&0xffffffff; return ((s>>16)+s)&0xffff
sizes={0:3892,1:3968,2:3968,3:3968,4:3856,**{5+i:3968 for i in range(8)},13:2400}
for s in (0,1):
    secs={}; bad=[]
    for i in range(14):
        off=(s*14+i)*0x1000; sid,c,sig,cnt=struct.unpack('<HHII',d[off+0xFF4:off+0x1000])
        secs[sid]=d[off:off+0x1000]
        if sig!=0x08012025 or c!=chk(d[off:off+sizes[sid]]): bad.append(sid)
    print('slot',s,'counter',cnt,'ids',sorted(secs)==list(range(14)),'bad sectors',bad)
sb2=secs[0][:3968]; sb1=b''.join(secs[i][:3968] for i in range(1,5)); st=b''.join(secs[i][:3968] for i in range(5,14))
key=struct.unpack('<I',sb2[172:176])[0]
print('saveVersion',struct.unpack('<H',sb1[:2])[0],'money',struct.unpack('<I',sb1[1172:1176])[0]^key,'warpflags',sb2[9])
inv={v:k for k,v in C2.items() if k.startswith('SPECIES_')}; mvn={v:k for k,v in C2.items() if k.startswith('MOVE_')}
itn={v:k for k,v in C2.items() if k.startswith('ITEM_')}
ORDER=["GAEM","GAME","GMAE","GMEA","GEAM","GEMA","AGEM","AGME","AEGM","AEMG","AMGE","AMEG","EGAM","EGMA","EAGM","EAMG","EMGA","EMAG","MGAE","MGEA","MAGE","MAEG","MEGA","MEAG"]
def gb(data,f): s,n=B2[f]; return (int.from_bytes(data,'little')>>s)&((1<<n)-1)
def mon(b):
    pid,otid=struct.unpack('<II',b[:8]); k=pid^otid
    dec=b''.join(struct.pack('<I',struct.unpack('<I',b[32+i:36+i])[0]^k) for i in range(0,48,4))
    ok=(sum(struct.unpack('<24H',dec))&0xffff)==struct.unpack('<H',b[28:30])[0]
    o=ORDER[pid%24]; G,A,E,M=[dec[o.index(c)*12:o.index(c)*12+12] for c in 'GAEM']
    ivs=[gb(M,'PokemonSubstruct3.%sIV'%x) for x in ('hp','attack','defense','speed','spAttack','spDefense')]
    return dict(ok=ok,sp=inv.get(gb(G,'PokemonSubstruct0.species')),item=itn.get(gb(G,'PokemonSubstruct0.heldItem')),
      moves=[mvn.get(gb(A,'PokemonSubstruct1.move%d'%i)) for i in (1,2,3,4)],ivs=ivs,ball=gb(G,'PokemonSubstruct0.pokeball'),
      ab=gb(M,'PokemonSubstruct3.abilityNum'),exp=gb(G,'PokemonSubstruct0.experience'))
for i in range(sb1[568]):
    b=sb1[572+100*i:672+100*i]; m=mon(b[:80]); print(' party',m,'lvl',b[84],'hp',struct.unpack('<HH',b[86:90]))
bad=0;n=0
for i in range(14*30):
    b=st[4+80*i:84+80*i]
    if any(b): n+=1; m=mon(b); bad+= (not m['ok']) or m['sp'] is None
print('boxes',n,'bad',bad, 'box1 first:',mon(st[4:84]))
def flag(n): v=C2[n]; return sb1[6540+(v>>3)]>>(v&7)&1
print({n:flag(n) for n in ['FLAG_BADGE01_GET','FLAG_BADGE08_GET','FLAG_BADGE16_GET','FLAG_SYS_POKEDEX_GET','FLAG_IS_KANTO_CHAMPION','FLAG_SYS_GAME_CLEAR']})
def var(n): v=C2[n]; return struct.unpack('<H',sb1[6844+2*(v-0x4000):6846+2*(v-0x4000)])[0]
print({n:var(n) for n in ['VAR_NUM_BADGES','VAR_LEAGUE_STATE','VAR_KANTO_ROCKET_STORY_STATE','VAR_STARTER_MON']})
