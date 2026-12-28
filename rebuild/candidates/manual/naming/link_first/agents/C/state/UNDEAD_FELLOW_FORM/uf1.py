import sys,os
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from v import allrun
HEAD='''class CCPPointerInfo;
#ifdef BUD
#pragma optimize("g", on)
#endif
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
%s
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CPersonalScript_EmptyScript.h"
class NScript::CPersonalScript_EmptyScript::CUndeadFellow : public CEntityScriptBase {
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CUndeadFellow(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Init();
    virtual void Main();
};
%s
namespace NScript {
void CPersonalScript_EmptyScript::CUndeadFellow::Main()
{
    CScriptThing marker4 = Game.GetThingWithScriptName("Marker4");
    CScriptThing marker5 = Game.GetThingWithScriptName("Marker5");
    SetPredicate(CIsThingAlive(Me) && CIsThingAlive(marker4) && CIsThingAlive(marker5));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    ParentClass.AddSpawnedFunction(new CSpawnedFunc1<CPersonalScript_EmptyScript, CScriptThing>(
                                       CCharString("ParentClass.") + CCharString("ChangeAlpha"), 0, &ParentClass,
                                       &CPersonalScript_EmptyScript::ChangeAlpha, Me),
                                   CCharString(""));
    CScriptGameResourceObjectScriptedThingBase object;
    if (object.IsValid()) object.Release();
    while (!Game.StartScriptingEntity(Me, object, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    while (!IsActiveThreadTerminating()) {
        object.MoveToThing(marker4, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        object.MoveToThing(marker5, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        Game.NewScriptFrame();
    }
}
}
'''
A='#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31\n'; D='#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR\n'
SETS={'all':(A+D,''),'noncopy':(A+D+'#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY\n','')}
def go(jobs):
    for n,r in allrun(jobs,4):
        if isinstance(r,str): print(n,'ERR',r[-250:]); continue
        g=lambda k:[v for a,v in r.items() if k in a]
        print(n,'own',g('?Main@CUndeadFellow'),'cA',g('??1CIsThingAlive'),'gA',g('??_GCIsThingAlive'),'copy',g('??0CScriptThing@@QAE@ABV'),'gT',g('??_GCScriptThing'),'And',[ (a[:3],v) for a,v in r.items() if 'CPredicate_And' in a[:22]])
if __name__=='__main__':
    P='/O2 /Oy /W3'.split()
    J=[('uf_all_p',HEAD%SETS['all'],P,[])]+[('uf_all_v%d'%v,'#define BUD\n'+HEAD%SETS['all'],P+['/Og-','/d2vol%d'%v],[]) for v in (2,4,6,7,8,9,10,12,14,16,20,24,30)]
    go(J)
