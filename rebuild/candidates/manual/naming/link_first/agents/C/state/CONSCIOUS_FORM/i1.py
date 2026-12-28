import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from ec import *
HEAD=SRC[:SRC.index('FABLE_FORCEINLINE NScript::CIsThingConscious::CIsThingConscious')].rstrip()
HEAD='\n'.join(l for l in HEAD.split('\n') if not l.startswith('//'))
CLS='''
#include "engine/TRetVoid.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
inline NScript::CPersonalScript_EmptyScript::CLeader::CLeader(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CEmptyData*)data; }
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_EmptyScript::CLeader::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{ return CCountedPointer<CEntityScriptBase>(new CLeader(parent, data, me)); }
'''
REF='''
namespace { typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&); }
Factory ReferenceLeader() { return &NScript::CPersonalScript_EmptyScript::CLeader::Alloc; }
'''
def main(a='',b='',c='',ret='return _Fail_Val.Return()',num=0,scope=0,loop=0):
    P=lambda n,x: '#pragma inline_depth(%s)\n%s\n#pragma inline_depth()\n'%(n,x) if n!='' else x+'\n'
    N='6'
    s='inline void NScript::CPersonalScript_EmptyScript::CLeader::Main()\n{\n'
    if 'Fail' in ret: s+='    TRetVoid _Fail_Val;\n'
    s+='    SetPredicate(CIsThingConscious(Me));\n    Game.NewScriptFrame();\n    if (IsActiveThreadTerminating()) %s;\n'%ret
    if num: s+='    long NumMarkers = 6;\n'; N='NumMarkers'
    s+='    long marker = 1;\n'
    if loop: s+='    for (; ; Game.NewScriptFrame()) {\n    if (IsActiveThreadTerminating()) %s;\n'%ret
    else: s+='    while (!IsActiveThreadTerminating()) {\n'
    if not loop: s+='    {\n'
    s+='''        CScriptThing target = Game.GetThingWithScriptName("Marker" + GFIntToCharString(marker));
        CScriptGameResourceObjectScriptedThingBase handle;
        if (handle.IsValid()) handle.Release();
        while (!Game.StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
'''+P(a,'                %s;'%ret)+'        }\n        if (IsActiveThreadTerminating())\n'+P(b,'            %s;'%ret)
    s+='''        handle.MoveToThing(target, 0.5f, (EScriptEntityMoveType)0, true, true, false, true);
        Game.Pause(5.0f);
        marker++;
        if (marker > %s) marker = 1;
'''%N
    if not loop:
        s+=(('#pragma inline_depth(%s)\n    }\n#pragma inline_depth()\n'%c) if c!='' else '    }\n')+'    Game.NewScriptFrame();\n    }\n'
    else: s+=('#pragma inline_depth(%s)\n    }\n#pragma inline_depth()\n'%c) if c!='' else '    }\n'
    return s+'}\n'
def whole(m,top='',extra='',head=None): return top+(head or HEAD)+'\n'+extra+CLS+m+REF
if __name__=='__main__':
    J=[]
    for l in (0,1):
        for r in ('return','return _Fail_Val.Return()'):
            for pr in (('','',''),('','0','0')):
                J.append(('i1_l%d_%s_%s'%(l,'F' if 'F' in r else 'r',''.join(x or '-' for x in pr)),whole(main(*pr,ret=r,loop=l)),F0))
    for v in (6,7,8,9,10,12):
        for pr in (('','',''),('','0','0')):
            J.append(('i1_v%d_%s'%(v,''.join(x or '-' for x in pr)),bud(whole(main(*pr))),F0+['/Og-','/d2vol%d'%v]))
    rep(J)
