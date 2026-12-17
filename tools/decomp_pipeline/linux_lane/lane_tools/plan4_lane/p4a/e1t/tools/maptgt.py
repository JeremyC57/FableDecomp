import json,os,sys,collections,re
S=os.environ['S']; LT='tools/decomp_pipeline/linux_lane/lane_tools'; sys.path.insert(0,LT+'/naming_batch')
import census_pairs as CP
ent=CP.catalog('.'); P,miss=CP.pairs('.',S+'/census/cache',ent=ent)
tab=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>2: tab[q[0]].add(q[1])
ssr=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: ssr[q[1]].add(q[0].lower())
SD=sys.argv[1] if len(sys.argv)>1 else S+'/names11/scr'; R=json.load(open(SD+'/all.json')); out=[]
for r in R:
    a=r['e1']; em=r['parent']; res=[]
    hp=dict(P.get(a,[])) if a in P else None; pp=dict(P.get(em,[])) if em in P else None
    for x,y in ([m for m in (r.get('map') or []) if m!='RELOC_SHAPE']):
        if x=='RELOC_SHAPE': continue
        to=hp.get(x) if hp else None
        tn=pp.get(y) if pp else None
        tt=tab.get(y,set())|ssr.get(y,set())
        ok = to is not None and (to==tn or to in tt)
        res.append(dict(old=x,new=y,t_old=to,t_new_parent=tn,t_new_table=sorted(tt),ok=ok))
    r['maptgt']=res; r['map_ok']=all(z['ok'] for z in res); r['cache']=('h' if hp is not None else '-')+('p' if pp is not None else '-')
    t=open('rebuild/tests/'+ent[a]['TestSource'],errors='replace').read() if ent[a].get('TestSource') else ''
    r['test_includes']=re.findall(r'#include\s+"([^"]+)"',t)
json.dump(R,open(SD+'/all.json','w'))
import collections as C
print(C.Counter((len(r['maptgt']),r['map_ok'],r['cache']) for r in R if not r['why']))
print(C.Counter(tuple(r['test_includes']) for r in R).most_common(8))
for r in R:
    if not r['why'] and not r['map_ok']: print(r['e1'],r['cache'],[(z['old'][:40],z['new'][:40],z['t_old'],z['t_new_parent'],z['t_new_table']) for z in r['maptgt']])
