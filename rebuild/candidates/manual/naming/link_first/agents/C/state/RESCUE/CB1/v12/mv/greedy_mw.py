import sys,os; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
for a in sys.argv[1:]:
    p=L+'/v12/mw/src/%s.cpp'%a; t=open(p).read(); fl=open(L+'/v12/mw/flags/'+a).read().split(); W='w/g'+a
    def f(x):
        r=allrun([(W,x,fl,[L+'/v12/mw/inc'])],1)[0][1]; return r if isinstance(r,str) else (norm(V12+'o/'+W+'/x.obj',leafof(x))[2:],r)
    b=f(t); assert not isinstance(b,str),b
    for d in re.findall(r'(?m)^#(?:define FABLE_RETAIL_\w+|include "[^"]+")\n',t):
        u=t.replace(d,'',1); r=f(u)
        if r==b: t=u; print(a,'not needed',d.strip())
    open(p,'w').write(t)
