# closes.py KDIR.. : which addresses of ORIG_OPEN/OPEN.tsv have one name only after the kit (its HAND.tsv applied to the HEAD pairs of the last build)
import json,re,sys,glob,os
B='LANEROOT/p9_b7/'; NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
pj=max(glob.glob(B+'k*/out/_work/head_pairs.json'),key=os.path.getmtime); P=json.load(open(pj))['pairs']; print('pairs of',pj)
O={}
for l in open('LANEROOT/sr/ORIG_OPEN/OPEN.tsv').read().split('\n')[1:]:
    q=l.split('\t'); 
    if len(q)>1: O[q[0]]=q[1]
N0={}   # target -> {(owner,symbol)}
for k,v in P.items():
    if k.endswith('#self'):
        if v: N0.setdefault(k[:-5],set()).add((k[:-5],NA(v)))
    else:
        for s,t in v: N0.setdefault(t,set()).add((k,NA(s)))
for k in sys.argv[1:]:
    ch={}; touched=set()
    for l in open(B+k+'/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[1]!=q[2]: ch[(q[0],NA(q[1]),q[3])]=NA(q[2]); touched.add(q[3])
    C=[];L=[]
    for t in sorted(touched&set(O)):
        S={(o,ch.get((o,s,t),s)) for o,s in N0.get(t,())}; n={s for o,s in S}
        # a kit's new own name of a row without a HEAD self line
        (C if len(n)==1 else L).append(t)
        if len(n)>1: rest={}; [rest.setdefault(s,[]).append(o) for o,s in S]; L[-1]=t+'('+' / '.join(','.join(sorted(v)[:3])+('+' if len(v)>3 else '') for v in sorted(rest.values(),key=len)[:3])+')'
    print('%-6s closes %2d: %s\n        touched, still split %d: %s'%(k,len(C),' '.join(C),len(L),' '.join(L)[:700]))
