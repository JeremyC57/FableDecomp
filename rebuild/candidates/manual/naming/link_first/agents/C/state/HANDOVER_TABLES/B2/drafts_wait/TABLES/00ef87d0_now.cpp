#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CPersonalScript_EmptyScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
inline CScriptThing::~CScriptThing() { }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template <> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CPersonalScript_EmptyScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CPersonalScript_EmptyScript* pclass,
    void (NScript::CPersonalScript_EmptyScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name, id), Func(func), PClass(pclass), Par1(par1)
{
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif

void NScript::CPersonalScript_EmptyScript::CUndeadFellow::Main()
{
    CScriptThing marker4 = Game.GetThingWithScriptName("Marker4");
    CScriptThing marker5 = Game.GetThingWithScriptName("Marker5");
    SetPredicate(CIsThingAlive(Me) && CIsThingAlive(marker4) && CIsThingAlive(marker5));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    ParentClass.AddSpawnedFunction(new CSpawnedFunc1<CPersonalScript_EmptyScript, CScriptThing>(CCharString("ParentClass.") + CCharString("ChangeAlpha"), 0, &ParentClass,
        &CPersonalScript_EmptyScript::ChangeAlpha, Me), CCharString(""));
    CScriptGameResourceObjectScriptedThingBase object;
    if (object.IsValid())
        object.Release();
    while (!Game.StartScriptingEntity(Me, object, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating())
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    if (IsActiveThreadTerminating())
        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    for (;;) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating())
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        object.MoveToThing(marker4, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        object.MoveToThing(marker5, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
        Game.NewScriptFrame();
    }
}
