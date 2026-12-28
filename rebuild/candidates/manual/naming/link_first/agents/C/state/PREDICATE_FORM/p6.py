import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p5 import *
def dm(n,big=0): return ''.join('int ZN%d(int a) { return a * %d + 7%s; }\n'%(i,i+3,''.join(' + (a >> %d) * %d'%(k%31,k+i) for k in range(big))) for i in range(n))
CT2=CT.replace('new CPredicate_And(*this)','new CPredicate_And(Predicate1, Predicate2)')
SP='template<> inline %s::~CPredicate_And() { }\n'%T2
b=f(5,'s',0); b2=f(5,'s',0,CT2)
J=[('base',A,b,F0),('clone2',A,b2,F0),('spec',A,b2.replace(DT,DT+SP),F0),
 ('dumE',A,b+dm(2000),F0),('dumM',A,b.replace('NScript::CPredicateBase* ZUse',dm(2000)+'NScript::CPredicateBase* ZUse'),F0),
 ('bigE',A,b+dm(1,3000),F0),('bigM',A,b.replace('NScript::CPredicateBase* ZUse',dm(1,3000)+'NScript::CPredicateBase* ZUse'),F0),
 ('G',A,b.replace('NScript::CPredicateBase* ZUse',Q['G']+dm(1,3000)+'NScript::CPredicateBase* ZUse'),F0)]
rep(J)
