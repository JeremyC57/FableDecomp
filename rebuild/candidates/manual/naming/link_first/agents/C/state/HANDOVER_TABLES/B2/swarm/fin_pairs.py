import csv,collections,sys
sys.path.insert(0,'.')
from plan_pairs import f,pos
lane={k:int(v[1]) for k,v in pos.items()}
D={r['kit']:r for r in csv.DictReader(open('DEPS.tsv'),delimiter='\t')}
PL=[r for r in csv.DictReader(open('PLAN_FINAL.tsv'),delimiter='\t')]
own={}
for r in PL:
    for q in [r['kit']]+[x for x in r['joined_with'].split(' + ') if x!='-']: own[q]=r['kit']
req={}
for r in PL: req[r['kit']]=set(x.strip() for x in r['must_land_before_build'].split(','))-{'-'}
pl={r['kit']:int(r['place']) for r in PL}; wv={r['kit']:int(r['wave']) for r in PL}
DONE={'C_LASTTABLES_1','C_LASTTABLES_2','C_ACTIONDTOR_1','C_SHARED_3','C_WHDR_ENG','C_WHDR_STL','C_HOMENAME_4','C_WEATHER_1'}
sh=collections.defaultdict(list)
for x,v in f.items():
    ks=sorted({k for k,h in v if k not in DONE})
    for i in range(len(ks)):
        for j in range(i+1,len(ks)): sh[ks[i],ks[j]].append(x)
def closure(k,seen=None):
    seen=set() if seen is None else seen
    for a in req.get(k,()):
        a=own.get(a,a)
        if a not in seen: seen.add(a); closure(a,seen)
    return seen
print('missing own kits',set(k for k in lane if lane[k]>2)-DONE-set(own))
for (a,b),fs in sorted(sh.items()):
    if lane[a]<3 and lane[b]<3: continue
    A,B=own.get(a,a),own.get(b,b)
    if A==B: continue
    ok=A in closure(B) or B in closure(A)
    if not ok: print(a,lane[a],b,lane[b],len(fs),[x.split('/')[-1] for x in fs][:4],'waves',wv.get(A),wv.get(B))
