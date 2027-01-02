"""reach.py : every landed row whose source or test reaches one of the changed headers of the kit (HED of src.py) through #include at any depth (conditional includes count), and the depth"""
import os,re,sys; W=os.environ['W'].rstrip('/')+'/rebuild/'; I=re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]',re.M); M={}
def inc(p):
    if p not in M:
        d=os.path.dirname(p); M[p]=[]
        for x in I.findall(open(p,errors='replace').read()):
            for q in (d+'/'+x,W+'include/'+x,W+'src/'+x,W+'tests/'+x):
                if os.path.isfile(q): M[p].append(os.path.normpath(q)); break
    return M[p]
K=os.environ['K'].rstrip('/')+'/'; sys.path.insert(0,K); from src import HED
T=[os.path.normpath(W+x) for x in {h for h,_,_ in HED}]; al=[os.path.join(d,f) for r in('include','src','tests') for d,_,fs in os.walk(W+r) for f in fs if f.endswith(('.h','.cpp','.inl','.inc','.hpp'))]
al=[os.path.normpath(p) for p in al]; R={}
for p in al:
    for q in inc(p): R.setdefault(q,set()).add(p)
D=dict.fromkeys(T,0); L=list(T)
while L:
    n=[]
    for q in L:
        for p in R.get(q,()):
            if p not in D: D[p]=D[q]+1; n.append(p)
    L=n
c={}
for p,k in D.items():
    if p.endswith('.cpp'): c.setdefault(k,[]).append(p)
print({k:len(v) for k,v in sorted(c.items())},'headers',sum(p.endswith('.h') for p in D)); open(K+'reach.txt','w').write('\n'.join('%d\t%s'%(k,p[len(W):]) for k in sorted(c) for p in sorted(c[k]))+'\n')
