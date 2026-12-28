// NScript::CPersonalScript_EmptyScript::CLeader::Main() -- patrol leader: forever walks to Marker1 .. Marker6 in turn (MoveToThing at 0.5, then a 5-second pause), re-taking scripting control for each leg
// Leaf: ?Main@CLeader@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Inline-budget: inline_depth(0) at the end of the loop's block: Fable.exe calls ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 and ~CScriptThing 0x004AA840 there (0x00EF405C, 0x00EF4065);
//   without it both are expanded there (661 bytes for 547). Where the pragma stands is inferred, no source shows it.
// Lines (jonathan_test_scripts.hpp, FableWin.pdb and Ego_r.pdb): Alloc and the constructor 1370, Init 1372, Main 1375-1400. So they are inline functions of the class, and Main is pick-any here.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF3F00, 547 bytes (+ int3 padding).
// Callees: the is-conscious predicate NScript::CIsThingConscious (vtable 0x012C2FE8, CScriptThing copy 0x004ABE90), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, GFIntToCharString 0x0099F830 and operator+(const char*, const CCharString&) 0x0099F690
//   (both __fastcall, hidden result in ecx), CCharString dtor 0x0099EAE0, the scripted-thing handle (CBaseObject ctor 0x0099A380
//   / dtor 0x0099A430, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToThing 0x007E7300, out-of-line dtor 0x007E74D0, base
//   vtable 0x0126008C), CScriptThing dtor (out-of-line copy 0x004AA840, base ~CBaseClass 0x0099A2E0), operator delete 0x00BFE9BC;
//   GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName, 376 Pause. String "Marker" 0x01245BE0.
// Layout: CLeader (Ego_r.pdb,
//   28 bytes): ParentClass +0x14 (CPersonalScript_EmptyScript), PMasterData +0x18.
// Shape: the target thing and the handle are local variables of the loop's block. Their destructors are expanded at the return inside the wait loop only (0x00EF4089 to 0x00EF4100); the return
//   behind the wait loop calls them (0x00EF410D, 0x00EF4116).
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

// Fable.exe expands both in Main; the header only declares them.
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

// Fidelity: scaffolding, not retail. VC7.1 expands a destructor completely if an earlier function of the file has used it. In Fable.exe's object other scripts used the handle before this Main; here this
// function does. Without it ~handle, expanded in Main, calls ~CCountedPointer (511 bytes).
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}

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
                return;
            handle.MoveToThing(target, 0.5f, ENTITY_MOVE_WALK, true, true, false, true);
            Game.Pause(5.0f);
            marker++;
            if (marker > 6)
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
// Fidelity: scaffolding, not retail. Fable.exe's object builds the leader in CLeader::Alloc (0x00EF3E20, a file of its own); here this function does, so that the compiler writes the class table and Main.
namespace {
CEntityScriptBase* CreateLeader(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CPersonalScript_EmptyScript::CLeader(parent, data, me);
}
}
