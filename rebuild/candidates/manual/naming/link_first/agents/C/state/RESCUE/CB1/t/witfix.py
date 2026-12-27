"""witfix.py KIT [write]: TABLE_CHANGES.tsv `add` lines of class tables (??_7): the witness row must hold the table's address in its bytes in Fable.exe (else build_data_vas.py drops the address from data_vas.tsv at the landing).
A witness without it is replaced by the witness of the kit's own `delete` line of the same address, when that row holds it; otherwise the line is only printed. The end of a function = the next address of auto-re-candidates.tsv."""
import bisect,os,struct,sys
K=sys.argv[1]; p=os.environ['KITS']+'/%s/TABLE_CHANGES.tsv'%K; L=[l.rstrip('\n').split('\t') for l in open(p)]
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; base=struct.unpack_from('<I',E,pe+52)[0]
S=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]; off=lambda va: next(rp+va-base-v for vs,v,rs,rp in S if v<=va-base<v+rs)
size={}
for l in open('rebuild/oracles/auto-re-candidates.tsv',encoding='utf-8',errors='replace'):
    q=l.split('\t')
    try: size[int(q[0],16)]=int(q[2])
    except (ValueError,IndexError): pass
def holds(row,va):
    a=int(row,16); n=size.get(a,0x40 if a<0x1200000 else 0x10); return struct.pack('<I',int(va,16)) in E[off(a):off(a)+n]
old={}
for q in L:
    if q[0]=='delete' and q[1].startswith('??_7'): old.setdefault(q[2].lower(),[]).append(q[3])
n=0
for q in L:
    if q[0]!='add' or not q[1].startswith('??_7') or holds(q[3],q[2]): continue
    c=[w for w in old.get(q[2].lower(),[]) if holds(w,q[2])]; print(q[1],q[2],'witness',q[3],'does not hold it ->',c[0] if c else 'no other'); n+=1
    if c: q[4]=q[4].replace('bound by '+q[3],'bound by '+c[0]); q[3]=c[0]
if sys.argv[2:]==['write']: open(p,'w').write(''.join('\t'.join(q)+'\n' for q in L))
print(K,'witnesses without the address',n)
