import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from e10 import *
O='#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL\n'; U='#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL\n'
def o(t): return t.replace(INC,O+INC+U)
def oo(t): return t.replace(INC,O+INC)
if __name__=='__main__':
    i0=inl(SRC); f0=nod1(SRC); J=[]
    for n,t in (('i',i0),('ii',ctor(i0,'inline')),('f',f0),('f1',SRC)):
        J.append(('13%s'%n,o(t),F0)); J.append(('13%s_oo'%n,oo(t),F0)); J.append(('13%sN'%n,o(norets(t)),F0))
        J.append(('13%s_rs'%n,rs(t),F0))
    rep(J)
