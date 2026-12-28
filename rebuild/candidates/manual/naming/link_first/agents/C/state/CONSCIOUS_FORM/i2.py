import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from i1 import *
J=[]
for v in (7,8,9):
    for a in ('','1','2','3'):
        for bc in (('0','0'),):
            J.append(('i2_v%d_%s%s%s'%((v,a or '-')+bc),bud(whole(main(a,*bc,ret='return'))),F0+['/Og-','/d2vol%d'%v]))
for t in (60,66,70,78,82,90,100,120):
    J.append(('i2_T%d'%t,whole(main('','0','0',ret='return')),F0+['/d2inlT%d'%t]))
rep(J)
