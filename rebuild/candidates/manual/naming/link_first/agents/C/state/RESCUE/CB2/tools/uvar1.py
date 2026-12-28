# uvar1.py KIT ROW SPEC.py : text variants of e/ROW.cpp (V={'name':[(old,new)]}), own size, call order, handle/movie copies
import sys,os,re; sys.path.insert(0,os.environ['S']+'/tmp1/mv'); sys.dont_write_bytecode=True; from v import *; import var
K,a,sp=sys.argv[1:4]; R=S+'/lanes/CB2/r/%s/'%K; t=open(R+'e/%s.cpp'%a).read(); _g={}; exec(open(sp).read(),_g); V=_g['V']; FL=_g.get('FL',{}); leaf=re.search(r'(?m)^// Leaf: (\S+)',t)[1]; fl=re.search(r'(?m)^// Flags: (.*)',t); fl=fl[1].split() if fl else []; J=[]
for n,c in V.items():
    x=t
    for o,w in c:
        assert o in x,(n,o); x=x.replace(o,w)
    J.append(('uv/%s_%s'%(a,n),x,FL.get(n,fl),[R+'inc']))
for n,r in allrun(J,3):
    if isinstance(r,str): print(n[12:],r[:300]); continue
    print(n[12:],r[leaf],var.seq(S+'/tmp1/mv/o/'+n+'/x.obj',leaf),{q[:14]+q.split('@@')[0][-18:]:v for q,v in r.items() if q!=leaf and ('ResourceObject' in q)})
