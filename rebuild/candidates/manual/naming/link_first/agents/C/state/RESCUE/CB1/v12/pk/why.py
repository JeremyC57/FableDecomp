import os,re,sys,io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.environ['L']+'/v12/pk/comp2.py').read())
un=u-set().union(*own.values()); PK={}
for k in os.listdir(S+'/r2/R1/patches'):
    if k.endswith('.patch'): 
        for a in re.findall(r'^\+\+\+ b/rebuild/src/compiled/\S*_([0-9a-f]{8})\.cpp',open(S+'/r2/R1/patches/'+k,errors='replace').read(),re.M): PK.setdefault(a,set()).add(k[:-6])
inp=[r for r in un if r in PK]; print(len(un),'in a patch',len(inp),'not',len(un)-len(inp)); from collections import Counter
print(Counter(k for r in inp for k in PK[r]).most_common(12)); q={r:k for r,st,o,n,k,a in E_ if k}
print('plan kit differs from patch',sum(q.get(r) not in PK[r] for r in inp)); no=sorted(set(un)-set(inp)); print(' '.join(no)); print([ (r,[e[1:] for e in E_ if e[0]==r][:1]) for r in no[:30] if any(e[0]==r and e[1]!='NOEDIT' for e in E_)][:6])
sz={k:len({r for r,*x in E_ if x[3]==k}) for k in kits}; print({k:(len(kits[k]),sz[k]) for k in kits if sz.get(k)})
