import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf15 import *
def CT(kw,a,b,c):
    p=lambda n:'#pragma inline_depth(%s)\n'%n
    return (p(a[0]) if a else '')+'%s NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing)\n    : CPredicateBase()\n'%kw+(p(b[0]) if b else '')+'    , Thing(thing)\n'+(p(c[0]) if c is not None and c else '')+'{ }\n#pragma inline_depth()\n'
if __name__=='__main__':
    J=[]
    for sn,sw in {'p':D+PD,'i':D+PD+I}.items():
        for kw,k in (('FABLE_FORCEINLINE','f'),('inline','n')):
            J.append(('u16_%s%s_mid'%(sn,k),ret(HEAD%(A0+sw,CT(kw,None,'0',['']) +SP(0))),F0,[]))
            J.append(('u16_%s%s_midend'%(sn,k),ret(HEAD%(A0+sw,CT(kw,None,'0',None)+SP(0))),F0,[]))
            J.append(('u16_%s%s_pre'%(sn,k),ret(HEAD%(A0+sw,CT(kw,'0',[''],None)+SP(0))),F0,[]))
    rep(J)
