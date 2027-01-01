"""who7.py ADDR.. : every place of Fable.exe's .text that refers to the address (call/jmp rel32 or dword), the landed row there and the name its lp5 object uses at that place; then every other lp5 object that holds one of the address's names"""
import sys,bisect; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
O=S+'/lanes/LK2/lp5/obj/'; vs,a,rs,ro=SEC[0]; T=EXE[ro:ro+rs]; B=a+0x400000
LEN={l.split('\t')[0].lower():int(l.split('\t')[2]) for l in open(W+'rebuild/oracles/auto-re-candidates.tsv',encoding='latin1') if l.count('\t')>2 and l.split('\t')[2].isdigit()}
R=sorted(int(x,16) for x in C() if re.fullmatch('[0-9a-f]{8}',x))
for ad in sys.argv[1:]:
    t=int(ad,16); P=[]; i=-1; p=struct.pack('<I',t)
    while (i:=T.find(p,i+1))>=0: P.append((B+i,'d'))
    for op in(b'\xe8',b'\xe9'):
        i=-1
        while (i:=T.find(op,i+1))>=0:
            if i+5<=len(T) and B+i+5+struct.unpack_from('<i',T,i+1)[0]==t: P.append((B+i+1,'r'))
    inv={s for s,A in names().items() if '%08x'%t in A}; print('===',ad,len(P),'places; names in tables:'); [print('   ',s[:200]) for s in sorted(inv)]
    byn=collections.defaultdict(list)
    for va,k in sorted(P):
        q=R[bisect.bisect(R,va)-1]; r='%08x'%q; n=None
        if va-q<max(LEN.get(r,0),1)+64 and os.path.exists(O+r+'.obj'):
            for nm,s,l,X in own(O+r+'.obj',r)[:1]:
                for o,sy,tg in X:
                    if q+o==va: n=sy
            if n is None: n='(row not equal here / outside)'
        else: n='(no row)'
        byn[n].append(r if n!='(no row)' else '%08x'%va)
    for n,L in sorted(byn.items(),key=lambda x:-len(x[1])): print('  ',len(L),n[:170],*L[:40])
