"""wcopies.py HEADDIR NEWDIR ROWS.. : every external function of the new object against HEAD's (selection, bytes, call targets; cmp3.py of ED6): rows that rename the unused copy GetPItem->Get, lose it, have none, and every OTHER change.
Then the homes (self_symbols first, else the one address of reloc_bindings.tsv, as L3/own.py of ED6): each new Get / SetPointer copy with a home against Fable.exe; the ones without a home are listed"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re\nT=')])
H0,N0=sys.argv[1:3]; RW=sys.argv[3:]; G=lambda v:(v[0],v[1],[(o,ah(r)) for o,r in v[2]])
E=open(os.environ.get('FABLE_EXE') or S+'/Fable.exe','rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]; SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(ns)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SEC:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
SE={}; BI=collections.defaultdict(set)
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SE.setdefault(q[1],q[0].lower().replace('0x',''))
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: BI[q[0]].add(q[1].lower().replace('0x',''))
home=lambda s: SE.get(s) or (min(BI[s]) if len(BI.get(s,()))==1 else None)
W4=re.compile(r'\?(GetPItem|SetPItem)@\?\$CIntelligentPointer@'); N4=re.compile(r'\?(Get|SetPointer)@\?\$CIntelligentPointer@'); cnt=collections.Counter(); oth=[]; hm=collections.Counter(); used=[]
for a in RW:
    f=lambda d,w: next((p for p in(d+'/%s.obj'%a,d+'/obj/%s.obj'%a,d+'/%s.%s.obj'%(a,w)) if os.path.exists(p)),None); ph,pn=f(H0,'head'),f(N0,'new')
    if not ph or not pn: print(a,'NO OBJECT',ph,pn); cnt['no object']+=1; continue
    h,n=({ah(k):G(v) for k,v in funcs(p).items()} for p in(ph,pn)); d=[k for k in set(h)|set(n) if h.get(k)!=n.get(k)]
    for w in('Get','SetPointer'):
        o={'Get':'GetPItem','SetPointer':'SetPItem'}[w]; x=[k for k in d if k not in n and W4.match(k) and W4.match(k)[1]==o]; y=[k for k in d if k not in h and N4.match(k) and N4.match(k)[1]==w]
        t='renamed' if x and len(x)==len(y) else 'lost' if x and not y else 'partly (%d gone, %d new)'%(len(x),len(y)) if x or y else 'none at HEAD'
        cnt[o+' '+t]+=1
    for k in d:
        if not((k not in n and W4.match(k)) or (k not in h and N4.match(k))): oth.append((a,k,h.get(k) and (h[k][0],len(h[k][1])),n.get(k) and (n[k][0],len(n[k][1]))))
    for k,(s,b,R) in n.items():
        if N4.match(k) and k not in h:
            z=home(k); m={i for o,_ in R for i in range(o,o+4)}; r=rd(int(z,16),len(b)) if z else None
            hm[(k,z or 'no home','' if not z else 'EQUAL' if all(i in m or b[i]==r[i] for i in range(len(b))) else 'DIFFERS')]+=1
            u=[j for j,v in n.items() if any(q==k for _,q in v[2])]
            if u: used.append((a,k,u))
print(len(RW),'rows',dict(cnt)); print('other functions that change:',len(oth)); [print('  ',*x) for x in oth[:20]]; print('new copies that something refers to:',len(used),used[:4])
for (k,z,e),n in hm.most_common(): print('  x%d'%n,z,e,k)
