# slotderive.py <row> <obj> [retail_vft=0x...] : for each ??_7 COMDAT the object defines, the (slot symbol, retail slot target) pairs.
# Retail vftable given as ??_7X@@6B@=addr args. Prints `add` lines for pairs the table lacks (??_E / ??_G skipped), plus `have`/`other` counts.
import sys,os,struct,collections
row,obj=sys.argv[1:3]; vts={k:int(v,16) for k,v in (a.split('=') for a in sys.argv[3:])}
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def rd(v):
    v-=0x400000
    for vs,va,rs,ra in SEC:
        if va<=v<va+vs: return struct.unpack_from('<I',E,ra+v-va)[0]
R=os.environ['FABLE_ROOT']; tab=collections.defaultdict(set); selfs=collections.defaultdict(set)
for l in open(R+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t'); tab[q[1]].add(q[0])
for l in open(R+'/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t'); selfs[q[0]].add(q[1])
d=open(obj,'rb').read(); nsec=struct.unpack_from('<H',d,2)[0]; symp,nsym=struct.unpack_from('<II',d,8); oh=struct.unpack_from('<H',d,16)[0]; strt=symp+nsym*18
names=[];i=0
while i<nsym:
    e=d[symp+i*18:symp+i*18+18]; nm=e[:8]
    name=d[strt+struct.unpack_from('<I',nm,4)[0]:].split(b'\0')[0].decode('latin1') if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0').decode('latin1')
    val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',e,8); names.append((name,sec,cls,val))
    for _ in range(naux): names.append(None)
    i+=1+naux
cnt=collections.Counter()
for name,sec,cls,val in [x for x in names if x]:
    if cls!=2 or sec<=0 or name not in vts: continue
    sh=20+oh+40*(sec-1); rptr,nrel=struct.unpack_from('<I',d,sh+24)[0],struct.unpack_from('<H',d,sh+32)[0]
    for r in range(nrel):
        off,si,t=struct.unpack_from('<IIH',d,rptr+r*10); sym=names[si][0]; slot=(off-val)//4
        tgt='%08x'%rd(vts[name]+4*slot)
        if sym.startswith('??_E') or sym.startswith('??_G'): continue
        kind='have' if sym in tab[tgt] else ('other' if (tab[tgt]|selfs[tgt])-{sym} else 'add')
        cnt[kind]+=1
        if kind!='have': print(kind,name,slot,sym,tgt,sorted((tab[tgt]|selfs[tgt])-{sym})[:2],sep='\t')
print('#',dict(cnt))
