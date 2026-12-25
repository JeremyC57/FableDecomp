"""cut3.py: rest of the LIBPK tables into kits C_PKTABLES_n: groups that must change together (renamed address, or one table), about 125 rows each, most tables first"""
import os,re,sys,io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.environ['L']+'/v12/pk/comp2.py').read())
LP=set(open(L+'/k/C_LIBPK_1x').read().split()) if os.path.exists(L+'/k/C_LIBPK_1x') else set()
pre|=LP
# join components that hold rows of one faulty table
bt={}
for t,r in inst:
    if r in rows and r not in pre: bt.setdefault(t,[]).append(r)
for t,rs in bt.items():
    if t=='012b1ab0': continue   # the abstract base of all lists: its rows go into two kits
    for x in rs[1:]: par[F(x)]=F(rs[0])
C={}
for r in rows: C.setdefault(F(r),set()).add(r)
G=[]
for v in C.values():
    f=(v&faulty)-pre
    if f: G.append((v-pre,f,{t for t,r in inst if r in f}))
print(len(G),'groups',sum(len(g[0]) for g in G),'rows; biggest',sorted((len(g[0]) for g in G),reverse=True)[:12])
def fam(g):
    n={}
    for r in g[0]:
        for k,v in kits.items():
            if k.startswith('R1') and r in v: n[k]=n.get(k,0)+1
    return max(n,key=n.get) if n else 'zz'
G.sort(key=lambda g:(-len(g[2])/len(g[0]),fam(g)))
K=[[]]; c=0
for g in G:
    pass
big=[g for g in G if '012b1ab0' in g[2] or fam(g).startswith('R1_LISTS')]; K=[[g for g in G if g not in big],[],[]]
for g in sorted(big,key=lambda g:-len(g[0])): min(K[1:],key=lambda k:sum(len(x[0]) for x in k)).append(g)
for _ in ():
    pass
for i,k in enumerate(K,1):
    rs=set().union(*[g[0] for g in k]); tb=set().union(*[g[2] for g in k]); e={r for r in rs if r[:3]=='00c' or r[:2]=='00'}
    open(L+'/v12/pk/C_PKTABLES_%d.lst'%i,'w').write('\n'.join(sorted(rs))+'\n')
    print('C_PKTABLES_%d rows %d (own code %d, unwind %d) faulty rows %d tables %d families %s'%(i,len(rs),len(e),len(rs-e),len(rs&faulty),len(tb),sorted({fam(g) for g in k})))
if 'big' in sys.argv:
    b=max(G,key=lambda g:len(g[0])); import collections
    # address-only parts
    par.clear()
    for a,rs in adr.items():
        for x in rs[1:]: par[F(x)]=F(rs[0])
    P_={}
    for r in b[0]: P_.setdefault(F(r),set()).add(r)
    print(len(P_),'address parts',sorted(map(len,P_.values()),reverse=True)[:10])
    n=collections.Counter(); 
    for t,r in inst:
        if r in b[1]: n[t]+=1
    for t,c in n.most_common(12):
        q=[a for a in AF if a[0]==t][0]; print(t,c,'rows in',len({F(r) for tt,r in inst if tt==t and r in b[1]}),'parts',q[1][:110],q[2])
