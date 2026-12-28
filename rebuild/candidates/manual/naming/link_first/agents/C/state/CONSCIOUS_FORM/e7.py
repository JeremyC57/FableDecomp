import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from e6 import *
J=[]
i0=inl(SRC); f0=nod1(SRC)
for z in (0,1,2,3):
    e='\n'+p(z); e2='\n'+p(z)+'class CSepZ;\n'
    J.append(('7f1_e%d'%z,SRC+e,F0)); J.append(('7f1_s%d'%z,SRC+e2,F0))
    J.append(('7f_s%d'%z,f0+e2,F0)); J.append(('7i_s%d'%z,i0+e2,F0))
for T in (70,73,75,80): J.append(('7f1_T%d'%T,SRC,F0+['/d2inlT%d'%T]))
rep(J)
