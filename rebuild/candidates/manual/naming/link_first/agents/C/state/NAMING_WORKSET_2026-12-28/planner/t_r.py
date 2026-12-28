import sys,pickle,collections,re
from pick import *
H=how();F=[f for f in H if '/src/' in f and Q.fa(f)]
R={}
for f in F:
    x,_,fl=current(f)
    if x is None:continue
    a=Q.fa(f);fl=flags(a) if fl is None else tuple(fl)
    k=(a,hashlib.md5((x+repr(fl)+HH+repr(DEC.get(a))+''.join(srcfile(p) for p in INCS.findall(x))).encode('utf8','surrogateescape')).hexdigest())
    if k in CA:R[a]=CA[k]
n=collections.Counter();P=collections.Counter();own_=collections.Counter();ex=collections.defaultdict(list);d=o=0
for f in F:
    a=Q.fa(f);r=R.get(a)
    if r is None:continue
    for l,k,p in cover(f,r,H):
        if l[1]in('applied','fault'):continue
        if k:d+=1;continue
        o+=1;t=re.sub(r'\?.*|[0-9a-f]{8}.*|\d+ wrong.*|//.*','',p)[:40]
        if isinstance(r,str):t='not compiled'
        n[t]+=1;ex[t].append((a,l[0],p[:200],l[2][:160]))
        if p.startswith('calls it'):P[l[0],p[9:120],DEC.get(l[0],'')[:120]]+=1
print(len(R),'done',d,'open',o);print(n.most_common(30))
print()
for (A,s,t),c in P.most_common(45):print(c,A,s,'\n        =>',t)
pickle.dump(dict(ex),open('eng/ex.pkl','wb'))
