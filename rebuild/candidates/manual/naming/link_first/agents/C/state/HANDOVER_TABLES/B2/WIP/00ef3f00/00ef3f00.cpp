// Work in progress for 0x00EF3F00, not a row. See README.md in this folder.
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
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/TRetVoid.h"
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CPersonalScript_EmptyScript.h"
#include "engine/CIsThingConscious.h"
inline CScriptThing::~CScriptThing() { }
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
#pragma inline_depth(0)
inline NScript::CIsThingConscious::~CIsThingConscious() { }
#pragma inline_depth()
CCharString __fastcall GFIntToCharString(long value);                         // 0x0099F830
CCharString __fastcall operator+(const char* left, const CCharString& right); // 0x0099F690
void NScript::CPersonalScript_EmptyScript::CLeader::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingConscious(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    long current_marker = 1;
    const long MAX_MARKER_NUMBER = 6;
    if (false) { } else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptThing marker = Game->GetThingWithScriptName("Marker" + GFIntToCharString(current_marker));
        CScriptGameResourceObjectScriptedThingBase seh_me;
        if (seh_me.IsValid())
            seh_me.Release();
        while (!Game->StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        seh_me.MoveToThing(marker, 0.5f, ENTITY_MOVE_WALK, true, true, false, true);
        Game->Pause(5.0f);
        if (++current_marker > MAX_MARKER_NUMBER)
            current_marker = 1;
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
