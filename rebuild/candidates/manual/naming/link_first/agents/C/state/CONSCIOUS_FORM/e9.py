import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from e6 import *
MN='void NScript::CPersonalScript_EmptyScript::CLeader::Main()'
def g(kw,n,a=None):
    return SRC[:i]+C+p(a)+SEP[0]+p(n)+kw+' NScript::CIsThingConscious::~CIsThingConscious() { }\n'+p(None)+SEP[1]+SRC[k:]
Q='CIsThingConscious::~CIsThingConscious();'
X={'IF':lambda t:t.replace('        SetPredicate(filter);\n','        SetPredicate(filter);\n        if (false) filter.'+Q+'\n'),
 'IFb':lambda t:t.replace('        CIsThingConscious filter(Me);\n','        CIsThingConscious filter(Me);\n        if (false) filter.'+Q+'\n'),
 'IFe':lambda t:t.replace('    long marker = 1;\n','    long marker = 1;\n    if (false) static_cast<CIsThingConscious*>(0)->'+Q+'\n'),
 'D':lambda t:t.replace(MN,'void ZProbe(NScript::CIsThingConscious* p) { p->'+Q+' }\n'+MN),
 'Ds':lambda t:t.replace(MN,'static inline void ZProbe(NScript::CIsThingConscious* p) { p->'+Q+' }\n'+MN).replace('    long marker = 1;\n','    long marker = 1;\n    if (false) ZProbe(0);\n'),
 'Dv':lambda t:t.replace(MN,'void ZProbe(NScript::CIsThingConscious* p) { p->~CIsThingConscious(); }\n'+MN)}
J=[]
for kn,kw in (('f','FABLE_FORCEINLINE'),('i','inline')):
    for n in (0,1):
        for xn,x in X.items(): J.append(('9%s%d_%s'%(kn,n,xn),x(g(kw,n)),F0))
rep(J)
