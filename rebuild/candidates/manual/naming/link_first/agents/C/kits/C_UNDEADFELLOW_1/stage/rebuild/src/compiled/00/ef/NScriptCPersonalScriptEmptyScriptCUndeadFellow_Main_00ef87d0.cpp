// NScript::CPersonalScript_EmptyScript::CUndeadFellow::Main() -- the empty personal script's "UndeadFellow": run while Me, Marker4 and Marker5 are alive, start the parent script's ChangeAlpha on Me, take Me under scripted control (priority 4) and walk between the two markers until the thread ends
// Inline-budget: /Og- with `#pragma optimize("g", on)` and /d2vol8 -- VC7.1's budget inliner, as in the landed 0x00CE15E0; without /d2vol8 this function has 791 bytes, without optimize 1679, with plain /O2 1019
// Inline-budget: __forceinline ~CPredicate_And of two terms -- expanded in the end of the predicate temporaries; Fable.exe calls ~CIsThingAlive 0x00E241B0 there; without it 983 bytes
// Inline-budget: CSpawnedFunc1 constructor specialised under inline_depth(0) -- its copy 0x004ABE90 and end 0x004AA840 of the by-value argument are calls; without it 1047 bytes
// Inline-budget: inline_depth(1) behind that constructor, then a declaration, then the reset -- ??_GCSpawnedFunc1 is compiled with this state and has the 40 bytes of 0x00EF8D00; with another state, or without the declaration, 30
// Inline-budget: inline_depth(0) at the three returns after the scripting wait -- the ends of object, marker5 and marker4 are calls there (0x007E74D0, 0x004AA840); without one of them 1148 to 1159 bytes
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
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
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

template<> FABLE_FORCEINLINE NScript::CPredicate_And<NScript::CIsThingAlive, NScript::CIsThingAlive>::~CPredicate_And() { }

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CPersonalScript_EmptyScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CPersonalScript_EmptyScript* pclass,
    void (NScript::CPersonalScript_EmptyScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name, id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
namespace NScript { class CPersonalScript_EmptyScript; }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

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
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    while (!IsActiveThreadTerminating()) {
        object.MoveToThing(marker4, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        object.MoveToThing(marker5, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        Game.NewScriptFrame();
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
}
