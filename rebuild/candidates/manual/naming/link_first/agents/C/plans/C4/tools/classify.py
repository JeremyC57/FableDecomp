#!/usr/bin/env python3
"""classify.py: tmp/class.tsv: per entry the PDB standing of both names, the kind of difference, the retail check per caller"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
sys.path.insert(0,W+'/tools/decomp_pipeline'); os.chdir(W)
import naming_status as NS
E=entries(); ent=CP.catalog(W); D=json.load(open(T+'/tmp/dem.json')); pdb=NS.pdb_sets(); RB=CP.retail_bytes(W); cl=claims(); bp=bplan()
desc={r['address']:r for r in tsv(W+'/rebuild/oracles/descriptive_names.tsv')}
from decor import parse
def kind(X,P):
    x,p=parse(X),parse(P)
    if not x or not p: return 'unparsed'
    # special names
    if x['q']==p['q']:
        if x['rest']==p['rest']: return 'letters'
        return 'signature'
    if x['cls']==p['cls'] and x['fn']!=p['fn']: return 'other_fn_name'
    if x['free'] and not p['free']: return 'free_for_member'
    if x['fn']==p['fn']: return 'class'
    return 'class+fn'
out=[]
for i,e in enumerate(E):
    k=kind(e['X'],e['P']); bad=[]
    for c in e['callers']:
        if c not in RB: bad.append(c+':nobytes'); continue
        a,b=CP.retail_refs(c,RB[c],e['home'])
        if not a+b: bad.append(c+':noref')
    ex=lambda s: ','.join(sorted(pdb.get(s,())))
    out.append([str(i),e['home'],k,ex(e['P']),ex(e['X']),'d' if e['home'] in desc else '','S' if NS.STANDIN.search(e['P']) else '','S' if NS.STANDIN.search(e['X']) else '',held(cl,e['home']),','.join(c+':'+held(cl,c) for c in e['callers'] if held(cl,c)),' '.join(bad),D.get(e['X'],e['X']),D.get(e['P'],e['P'])])
open(T+'/tmp/class.tsv','w').write('i\thome\tkind\tpdbP\tpdbX\tdesc\tstP\tstX\thheld\tcheld\tretail\tX\tP\n'+''.join('\t'.join(r)+'\n' for r in out))
print(C.Counter(r[2] for r in out)); print('pdbP,pdbX',C.Counter((bool(r[3]),bool(r[4])) for r in out)); print('retail not confirmed',sum(bool(r[10]) for r in out))
print(C.Counter((r[2],bool(r[8] or r[9])) for r in out))
