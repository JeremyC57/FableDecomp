import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p7 import *
SP='template<> inline %s::~CPredicate_And() { }\n'%T2
SP3='template<> inline %s::~CPredicate_And() { }\n'%T3
AN='NScript::CIsThingAlive a(Me);\n'
def sp(t,s): return t.replace(DT,DT+s)
def body(t,x): return t.replace('    SetPredicate(',x+'    SetPredicate(',1)
A='00ef6fe0'
J=[]
for n in (4,5,6):
    b=m(n)
    J+=[('8_%d_sp'%n,A,sp(b,SP),F0),('8_%d_sp23'%n,A,sp(b,SP+SP3),F0),
        ('8_%d_loc'%n,A,body(b,'    CIsThingAlive a(Me);\n'),F0),
        ('8_%d_3'%n,A,body(b,'    SetPredicate(CIsThingAlive(Me) && CIsThingAlive(Me) && CIsThingAlive(Me));\n'),F0)]
if __name__=='__main__':
    rep(J)
