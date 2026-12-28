import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from e10 import *
def g(ck,kw,n,a,z):
    c=C.replace('FABLE_FORCEINLINE',ck)+p(a)+SEP[0]
    return SRC[:i]+c+p(n)+kw+' NScript::CIsThingConscious::~CIsThingConscious() { }\n'+p(z)+SEP[1]+p(None)+SEP[2]+SRC[k:]
if __name__=='__main__':
    J=[]
    F='FABLE_FORCEINLINE'
    for v in (8,10):
        for kw in ('inline',F):
            for n,z in ((0,None),(0,1),(0,0),(1,None),(1,1),(None,1),(None,0)):
                J.append(('11v%d%s_%s_%s'%(v,kw[0],n,z),bud(g(F,kw,n,z,z)),F0+['/Og-','/d2vol%d'%v]))
    rep(J)
