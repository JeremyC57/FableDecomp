import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from u3 import *
AR2='NScript::CPersonalScript_EmptyScript& p, CScriptDataBase* d, const CScriptThing& m, NScript::CIsThingAlive& a, ZB2& b, ZB3& c'
TD='typedef NScript::%s ZB2; typedef NScript::CPredicate_And<ZB2, NScript::CIsThingAlive> ZB3;\n'%A2.replace('CIsThingAlive','NScript::CIsThingAlive')
ACT={'a':'a.NScript::CIsThingAlive::~CIsThingAlive();','b':'b.ZB2::~ZB2();','c':'c.ZB3::~ZB3();','t':'CScriptThing* t = new CScriptThing(m); t->CScriptThing::~CScriptThing();','3':'new ZB3(b, a);','2':'new ZB2(a, a);','M':'new NScript::CPersonalScript_EmptyScript::CUndeadFellow(p, d, m);'}
def plan(P):
    s=TD+'template<int R> struct ZR { virtual void N(%s); };\n'%AR2
    for i in range(len(P)-1,-1,-1):
        z=any(x in 'abct' for x in P[i])
        s+=('#pragma inline_depth(0)\n' if z else '')+'template<> inline void ZR<%d>::N(%s) { %s %s }\n'%(i+1,AR2,' '.join(ACT[x] for x in P[i]),'new ZR<%d>;'%(i+2) if i<len(P)-1 else '')+('#pragma inline_depth()\n' if z else '')
    return s+'void* ZT() { return new ZR<1>; }\n'
def mk3(P,force,opt): return ia(mk(1,force,1,0,'',opt)).replace(REF,'')+CT+plan(P)
if __name__=='__main__':
    J=[]
    for P in (['a','M'],['','a','M'],['ab','M'],['','ab3','','M'],['','at','M'],['','abt','M'],['','abct','M']):
        for f in (0,1):
            for o,fl,k in ((0,F0,''),(1,F8,'8')):
                J.append(('x_%s_f%d%s'%('-'.join(x or '.' for x in P),f,k),'00ef87d0',mk3(P,f,o),fl))
    rep(J)
