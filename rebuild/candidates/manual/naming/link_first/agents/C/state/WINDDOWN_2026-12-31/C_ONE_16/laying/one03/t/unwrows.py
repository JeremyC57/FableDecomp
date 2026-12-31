"""unwrows.py KIT LST: unwind rows (01xxxxxx) whose source includes a file of an edited row and which the kit's patch or KIT.tsv does not hold yet (read from the plain export kt/head_*)"""
import os,sys,re,glob
L=os.environ['L']; W=glob.glob(L+'/v12/one03/kt/head_*')[0]; k,lst=sys.argv[1:3]
ed={x.strip() for x in open(lst) if x.strip()}; pt=open(L+'/k/%s.patch'%k,errors='replace').read() if os.path.exists(L+'/k/%s.patch'%k) else ''
par={}
for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp'):
    a=f[-12:-4]; t=open(f,encoding='latin1').read(); m=re.findall(r'#include "[^"]*compiled/[^"]*_([0-9a-f]{8})\.cpp"',t)
    if m: par[a]=(m[0],f)
def root(a,n=0): return root(par[a][0],n+1) if a in par and n<4 else a
out=[]
for a,(p,f) in sorted(par.items()):
    if not a.startswith('01') or p not in ed and root(a) not in ed: continue
    inp='_%s.cpp'%a in pt; out.append((a,p,'patch' if inp else 'OUT'))
for o in out: print(*o)
