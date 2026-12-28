"""loo.py ADDR: leave out each inline_depth(0) region of the draft in turn (its statement stays); say which leave the function equal"""
import sys,os,re; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
D0='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'; D1='#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
a=sys.argv[1]; t=open(L+'/v12/mw/src/%s.cpp'%a).read(); fl=open(L+'/v12/mw/flags/'+a).read().split(); p=t.split(D0); leaf=leafof(t)
V=[t]
for k in range(1,len(p)): q=list(p); q[k]=q[k].replace(D1,'',1); V.append(q[0]+''.join((D0 if j!=k else '')+q[j] for j in range(1,len(q))))
r=allrun([('w/lo%s%d'%(a,k),x,fl,[L+'/v12/mw/inc']) for k,x in enumerate(V)],3)
g=lambda k:(norm(V12+'o/w/lo%s%d/x.obj'%(a,k),leaf)[0]) if not isinstance(r[k][1],str) else r[k][1][:200]
b=g(0)
for k in range(1,len(V)): print(a,k,p[k].split('\n')[0].strip()[:70],'NOT NEEDED' if g(k)==b else 'needed %s'%r[k][1].get(leaf))
