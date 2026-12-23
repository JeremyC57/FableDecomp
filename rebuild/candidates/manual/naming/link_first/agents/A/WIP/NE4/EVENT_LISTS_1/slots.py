"""slots.py : where each row stands in the retail class tables of the family -> slots.tsv (address, table, slot, class)"""
import os,struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
K=os.environ['KEEP']+'/EVENT_LISTS_1/'; own=[l.split()[0] for l in open(K+'leaf.tsv')]
T=[(0x12b2828,3,'LHA::CMixerConfiguration'),(0x12b4630,3,'CFlagOverride'),(0x12b463c,8,'LHA::CAtmos'),(0x12b46fc,8,'CSoundAtmos'),(0x12b53a0,4,'LHA::CChannel'),(0x12b53b0,4,'CSoundAtmosChannel')]
T+=[(t,18,c) for t,c in((0x12b2888,'PKCTRList<CSoundAtmos>'),(0x12b2920,'middle list of CSoundAtmosList'),(0x12b29b0,'CSoundAtmosList'),(0x12b2848,'PKCTRList<CSoundAtmosChannel>'),(0x12b2968,'middle list of CSoundAtmosBankChannelList'),(0x12b28d8,'CSoundAtmosBankChannelList'),(0x12b4670,'middle list of CSoundAtmosChannelList'),(0x12b46b8,'CSoundAtmosChannelList'))]
R={}
for t,k,c in T:
    v=struct.unpack('<%dI'%k,rd(t,4*k)); print('%08x'%t,c,' '.join('%08x'%x for x in v))
    for i,x in enumerate(v): R.setdefault('%08x'%x,[]).append(('%08x'%t,i,c))
# the adapters: a table of two whose slots are rows
for a,b,c in(('00c154b0','00c154d0','PKCTRItemAdapter<CSoundAtmos>'),('00c15400','00c15420','PKCTRItemAdapter<CSoundAtmosChannel>')):
    i=d.find(struct.pack('<II',int(a,16),int(b,16))); 
    for vs,va,rs,rp in S:
        if rp<=i<rp+rs: t='%08x'%(i-rp+va+0x400000)
    R.setdefault(a,[]).append((t,0,c)); R.setdefault(b,[]).append((t,1,c)); print(t,c)
open(K+'slots.tsv','w').write(''.join('%s\t%s\t%d\t%s\n'%(a,t,i,c) for a in own for t,i,c in R.get(a,[])))
print('no slot:',[a for a in own if a not in R])
