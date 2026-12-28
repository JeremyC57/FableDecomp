import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from e6 import *
RS='''class CScriptThing;
template<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer()
{
    if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } }
    Data = 0;
    Info = 0;
}
'''
INC='#include "engine/CCountedPointer.h"\n'
def rs(t): return t.replace(INC,INC+RS)
def ctor(t,kw): return t.replace(C,C.replace('FABLE_FORCEINLINE',kw))
if __name__=='__main__':
    J=[]
    i0=inl(SRC); f0=nod1(SRC)
    for v in (7,8,9):
        fl=F0+['/Og-','/d2vol%d'%v]
        for n,t in (('i',i0),('ii',ctor(i0,'inline')),('f1',SRC)):
            J.append(('10%s_v%d'%(n,v),bud(rs(t)),fl)); 
            J.append(('10%sN_v%d'%(n,v),bud(rs(norets(t))),fl))
    rep(J)
