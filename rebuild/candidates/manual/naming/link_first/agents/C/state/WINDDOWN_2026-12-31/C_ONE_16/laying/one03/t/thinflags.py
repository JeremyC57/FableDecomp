"""thinflags.py KIT LST SRCDIR: rows whose source includes ../src/compiled/..., with other compiler flags than the included row (catalog at HEAD of the kt tree, changed by the kit's =flags spec lines)"""
import os,re,sys,glob
L=os.environ['L'];K,LST,D=sys.argv[1:4]; H=glob.glob(L+'/v12/one03/kt/head_*')[0]
t=open(H+'/rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read().replace('\r',''); C={}
for b in t.split('[pscustomobject]@{')[1:]:
    b=b.split('\n    }')[0]; a=re.search(r"Address = '(\w+)'",b); m=re.search(r"CompilerFlags = '([^']*)'",b)
    if a: C[a[1].lower()]=m[1] if m else ''
N=dict(C)
for p in (L+'/k/%s.spec.tsv'%K,L+'/k/%s/kitfiles/CATALOG_EDITS.tsv'%K,L+'/k/%s/CATALOG_EDITS.tsv'%K):
    if os.path.exists(p):
        for l in open(p):
            q=l.rstrip('\n').split('\t')
            if len(q)>3 and q[1] in('=flags','CompilerFlags'): N[q[0]]=q[3]
f=lambda x:tuple(sorted(y for y in x.split() if y not in('/O2','/Oy','/W3')))
n=0
for a in open(LST).read().split():
    for u in re.findall(r'#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp"',open(D+'/%s.cpp'%a,errors='replace').read()):
        n+=1
        if f(N.get(a,''))!=f(N.get(u,'')): print('FLAGS',a,N.get(a,'') or 'none','| unit',u,N.get(u,'') or 'none')
print('thin rows',n)
