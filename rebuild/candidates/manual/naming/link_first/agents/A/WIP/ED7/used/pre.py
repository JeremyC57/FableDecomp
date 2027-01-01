import sys,os,collections; X=sys.argv[1]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from sdef import *
O=S+'/orphan_cache'; E=collections.defaultdict(list)
for f in os.listdir(O): E[f[:8]].append(f)
R=open(X+'/rows2').read().split(); D={l.split('\t')[0] for l in open(X+'/done.txt')}; ct=dict(); hit=[]; none=[]; 
for a in R:
    if a in D: continue
    n=set(); ok=False
    for f in E.get(a,()):
        ok=True
        for l in open(O+'/'+f,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if q[0][:1] in 'dD': n|=set(q[1:])
    p=S+'/lanes/LK2/lp5/obj/%s.obj'%a
    old=defs(p) if os.path.exists(p) else {}; n={x for x in n if old.get(x,1) in(0,1)}
    if not ok: none.append(a)
    if any(homes(a,x) for x in n if x.strip()): hit.append(a)
open(X+'/rows3','w').write('\n'.join(none+[h for h in hit if h not in set(none)])); print(len(R),len(D),'hit',len(hit),'no cache entry',len(none),'to compile',len(set(none)|set(hit)))
