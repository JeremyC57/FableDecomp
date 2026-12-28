import sys,os; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
for a in sys.argv[1:]:
    t=open(V12+'src/%s.cpp'%a).read(); ds=re.findall(r'(?m)^#define FABLE_RETAIL_\w+\n',t); fl=open(V12+'flags/'+a).read().split()
    J=[('abl/%s_%d'%(a,i),t.replace(d,''),fl,[V12+'inc']) for i,d in enumerate(ds)]
    for (n,_,_,_),(m,r),d in zip(J,allrun(J,4),ds): print(a,d.strip()[21:],'ERR '+r[:80].replace('\n',' ') if isinstance(r,str) else (cmp(a,V12+'o/'+n+'/x.obj',leafof(t),0,False),[(k[:30],z) for k,z in r.items() if '_GCScriptGameResourceObjectMovieB' in k]))
