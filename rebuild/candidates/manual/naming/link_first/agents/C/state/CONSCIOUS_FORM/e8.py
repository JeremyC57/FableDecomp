import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from e6 import *
def g(kw,b,m,z,a=None):
    c=C+p(a)+SEP[0]
    q=lambda x:'' if x=='-' else p(x)
    d=q(b)+kw+' NScript::CIsThingConscious::~CIsThingConscious()\n{\n'+q(m)+'}\n'+q(z)+SEP[1]
    return SRC[:i]+c+d+p(None)+SEP[2]+SRC[k:]
J=[]
for kn,kw in (('f','FABLE_FORCEINLINE'),('i','inline')):
    for b in ('-',0,1,2):
        for m in ('-',0,1,2,None):
            if b=='-' and m=='-': continue
            J.append(('8%s_%s_%s'%(kn,b,m),g(kw,b,m,'-'),F0))
rep(J)
