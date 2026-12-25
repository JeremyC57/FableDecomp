# onename.py KIT...: one address, one name: callee names of HAND.tsv (made by the trial; -q or no HAND.tsv: the callee lines of qk/KIT/c/*.out) against the home's name (names.txt of the kit, else self_symbols.tsv). Run in a tree at HEAD, before the build.
import sys,os
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'
H={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); H[c[0]]=c[1]
QK=1 if '-q' in sys.argv else None; B={}
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    c=l.rstrip('\n').split('\t'); B.setdefault((c[2],c[0]),[]).append(c[1])
def exe_callers(ts):
    # every call/jmp rel32 (and jcc) of Fable.exe's code section into ts, by the landed row or manifest function that holds it
    import struct,numpy as np,bisect
    b=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
    vs,v,rs,ro=struct.unpack_from('<IIII',b,o+8); T=np.frombuffer(b[ro:ro+rs],dtype=np.uint8); B=0x400000+v; i=np.nonzero((T[:-5]==0xe8)|(T[:-5]==0xe9))[0]
    r=T[i+1].astype(np.int64)|T[i+2].astype(np.int64)<<8|T[i+3].astype(np.int64)<<16|T[i+4].astype(np.int64)<<24; r=np.where(r>=1<<31,r-(1<<32),r); d=B+i+5+r; m=np.isin(d,np.array([int(x,16) for x in ts]))
    st=sorted(int(x,16) for x in H if len(x)==8 and x.strip('0123456789abcdef')==''); C={}
    for c,q in zip((B+i[m]).tolist(),d[m].tolist()):
        k=bisect.bisect_right(st,c)-1; C.setdefault('%08x'%q,set()).add('%08x'%st[k])
    return C
BT={}
for (r,a),ts in B.items():
    for t in ts: BT.setdefault(t,{})[r]=a
for K in [a for a in sys.argv[1:] if a[0]!='-']:
    LN=[]
    if os.path.exists(I+K+'/HAND.tsv') and QK is None: LN=[l.split('\t')[:4] for l in open(I+K+'/HAND.tsv').read().splitlines()[1:]]
    else:
        C=f'{I}../qk/{K}/c/'; R=[x[:8] for x in sorted(os.listdir(I+K+'/src'))]; miss=[r for r in R if not os.path.exists(C+r+'.out')]
        for r in R:
            if r in miss: continue
            for l in open(C+r+'.out',errors='replace'):
                if l.startswith('    callee '):
                    a,b=l[11:].rstrip('\n').split(' -> ')[:2]
                    for t in B.get((r,a),()): LN.append([r,a,b,t])
        if miss: print(K,'rows without a trial',len(miss),miss[:8])
    N=dict(l.rstrip('\n').split('=',1) for l in open(I+K+'/names.txt') if '=' in l); T={}; f=lambda s:s.replace('??_E','??_G',1)
    for o,old,new,t in LN:
        if new!='self': T.setdefault(t,{}).setdefault(f(new),[]).append(o)
    n=0
    for t,d in sorted(T.items()):
        h=N.get(t,H.get(t)); bad=[x for x in d if h and f(h)!=x and not (len(x)>=165 and f(h).startswith(x))]
        if bad or len(d)>1: n+=1; print(K,t,'home',h,'|',{x:d[x] for x in d})
    print(K,'targets',len(T),'to look at',n)
    # callers of the kit's renamed homes that are outside the kit and bind another name (reloc_bindings.tsv), or call it in Fable.exe and have no binding line
    KR={x.strip() for x in open(I+K+'/rows.txt')} if os.path.exists(I+K+'/rows.txt') else {x[:8] for x in os.listdir(I+K+'/src')}
    CH={a:s for a,s in N.items() if H.get(a)!=s}; EC=exe_callers(CH) if CH else {}; m=0
    for t,s in sorted(CH.items()):
        o={r:a for r,a in BT.get(t,{}).items() if r not in KR and r!=t and f(a)!=f(s)}; e=sorted(r for r in EC.get(t,()) if r not in KR and r not in BT.get(t,{}) and r!=t)
        if o: m+=1; print(K,'CALLERS',t,s[:110],'| other name:',o)
        if e and '-n' in sys.argv: print(K,'  near',t,'called from the code after the start of landed',e,'(no binding line: read it)')
    print(K,'renamed homes',len(CH),'with callers outside that keep another name',m)
