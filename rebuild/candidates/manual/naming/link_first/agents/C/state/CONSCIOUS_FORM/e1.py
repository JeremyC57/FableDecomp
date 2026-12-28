import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from ec import *
J=[]
for v in (6,8,10,14):
    for n,f in (('f1',lambda t:t),('f',nod1),('i',inl)): J.append(('v%d%s'%(v,n),bud(f(SRC)),F0+['/Og-','/d2vol%d'%v]))
for n,f in (('f',nod1),('i',inl)): J.append(('v8%sN'%n,bud(norets(f(SRC))),F0+['/Og-','/d2vol8']))
rep(J)
