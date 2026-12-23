"""pdbq.py: rows whose own name no PDB set knows while a caller's name is a function of a PDB set (same class and name, other signature) -> work/pdbq.json"""
import sys; from kinds import *
sys.path.insert(0,W+'/tools/decomp_pipeline'); import naming_status as NS
def qn(s):
    m=re.match(r'\?([A-Za-z_]\w*)((?:@[A-Za-z_]\w*)*)@@',s)
    return m.group(1)+m.group(2) if m else None
if __name__=='__main__':
    os.chdir(W); P=collections.defaultdict(set)
    for s in NS.pdb_names():
        q=qn(s)
        if q: P[q].add(s)
    db=json.load(open(ME+'/work/db.json')); sd=json.load(open(ME+'/work/side.json')); by=collections.defaultdict(list)
    for o,x in zip(db,sd):
        if x['side']=='use' and x['why']=='the landed name stands' and x['target']==o['row'] and o['rp'] in('plain','standin'): by[o['a']].append(o)
    out={}; c=collections.Counter()
    for a,L in by.items():
        row=L[0]['row']; rq=qn(row)
        if rq and rq in P or row.startswith('??') : c['row name known in a PDB or special']+=1; continue
        K={qn(o['x']) for o in L if qn(o['x']) in P}
        if not K: c['no better name']+=1; continue
        if len(K)>1: c['several']+=1; out[a]=dict(row=row,cand=sorted(sum((sorted(P[k])[:3] for k in K),[])),names=[o['x'] for o in L],multi=1); continue
        k=K.pop(); S_=sorted(P[k]); out[a]=dict(row=row,cand=S_,names=[o['x'] for o in L]); c['PDB function, %s signature'%('one' if len(S_)==1 else 'several')]+=1
    json.dump(out,open(ME+'/work/pdbq.json','w'),indent=1); print(len(by),c)
    import random; random.seed(3)
    for a in random.sample(sorted(out),min(28,len(out))): print(a,out[a]['row'][:110],'|',out[a]['cand'][:2],'|',[n[:80] for n in out[a]['names']][:3])
