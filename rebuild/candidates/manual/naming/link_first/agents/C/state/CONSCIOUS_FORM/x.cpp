// NScript::CPersonalScript_EmptyScript::CLeader::Main() -- patrol leader: forever walks to Marker1 .. Marker6 in turn (MoveToThing at 0.5, then a 5-second pause), re-taking scripting control for each leg
// Leaf: ?Main@CLeader@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF3F00, 547 bytes (+ int3 padding).
// Callees: the is-conscious predicate NScript::CIsThingConscious (vtable 0x012C2FE8, CScriptThing copy 0x004ABE90), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, GFIntToCharString 0x0099F830 and operator+(const char*, const CCharString&) 0x0099F690
//   (both __fastcall, hidden result in ecx), CCharString dtor 0x0099EAE0, the scripted-thing handle (CBaseObject ctor 0x0099A380
//   / dtor 0x0099A430, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToThing 0x007E7300, out-of-line dtor 0x007E74D0, base
//   vtable 0x0126008C), CScriptThing dtor (out-of-line copy 0x004AA840, base ~CBaseClass 0x0099A2E0), operator delete 0x00BFE9BC;
//   GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName, 376 Pause. String "Marker" 0x01245BE0.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60 (GameCalls interface copied from it). CLeader (Ego_r.pdb,
//   28 bytes): ParentClass +0x14 (CPersonalScript_EmptyScript), PMasterData +0x18.
// Shape: the inline-once destructor band (landed CBalvMarker::Main 0x00EFEB60 idiom): retail expands both locals' destructors
//   at the return inside the StartScriptingEntity wait loop only and calls the out-of-line copies (0x007E74D0, 0x004AA840)
//   elsewhere, so the target and the handle are destructor-less views and every exit destroys them by hand.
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

// Fable.exe expands both at this row's site; the bodies stand here, below the header.
FABLE_FORCEINLINE NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
FABLE_FORCEINLINE NScript::CIsThingConscious::~CIsThingConscious() { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

void NScript::CPersonalScript_EmptyScript::CLeader::Main()
{
    {
        CIsThingConscious filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    long marker = 1;
    while (!IsActiveThreadTerminating()) {
        {
            CScriptThing target = Game.GetThingWithScriptName("Marker" + GFIntToCharString(marker));
            CScriptGameResourceObjectScriptedThingBase handle;
            if (handle.IsValid())
                handle.Release();
            while (!Game.StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            handle.MoveToThing(target, 0.5f, (EScriptEntityMoveType)0, true, true, false, true);
            Game.Pause(5.0f);
            if (++marker > 6)
                marker = 1;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.NewScriptFrame();
    }
}
