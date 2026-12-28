import os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_UNDEADFELLOW_1/'
T='''// NScript::CPersonalScript_EmptyScript::CUndeadFellow::Main() -- the empty personal script's "UndeadFellow": run while Me, Marker4 and Marker5 are alive, start the parent script's ChangeAlpha on Me, take Me under scripted control (priority 4) and walk between the two markers until the thread ends
@BUDGET@
// Leaf: ?Main@CUndeadFellow@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF87D0, 1003 bytes, plain `ret`; entity-script vtable 0x012F64FC slot 1.
// Identity: the landed CUndeadFellow::Alloc 0x00EF47C0 stores that table into the 0x1C-byte object it news; Ego_r.pdb has the name.
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, operator+ 0x0099F570, CScriptThing copy 0x004ABE90 / ~ 0x004AA840, operator new 0x00BFEA1A,
//   CSpawnedFuncBase 0x00CDD450, CScriptBase::AddSpawnedFunction 0x00CB7E50, CPredicate_And of two 0x00E24760 and of three 0x00EF5BC0,
//   ~CIsThingAlive 0x00E241B0, SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseObject 0x0099A380, the scripted thing's
//   IsValid 0x00CD23B9 / Release 0x00CD2770 / MoveToThing 0x007E7300 / ~ 0x007E74D0; ChangeAlpha 0x00EF8BC0 (its address);
//   CGameScriptInterfaceBase slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName.
// Data: tables CIsThingAlive 0x012C32F0, CPredicate_And of two 0x012E1B70 and of three 0x012F6628, CSpawnedFunc1 0x012F6888,
//   CScriptGameResourceObjectScriptedThingBase 0x0127094C.
#ifdef _MSC_VER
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
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_SPEECH_EXIT_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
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

@AN@template<> FABLE_FORCEINLINE NScript::CPredicate_And<NScript::CIsThingAlive, NScript::CIsThingAlive>::~CPredicate_And() { }

@CT0@#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CPersonalScript_EmptyScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CPersonalScript_EmptyScript* pclass,
    void (NScript::CPersonalScript_EmptyScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name, id), Func(func), PClass(pclass), Par1(par1) { }
@SEP@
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
        if (IsActiveThreadTerminating())
@R1@    }
    if (IsActiveThreadTerminating())
@R2@    while (!IsActiveThreadTerminating()) {
        object.MoveToThing(marker4, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        object.MoveToThing(marker5, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        Game.NewScriptFrame();
    }
@R3@}
}
'''
P=lambda s:'#ifdef _MSC_VER\n%s#endif\n'%s
D=lambda n:'#pragma inline_depth(%s)\n'%n
def ret(on,ind): return (P(D(0)) if on else '')+ind+'return;\n'+(P(D('')) if on else '')
SEP=lambda d,a=1: P(D(a))+d+'\n'+P(D(''))
def make(an=1,ct=1,sep=SEP('class CPersonalScript_EmptyScript;'),r=(1,1,1),off=(),g=1,r3=1):
    t=T.replace('@R1@',ret(r[0],'            ')).replace('@R2@',ret(r[1],'        ')).replace('@R3@',ret(r[2],'    ') if r3 else '').replace('@SEP@',sep)
    i,j=t.index('@AN@'),t.index('@CT0@'); t=t[:i]+(t[i+4:j] if an else '')+t[j+5:]
    if not ct:
        i=t.index(P(D(0))+'template<> FABLE_FORCEINLINE CSpawnedFunc1'); j=t.index('Par1(par1) { }\n',i)+15; t=t[:i]+t[j:]
    for s in off: assert '#define FABLE_RETAIL_'+s+'\n' in t,s; t=t.replace('#define FABLE_RETAIL_'+s+'\n','')
    if not g: t=t.replace(P('#pragma optimize("g", on)\n'),'')
    return t if __name__=='__main__' else t.replace('@BUDGET@\n','')
if __name__=='__main__':
    exec(open(R+'final.py').read())
    open(R+'e/00ef87d0.cpp','w').write(make(**KW).replace('@BUDGET@',BUDGET)); print('written')
