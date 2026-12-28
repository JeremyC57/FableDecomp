import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from ec import *
C='FABLE_FORCEINLINE NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }\n'
DD='FABLE_FORCEINLINE NScript::CIsThingConscious::~CIsThingConscious() { }\n'
i=SRC.index(C); k=SRC.index('void NScript::CPersonalScript_EmptyScript::CLeader::Main()')
p=lambda n:'#pragma inline_depth(%s)\n'%('' if n is None else n)
SEP=['class CSepA;\n','class CSepB;\n','class CSepC;\n']
def form(a,d,z,order='cd'):
    # a: state behind the constructor, d: state of the destructor's text, z: state directly behind the destructor
    c=C+p(a)+SEP[0]; dd=p(d)+DD+p(z)+SEP[1]
    return SRC[:i]+(c+dd if order=='cd' else dd+C+p(a)+SEP[0])+p(None)+SEP[2]+SRC[k:]
if __name__=='__main__':
    J=[]
    for o in ('cd','dc'):
        for a in (None,1,2,3):
            for z in (None,1,2): J.append(('6%s_%s_1_%s'%(o,a,z),form(a,1,z,o),F0))
    for a,d,z in ((None,2,None),(1,2,None),(2,2,None),(None,2,1),(1,None,1),(2,None,2)): J.append(('6cd_%s_%s_%s'%(a,d,z),form(a,d,z),F0))
    rep(J)
