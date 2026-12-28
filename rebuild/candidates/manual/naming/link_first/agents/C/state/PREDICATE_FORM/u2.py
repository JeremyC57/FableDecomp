import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from u1 import *
CT=REF[:REF.index('CEntityScriptBase* ZMake')]
AR='NScript::CPersonalScript_EmptyScript& p, CScriptDataBase* d, const CScriptThing& m'
def chain(n,extra=''):
    s='template<int R> struct ZR { virtual void N(%s); };\n'%AR
    for i in range(n,0,-1):
        b='new NScript::CPersonalScript_EmptyScript::CUndeadFellow(p, d, m);' if i==n else 'new ZR<%d>;'%(i+1)
        s+='template<> inline void ZR<%d>::N(%s) { %s }\n'%(i,AR,b)
    return s+'void* ZT() { return new ZR<1>; }\n'
def mk2(n,force,opt,e=''):
    return mk(1,force,1,0,e,opt).replace(REF,'')+CT+chain(n)
if __name__=='__main__':
    J=[]
    for n in (1,2,3):
        for f in (0,1):
            for e,k in (('',''),(E2,'E')):
                J.append(('v_i_n%df%d%s'%(n,f,k),'00ef87d0',mk2(n,f,0,e),F0)); J.append(('v_i8_n%df%d%s'%(n,f,k),'00ef87d0',mk2(n,f,1,e),F8))
    rep(J)
