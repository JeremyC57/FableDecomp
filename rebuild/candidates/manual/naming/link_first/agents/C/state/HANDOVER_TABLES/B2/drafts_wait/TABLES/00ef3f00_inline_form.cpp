// NScript::CPersonalScript_EmptyScript::CLeader::Main() -- patrol leader: forever walks to Marker1 .. Marker6 in turn (MoveToThing at 0.5, then a 5-second pause), re-taking scripting control for each leg
// Leaf: ?Main@CLeader@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// TRIAL, not whole: 511 of 547 bytes, plain /O2 /Oy /W3. All copies equal their homes (??_GCIsThingConscious 45, ~CScriptThing 66, ??_GCScriptThing 87, ~handle 66, ??_G handle 87). No header is changed.
// Left: at the return inside the wait loop ~handle is expanded but calls ~CCountedPointer, which Fable.exe has expanded (0x00EF4089).
// Main, the constructor and Alloc are inline: FableWin.pdb and Ego_r.pdb have them in jonathan_test_scripts.hpp (Alloc, constructor 1370, Init 1372, Main 1375-1400).
// Inline-budget: inline_depth(0) at the end of the loop's block and at the return after the wait loop: Fable.exe calls both destructors there (0x00EF405C / 0x00EF4065, 0x00EF410D / 0x00EF4116).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF3F00, 547 bytes (+ int3 padding).
// Callees: the is-conscious predicate NScript::CIsThingConscious (vtable 0x012C2FE8, CScriptThing copy 0x004ABE90), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, GFIntToCharString 0x0099F830 and operator+(const char*, const CCharString&) 0x0099F690
//   (both __fastcall, hidden result in ecx), CCharString dtor 0x0099EAE0, the scripted-thing handle (CBaseObject ctor 0x0099A380
//   / dtor 0x0099A430, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToThing 0x007E7300, out-of-line dtor 0x007E74D0, base
//   vtable 0x0126008C), CScriptThing dtor (out-of-line copy 0x004AA840, base ~CBaseClass 0x0099A2E0), operator delete 0x00BFE9BC;
//   GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName, 376 Pause. String "Marker" 0x01245BE0.
// Layout: CLeader (Ego_r.pdb,
//   28 bytes): ParentClass +0x14 (CPersonalScript_EmptyScript), PMasterData +0x18.
// Shape: the target thing and the handle are plain local variables of the block. Fable.exe expands their destructors at the return inside the wait loop only
//   (0x00EF4089 to 0x00EF4100) and calls them elsewhere: 0x007E74D0 and 0x004AA840 at 0x00EF405C / 0x00EF4065 and at 0x00EF410D / 0x00EF4116.
#include "fable_compiler.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CPersonalScript_EmptyScript.h"
#include "engine/CIsThingConscious.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/fable_script_text.h"

// Fable.exe expands both in this function; the header only declares them.
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

inline void NScript::CPersonalScript_EmptyScript::CLeader::Main()
{
    SetPredicate(CIsThingConscious(Me));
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
            handle.MoveToThing(target, 0.5f, ENTITY_MOVE_WALK, true, true, false, true);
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

inline NScript::CPersonalScript_EmptyScript::CLeader::CLeader(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent), PMasterData((CEmptyData*)data) { }
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_EmptyScript::CLeader::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CLeader(parent, data, me));
}
namespace {
typedef NScript::CPersonalScript_EmptyScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceLeader() { return &Parent::CLeader::Alloc; }
}
