#include "fable_compiler.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CPersonalScript_EmptyScript.h"
#include "engine/CIsThingConscious.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/fable_script_text.h"


#include "engine/TRetVoid.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
inline NScript::CPersonalScript_EmptyScript::CLeader::CLeader(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CEmptyData*)data; }
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_EmptyScript::CLeader::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{ return CCountedPointer<CEntityScriptBase>(new CLeader(parent, data, me)); }
void ZProbe() { CScriptGameResourceObjectScriptedThingBase h; }
inline void NScript::CPersonalScript_EmptyScript::CLeader::Main()
{
    SetPredicate(CIsThingConscious(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    long marker = 1;
    while (!IsActiveThreadTerminating()) {
    {
        CScriptThing target = Game.GetThingWithScriptName("Marker" + GFIntToCharString(marker));
        CScriptGameResourceObjectScriptedThingBase handle;
        if (handle.IsValid()) handle.Release();
        while (!Game.StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
            return;
#pragma inline_depth()
        handle.MoveToThing(target, 0.5f, (EScriptEntityMoveType)0, true, true, false, true);
        Game.Pause(5.0f);
        marker++;
        if (marker > 6) marker = 1;
#pragma inline_depth(0)
    }
#pragma inline_depth()
    Game.NewScriptFrame();
    }
}

namespace { typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&); }
Factory ReferenceLeader() { return &NScript::CPersonalScript_EmptyScript::CLeader::Alloc; }
