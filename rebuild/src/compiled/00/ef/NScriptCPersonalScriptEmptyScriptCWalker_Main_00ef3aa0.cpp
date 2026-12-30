// NScript::CPersonalScript_EmptyScript::CWalker::Main() -- Cham's walk between the two map markers: hold an alive filter over Me, look up "InMap1" / "InMap2", make Me scared, take Me under scripted control (priority 4, retried each frame), move to InMap1, then keep following the precalculated routes to InMap1 and InMap2 every frame
// Leaf: ?Main@CWalker@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF3AA0, 444 bytes; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy ctor @ 0x004ABE90 / ~CScriptThing @ 0x004AA840, CEntityScriptBase::SetPredicate @ 0x00F35B10,
//          ~CIsThingAlive @ 0x00E241B0, CEntityScriptBase::IsActiveThreadTerminating @ 0x00F35B30,
//          CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CBaseObject::CBaseObject @ 0x0099A380,
//          CScriptGameResourceObjectScriptedThingBase IsValid @ 0x00CD23B9 / Release @ 0x00CD2770 (propagated labels, as in
//          the landed 0x00EB6200), MoveToThing @ 0x007E7300 (slot 5) and FollowPreCalculatedRoute @ 0x007E7310 (slot 6) called
//          directly on the local, its destructor @ 0x007E74D0; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity,
//          72 GetThingWithScriptName (by value), 496 EntitySetAsScared (ghidra_out/cgsi_slots_aligned.tsv).
//          Literals "InMap1" @ 0x012F6410, "InMap2" @ 0x012F6408.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8} as in the landed entity Mains; the scripted-thing handle (vtable
//         0x0127094C, 0x10 bytes) as in the landed CSummonerToKill::Main 0x00D7DD80.
// Shape: the alive-filter prelude with the out-of-line filter destructor; the two markers are by-value function-scope
//        locals built from implicit-conversion name temporaries; the handle follows them; the follow loop is a rotated
//        `while (!IsActiveThreadTerminating())`. MoveToThing's 0.0f distance is the `push 0`.
// Naming wave 35: identity reg 00ef0336 "Walker" in 00ef0090; Alloc 00ef39c0; vtable 012f63ec slot 1; PDB ?Main@CWalker@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces CCham::Main: current name also held by 00ef84d0,00f14770; CCham::Main is at 00f14770 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Main@CWalker@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CCham@@QAEXXZ`; this source now defines the PDB member (class CCham renamed CWalker); same bytes.
// Model: the predicate and the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CPersonalScript_EmptyScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CPersonalScript_EmptyScript::CWalker::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptThing inMap1 = Game->GetThingWithScriptName("InMap1");
    CScriptThing inMap2 = Game->GetThingWithScriptName("InMap2");
    Game->EntitySetAsScared(Me, true);
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    scripted.MoveToThing(inMap1, 0.0f, ENTITY_MOVE_WALK, true, true, false, true);
    while (!IsActiveThreadTerminating()) {
        scripted.FollowPreCalculatedRoute(inMap1, ENTITY_MOVE_RUN, true, false);
        scripted.FollowPreCalculatedRoute(inMap2, ENTITY_MOVE_RUN, true, false);
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CWalker& other) { return new NScript::CPersonalScript_EmptyScript::CWalker(other); }
}
