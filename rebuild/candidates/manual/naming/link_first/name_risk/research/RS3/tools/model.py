"""Retail's virtual table of a class, slot by slot, with the PDB record that names each slot.
RVT(cls) -> [slot dict(k, addr, rec, name, pure)] or None; the PDB's debug-only slots are taken out by aligning names with the landed rows of every retail table of the family."""
from names import *
SETS=('Ego_r','FableWin','Ego_d')
# primary retail table address of every RTTI class (offset 0)
PRIM={}
for t in rstarts:
    c=chain(t)
    if c and c[1]==0 and c[0]: PRIM.setdefault(c[0],[]).append(t)
import synth; synth.build(PRIM,retail,rowname); synth.lib(PRIM)
def recs(n):
    for s in SETS:
        if n in VT[s]: return s,VT[s][n]
    return None,None
def nm3(n,k,s):
    return symof(s,VT[s][n][k])
_dbg={}   # (introducing class, name, argkey) of slots that retail does not have
def align(n,a):
    """list of PDB indices that retail keeps, or None"""
    s,v=recs(n); r=retail(a); syms=[symof(s,it) if it else '' for it in v]; rn=[L.blank(rowname(f)) or ('__purecall' if f=='00bfea08' else '') for f in r]
    if len(v)==len(r): return list(range(len(v)))
    if len(v)<len(r): return None
    # DP: delete len(v)-len(r) slots, maximise equal names
    N,M=len(v),len(r); D=N-M
    best=[[-1]*(D+1) for _ in range(N+1)]; best[0][0]=0; bk={}
    for i in range(N):
        for d in range(D+1):
            b=best[i][d]
            if b<0: continue
            j=i-d
            if j<M:
                w=b+(1 if syms[i] and syms[i]==rn[j] else 0)
                if w>best[i+1][d]: best[i+1][d]=w; bk[(i+1,d)]=('k',d)
            if d<D and b>best[i+1][d+1]: best[i+1][d+1]=b; bk[(i+1,d+1)]=('d',d)
    o=[];i,d=N,D
    while i:
        w,d0=bk[(i,d)]
        if w=='k': o.append(i-1)
        i-=1;d=d0
    return o[::-1]
_r={}
def RVT(n):
    if n in _r: return _r[n]
    _r[n]=None; s,v=recs(n); a=PRIM.get(scope(n),[])
    if not v or len(a)!=1: 
        if not v or a: return None
        # no RTTI table of its own in retail (abstract, never built): PDB list, debug slots of the parents removed later
        _r[n]=None; return None
    keep=align(n,a[0]); 
    if keep is None: return None
    r=retail(a[0]); o=[]
    for j,(i,f) in enumerate(zip(keep,r)):
        it=v[i]; o.append(dict(k=j,addr=f,rec=it,set=s,name=symof(s,it) if it else None,row=rowname(f) or ('__purecall' if f=='00bfea08' else '')))
    _r[n]=o; return o
if __name__=='__main__':
    for n in ('CThingBuilding','CThingAICreature','CLocalDetailPrimitiveMesh','CThingCreatureBase'):
        o=RVT(n); s,v=recs(n); keep=align(n,PRIM[scope(n)][0]); print(n,[ (i,v[i][:3]) for i in range(len(v)) if i not in keep], sum(x['name']==x['row'] for x in o),len(o),[(x['k'],x['name'],x['row']) for x in o if x['name']!=x['row']][:6])
    bad=C.defaultdict(set); names=C.defaultdict(set); tot=C.Counter(); w=C.defaultdict(set)
    for c in PRIM:
        n=cxx(c); 
        if not n: tot['template/anon']+=1; continue
        o=RVT(n)
        if not o: tot['no model']+=1; continue
        tot['model']+=1
        for x in o:
            if x['name'] and x['name']!='__purecall': names[x['addr']].add(x['name']); w[x['addr']].add(n)
            if x['name']!=x['row']: bad[(x['addr'],x['row'])].add(x['name'])
    print(tot); print('addresses named by the PDB',len(names),'with one name',sum(len(v)==1 for v in names.values()))
    fold=[a for a,v in names.items() if len(v)>1]; print('folded',len(fold))
    one=[(a,r,next(iter(names[a]))) for (a,r) in bad if len(names.get(a,()))==1]; print('row name differs, one PDB name',len(one)); 
    pickle.dump((dict(names),{k:sorted(map(str,v)) for k,v in bad.items()},{k:sorted(v) for k,v in w.items()}),open(ME+'rownames.pkl','wb'))
    f2=[(a,r,len(names[a])) for (a,r) in bad if len(names.get(a,()))>1]; print('differs, folded',len(f2),f2[:10])
    pc=[(a,r,v) for (a,r),v in bad.items() if a not in names]; print('pdb pure / none, retail function',len(pc),pc[:8])
