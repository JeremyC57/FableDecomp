# plain.py : account A's plain form of the three rows and its variants
from rnd import *
def pl(a,root,sw=('CSCRIPTTHING_INLINE_DTOR','EMPTY_SCRIPT_ALIVE_CTOR_PASS31','BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30'),clA=True,ctor=True,thing=None):
    k=K[a]; P=lambda n:'CPredicate_And%d'%n
    t='class CCPPointerInfo;\n#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n'+''.join('#define FABLE_RETAIL_%s\n'%x for x in sw)
    t+='#include "engine/CScriptThing.h"\n#include "engine/CIsThingAlive.h"\n#include "engine/CPredicate_And.h"\n\nnamespace NScript {\n'
    if clA: t+='inline CPredicateBase* CIsThingAlive::Clone() const { return new CIsThingAlive(*this); }\n'
    if ctor: t+='template <class P1, class P2> inline CPredicate_And<P1, P2>::CPredicate_And(const P1& first, const P2& second) : Predicate1(first), Predicate2(second) { }\n'
    t+='template <class P1, class P2> inline CPredicateBase* CPredicate_And<P1, P2>::Clone() const { return new CPredicate_And<P1, P2>(*this); }\n'
    t+='typedef CPredicate_And<CIsThingAlive, CIsThingAlive> CPredicate_And2;\n'+''.join('typedef CPredicate_And<%s, CIsThingAlive> %s;\n'%(P(n-1),P(n)) for n in range(3,6))
    for x in root:
        n=int(x[1]); c='CPredicate_And<%s, CIsThingAlive>'%('CIsThingAlive' if n==2 else P(n-1))
        t+={'T':'template class %s;\n'%c,'K':'template CPredicateBase* %s::Clone() const;\n'%c,'D':'template %s::~CPredicate_And();\n'%c,'X':'template %s::CPredicate_And(const %s&, const CIsThingAlive&);\n'%(c,'CIsThingAlive' if n==2 else P(n-1)),'O':'template CPredicate_And<%s, CIsThingAlive> FABLE_FASTCALL operator&&(const %s&, const CIsThingAlive&);\n'%(('CIsThingAlive' if n==2 else P(n-1),)*2)}[x[0]]
    return HEAD[a]+t+'}\n'
if __name__=='__main__':
    J=[]
    for a in A:
        k=K[a]
        for nm,root in (('A_class',['T%d'%k]),('clone',['K%d'%k]),('clone_d',['K%d'%k,'D%d'%k]),('d_clone',['D%d'%k,'K%d'%k]),('ctor',['X%d'%k]),('clones',['K%d'%n for n in range(2,k+1)]),('allclasses',['T%d'%n for n in range(2,k+1)]),('up1',['K%d'%k,'T%d'%min(5,k+1)]),('and',['O%d'%k]),('and_clone',['O%d'%n for n in range(2,k+1)]+['K%d'%k])):
            J.append((nm,a,pl(a,root),F0))
            if nm in('clone','A_class'): J.append((nm+'_noAc',a,pl(a,root,clA=False),F0)); J.append((nm+'_noAdt',a,pl(a,root,sw=('CSCRIPTTHING_INLINE_DTOR','EMPTY_SCRIPT_ALIVE_CTOR_PASS31')),F0))
    rep(J)
