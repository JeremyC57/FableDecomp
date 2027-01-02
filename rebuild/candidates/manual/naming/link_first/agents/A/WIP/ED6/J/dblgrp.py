# groups of units that share a strong double function: does one unit of the group already hold every row function of the group, equal to Fable.exe?
import sys,os; SRC_=open('w/J/dbltab.py').read(); exec(SRC_.split("D=collections.defaultdict(set); no=[]")[0].replace("A=sys.argv[1:]","A=['x']")); 
for u in ROWS: OP[u]=op(u)[1]
exec("OB={}"+SRC_.split("OB={}")[1].split("def used")[0])
for a in P:
    if not LEAF.get(a):
        m=re.search(r'^// Leaf: *(\S+)',open(W+P[a],encoding='latin1').read(4000),re.M); LEAF[a]=ah(m[1]) if m else ''
T_=[l.rstrip('\n').split('\t') for l in open('w/J/DBL2.tsv',encoding='latin1')][1:]; par={}
def find(u):
    par.setdefault(u,u)
    while par[u]!=u: u=par[u]
    return u
fn=collections.defaultdict(list); cu={}
for i,t in enumerate(T_):
    if t[4]=='name has no address': continue
    L=[a for a,b in re.findall(r'([0-9a-f]{8})=(.*?)(?= [0-9a-f]{8}=|$)',t[7])]; H=[h for h in t[1].split() if h in P]
    for h in H: L.append(unit(h))
    for u in L[1:]: par[find(u)]=find(L[0])
    cu[i]=L[0]
G=collections.defaultdict(set); CU=collections.defaultdict(collections.Counter)
for u in list(par): G[find(u)].add(u)
for i,u in cu.items(): CU[find(u)][T_[i][4]]+=1
def own(o,a):
    l=LEAF.get(a)
    if not l: return None
    return l if l in o.fn else next((x for x in o.fn if x.startswith((l+'@','?'+l+'@'))),None)
def eq(u,a):
    if not OP.get(u): return False
    o=ob(u); n=own(o,a)
    try: return bool(n) and compare(o,n,a)[0]=='equal'
    except Exception: return False
res=collections.Counter(); rw=collections.Counter(); out=[]
for g,U in G.items():
    R=sorted({a for u in U for a in ROWS[u]}); full=[u for u in sorted(U,key=lambda u:-len(ROWS[u])) if all(eq(u,a) for a in R)]
    k=CU[g].most_common(1)[0][0]; big='one unit holds all' if full else 'no unit holds all'; best=max((sum(eq(u,a) for a in R),u) for u in U)
    res[k,big]+=1; rw[k,big]+=len(U); out.append('\t'.join((k,big,str(len(U)),str(len(R)),full[0] if full else best[1],'%d of %d'%(best[0],len(R)),' '.join(sorted(U)))))
open('w/J/DBLGRP.tsv','w').write('cure\tstate\tunits\trows\tunit\tholds\tunits of the group\n'+'\n'.join(sorted(out))+'\n'); print(len(G),'groups',sum(len(u) for u in G.values()),'units')
for k,v in sorted(res.items()): print(v,'groups',rw[k],'units',*k,sep=' | ')
