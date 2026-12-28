import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p3 import *
CT='''namespace NScript {
template<class P1,class P2> inline CPredicate_And<P1,P2>::CPredicate_And(const P1& first, const P2& second) : Predicate1(first), Predicate2(second) { }
template<class P1,class P2> inline bool CPredicate_And<P1,P2>::operator()() const { return Predicate1() && Predicate2(); }
template<class P1,class P2> inline CPredicateBase* CPredicate_And<P1,P2>::Clone() const { return new CPredicate_And(*this); }
}
'''
DT='template<class P1,class P2> inline NScript::CPredicate_And<P1,P2>::~CPredicate_And() { }\n'
AL='''inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
'''
H0='''class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
%s#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
'''
def use(n,form):
    e=' && '.join(['NScript::CIsThingAlive(t)']*n)
    if form=='s': return 'NScript::CPredicateBase* ZUse(const CScriptThing& t) { return (%s).Clone(); }\n'%e
    if form=='i': return 'inline NScript::CPredicateBase* ZUse(const CScriptThing& t) { return (%s).Clone(); }\nvoid* ZRef() { NScript::CPredicateBase* (*p)(const CScriptThing&) = &ZUse; return (void*)p; }\n'%e
    if form=='p': return 'void ZSet(const NScript::CPredicateBase&);\nvoid ZUse(const CScriptThing& t) { ZSet(%s); }\n'%e
    if form=='q': return 'void ZSet(const NScript::CPredicateBase&);\ninline void ZUse(const CScriptThing& t) { ZSet(%s); }\nvoid* ZRef() { void (*p)(const CScriptThing&) = &ZUse; return (void*)p; }\n'%e
def f(n,form,inc=1,ct=CT): return H0%('#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n' if inc else '')+AL+ct+('' if inc else DT)+LT+use(n,form)
if __name__=='__main__':
    J=[]
    for a in SRC:
        for n in ((3,4) if a=='00ef6f40' else (4,5) if a=='00ef6fe0' else (5,6)):
            for form in 'sipq':
                for inc in (0,1): J.append(('p5_%d%s%d'%(n,form,inc),a,f(n,form,inc),F0))
    rep(J)
