"""vtgoneunw.py KIT [write]: VT_GONE.tsv lines for the unwind rows, from the lines of the parent row whose file they include (reads the GONE lines of pm/pt_KIT.out)"""
import os,sys,re
L=os.environ['L']; K=sys.argv[1]; P={}; T=set(open(L+'/v12/%s.lst'%K).read().split())
import glob
H=sorted(glob.glob(L+'/v12/kt/head_*/rebuild/src/compiled/*/*/*_012*.cpp'))
f=L+'/k/%s/kitfiles/VT_GONE.tsv'%K; G=[l.rstrip('\n').split('\t') for l in open(f)]; D={(q[0],q[1]):q for q in G[1:]}
need=[]
for l in open(L+'/pm/pt_%s.out'%K,errors='replace'):
    m=re.match(r'GONE (\w+) (\S+) \|',l)
    if m: need.append(m.groups())
par={}
for a in {x for x,_ in need}:
    s=[h for h in glob.glob(L+'/v12/kt/head_*/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))][0]
    m=re.search(r'#include "[^"]*_([0-9a-f]{8})\.cpp"',open(s,encoding='latin-1').read()); par[a]=m and m[1]
out=[]; no=[]
for a,t in need:
    q=D.get((par[a],t))
    if (a,t) in D: continue
    if q: out.append([a,t]+q[2:])
    else: no.append((a,t,par[a]))
print(K,'needed',len(need),'written from the parent',len(out),'without a parent line',len(no)); [print(' NO',*x) for x in no[:20]]
if sys.argv[2:]==['write'] and out: open(f,'a').write(''.join('\t'.join(q)+'\n' for q in out))
