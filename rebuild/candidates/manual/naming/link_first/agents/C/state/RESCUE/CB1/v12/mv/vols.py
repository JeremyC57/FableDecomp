import sys,os; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
for a in ('00d22880','00e96660'):
    t=open(L+'/v12/mw/src/%s.cpp'%a).read(); leaf=leafof(t); X=[(v,t) for v in (5,7,8,9,10,12)]+[('no '+s,t.replace('#define %s\n'%s,'')) for s in ('FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE','FABLE_RETAIL_SCOPED_MOVIE_PASS33','FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31') if s in t]
    if 'template<> FABLE' in t: X.append(('ptr not forced',t.replace('template<> FABLE_FORCEINLINE CC','template<> inline CC')))
    r=allrun([('w/vv%s%d'%(a,k),x,['/Og-','/d2vol%s'%(v if isinstance(v,int) else 8)],[L+'/v12/mw/inc']) for k,(v,x) in enumerate(X)],2)
    b=None
    for k,(v,x) in enumerate(X):
        q=r[k][1]
        if isinstance(q,str): print(a,v,q[:100]); continue
        n=norm(V12+'o/w/vv%s%d/x.obj'%(a,k),leaf)[0]
        if v==8: b=n
        X[k]=(v,n,{z.split('@')[0][4:]:s for z,s in q.items() if z.startswith('??_G')},q[leaf])
    for y in X: 
        if len(y)==4: print(a,y[0],y[3],'equal' if y[1]==b else '',y[2])
