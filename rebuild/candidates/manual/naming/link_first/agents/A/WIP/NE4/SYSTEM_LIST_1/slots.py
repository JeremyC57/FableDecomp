"""slots.py : where each row stands in the retail class tables of the family -> slots.tsv (address, table, slot, class)"""
import os,struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
K=os.environ['KEEP']+'/SYSTEM_LIST_1/'; own=[l.split()[0] for l in open(K+'leaf.tsv')]
T=[(0x12b1c00,16,'PKCTRList<CStreamSoundBank>'),(0x12b1de0,17,'middle list of CSoundSystemList'),(0x12b1c98,17,'CSoundSystemList')]
R={}
for t,k,c in T:
    v=struct.unpack('<%dI'%k,rd(t,4*k)); print('%08x'%t,c,' '.join('%08x'%x for x in v))
    for i,x in enumerate(v): R.setdefault('%08x'%x,[]).append(('%08x'%t,i,c))
open(K+'slots.tsv','w').write(''.join('%s\t%s\t%d\t%s\n'%(a,t,i,c) for a in own for t,i,c in R.get(a,[])))
print('no slot:',[a for a in own if a not in R])
