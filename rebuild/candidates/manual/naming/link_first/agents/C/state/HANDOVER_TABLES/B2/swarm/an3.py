from an2 import *
print('== headers edited in kits of all lanes; readers in other kits')
HO={r['header']:r for r in tsv(O+'HDR_FILES.tsv')}
hed=C.defaultdict(set)
for k in ALL:
    if k in LANDED:continue
    for f in ED[k]:
        if ihdr(f):hed[f].add(k)
R=C.defaultdict(lambda:C.defaultdict(set))
newinc=C.defaultdict(lambda:C.defaultdict(set))
for k in ALL:
    if k in LANDED:continue
    for f in ED[k]:
        if isrc(f):
            r0=reach(f)&set(hed)
            t=text(k,f)
            r1=(reach(f,t)&set(hed)) if t else set()
            for h in r0:R[h][k].add(fa(f))
            for h in r1-r0:newinc[h][k].add(fa(f))
import pickle
for h,ks in sorted(hed.items(),key=lambda x:min(POS[q] for q in x[1])):
    o={k:len(v) for k,v in R[h].items() if k not in ks};n={k:sorted(v) for k,v in newinc[h].items() if k not in ks}
    if not(any(LANE[k] in '34' for k in ks) or any(LANE[k] in '34' for k in list(o)+list(n))):continue
    allr=sum(o.values())
    print(sorted(ks,key=lambda k:POS[k]),h[16:],'offbydefault' if HO.get(h[16:],{}).get('off by default')=='yes' else '', 'ownreaders',sum(len(R[h][k]) for k in ks),'readers elsewhere',allr,'in',len(o),'kits','| new includers elsewhere',n)
pass
