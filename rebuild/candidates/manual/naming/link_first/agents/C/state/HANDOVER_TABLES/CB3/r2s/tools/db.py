#!/usr/bin/env python3
"""db.py: reads every object that emits a class table named in TABLES.tsv / SLOTS.tsv and retail's table; writes work/db.pkl.
db['tables'][table] = {'addr': [..], 'len': n, 'retail': [addresses], 'emit': {object: [slot symbol or None]}}
db['self'] = {address: name}, db['addr'] = {name: {addresses}}.  Env S = scratchpad."""
import csv, os, sys, pickle, collections
S=os.environ['S']; W=S+'/wt_gen'; R=S+'/research/RS2'
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import lkcommon as L, rtti
rd=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
pe=L.PE(S+'/dl/game/Fable The Lost Chapters/Fable.exe')
want={r['table'] for r in rd(R+'/TABLES.tsv')}|{r['table'] for r in rd(R+'/SLOTS.tsv')}
slf={}; addr=collections.defaultdict(set)
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t')
    if len(w)>1: slf.setdefault(w[0],w[1]); addr[w[1]].add(w[0])
T={}
for r in rd(S+'/lanes/LK2/out4/vft/vft_copies.tsv'):
    if r['table'] in want: T.setdefault(r['table'],{'addr':r['retail'].split(),'len':int(r['retail_slots'] or 0),'emit':{},'verdict':{}})['verdict'][r['object']]=(r['verdict'],r['first_problem'],int(r['slots']))
need=collections.defaultdict(set)
for t,x in T.items():
    for o in x['verdict']: need[o].add(t)
    if len(x['addr'])==1: x['retail']=['%08x'%pe.u32(int(x['addr'][0],16)+4*k) for k in range(x['len'])]
    else: x['retail']=None
for o,ts in need.items():
    ob=L.Obj(open(f'{S}/lanes/LK2/lp4/obj/{o}.obj','rb').read())
    for nm,sec,val,scl,_ in list(ob.syms.values()):
        if sec>0 and scl==2 and nm in ts:
            rel={r[0]:r for r in ob.relocs(sec)}; n=(len(ob.data(sec))-val)//4
            T[nm]['emit'][o]=[ob.syms[rel[val+4*k][1]][0] if val+4*k in rel else None for k in range(n)]
pickle.dump({'tables':T,'self':slf,'addr':dict(addr)},open(R+'/work/db.pkl','wb'))
print(len(want),'tables wanted,',len(T),'found,',sum(len(x['emit']) for x in T.values()),'copies in',len(need),'objects; not found:',sorted(want-set(T))[:5])
print('no single address:',sum(1 for x in T.values() if len(x['addr'])!=1))
