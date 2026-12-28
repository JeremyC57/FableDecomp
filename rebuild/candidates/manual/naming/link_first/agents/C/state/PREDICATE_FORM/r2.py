import os,sys,itertools; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from r1 import *
D='inline NScript::CIsThingAlive::~CIsThingAlive() { }\n'
AO='inline bool NScript::CIsThingAlive::operator()() const { return Thing.IsAlive(); }\n'
AC='inline NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(*this); }\n'
AC2='inline NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(Thing); }\n'
T='template <class P1, class P2> inline '
C1='namespace NScript {\n'+T+'CPredicate_And<P1, P2>::CPredicate_And(const P1& first, const P2& second) : Predicate1(first), Predicate2(second) { }\n}\n'
C2='namespace NScript {\n'+T+'CPredicateBase* CPredicate_And<P1, P2>::Clone() const { return new CPredicate_And<P1, P2>(*this); }\n}\n'
C3='namespace NScript {\n'+T+'CPredicateBase* CPredicate_And<P1, P2>::Clone() const { return new CPredicate_And<P1, P2>(Predicate1, Predicate2); }\n}\n'
O='namespace NScript {\n'+T+'bool CPredicate_And<P1, P2>::operator()() const { return Predicate1() && Predicate2(); }\n}\n'
P={'D':D,'o':AO,'c':AC,'e':AC2,'1':C1,'2':C2,'3':C3,'O':O}
INC='#include "engine/CPredicate_And.h"\n'
def mk2(order,parts):
    t=mk(order); assert t.count(INC)==1
    return t.replace(INC,INC+''.join(P[c] for c in parts))
def short(r): 
    import re
    return re.sub(r'no \?\S+','no',r)
if __name__=='__main__':
    J=[(o,p) for o in ('BC','GBC') for p in ('D','D2','D12','DO12','Doc2','Doc12','DocO12','DocO2','Doe12','DO13','DocO13','2','O2')]
    with cf.ThreadPoolExecutor(4) as e:
        for r in e.map(lambda j: run1('r2_%s_%s'%j,mk2(*j)),J): print(short(r))
