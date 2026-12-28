import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p5 import *
CT2=CT.replace('new CPredicate_And(*this)','new CPredicate_And(Predicate1, Predicate2)')
Y=open(S+'/tmp1/ec/i5_loc_00/x.cpp').read()
HD='#include "engine/CIsThingConscious.h"\n'
i=Y.index('inline NScript::CIsThingConscious::CIsThingConscious'); j=Y.index('inline NScript::CPersonalScript_EmptyScript::CLeader::CLeader'); k=Y.index('void ZProbe')
R=Y[Y.index('\nnamespace { typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)'):]
def m(n,ct=CT,inc=0,v='CLeader'):
    e=' && '.join(['CIsThingAlive(Me)']*n)
    M='inline void NScript::CPersonalScript_EmptyScript::CLeader::Main()\n{\n    SetPredicate(%s);\n    Game.NewScriptFrame();\n}\n'%e
    h=Y[:i].replace(HD,('#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n' if inc else '')+'#include "engine/CIsThingAlive.h"\n#include "engine/CPredicate_And.h"\n')
    return h+AL+ct+('' if inc else DT)+Y[j:k]+M+R
if __name__=='__main__':
    J=[]
    for a,ns in (('00ef6f40',(3,4)),('00ef6fe0',(4,5)),('00ef7060',(5,6))):
        for n in ns:
            for c,ct in (('c',CT),('p',CT2)): J.append(('p7_%d%s'%(n,c),a,m(n,ct),F0))
    rep(J)
