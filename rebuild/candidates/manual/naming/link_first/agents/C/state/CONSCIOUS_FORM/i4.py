import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from i3 import *
h,e=hd('orch',''); J=[]
for t in (0,76,80,86,92,100,110,120):
    fl=F0+(['/d2inlT%d'%t] if t else [])
    J.append(('i4_T%d_00'%t,whole(main('','0','0',ret='return'),head=h),fl))
    J.append(('i4_T%d_none'%t,whole(main('','','',ret='return'),head=h),fl))
for l,n in ((1,0),(1,1),(0,1)): J.append(('i4_l%dn%d'%(l,n),whole(main('','0','0',ret='return',loop=l,num=n),head=h),F0))
rep(J)
