// NScript::CPersonalScript_EmptyScript::CUndeadDude::Main() -- restart-marker entity script: alive filter on Me; take Me under scripted control (priority 4, retried each frame), look up "Marker1" / "Marker2", then until the script is done walk to Marker1 at a 1.5 max walking speed, reset the speed, walk to Marker2 and wait a frame
// Leaf: ?Main@CUndeadDude@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF34A0, length 441 bytes (+ int3 padding).
// Callees: CScriptThing copy ctor @ 0x004ABE90 / ~CScriptThing @ 0x004AA840, CEntityScriptBase::SetPredicate @ 0x00F35B10,
//          ~CIsThingAlive @ 0x00E241B0, CEntityScriptBase::IsActiveThreadTerminating @ 0x00F35B30, CCharString(const char*, long)
//          @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CBaseObject::CBaseObject @ 0x0099A380, the scripted-thing handle's
//          IsValid @ 0x00CD23B9 / Release @ 0x00CD2770, MoveToThing @ 0x007E7300 (direct on the local) and its destructor
//          @ 0x007E74D0; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName,
//          489 EntitySetMaxWalkingSpeed (+0x7a4), 491 EntityResetMaxWalkingSpeed (+0x7ac). Literals "Marker1" @ 0x012F63AC,
//          "Marker2" @ 0x012F63A4.
// Layout / model: the landed CCham::Main 0x00EF3AA0 (same module, same handle and entity-script base).
// Shape: the handle is declared before the two markers (it is destroyed last); the walk loop is a rotated
//          `while (!IsActiveThreadTerminating())`; the 1.5f speed is pushed as its bit pattern.
// Naming wave 35: identity reg 00ef039d "UndeadDude" in 00ef0090; Alloc 00ef33c0; vtable 012f6388 slot 1; PDB ?Main@CUndeadDude@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces CM_RestartMarker::Main: current name also held by 00dc21f0; CM_RestartMarker::Main is at 00dc21f0 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Main@CUndeadDude@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CM_RestartMarker@@QAEXXZ`; this source now defines the PDB member (class CM_RestartMarker renamed CUndeadDude); same bytes.
// Model: the script's classes are the shared headers' now; no class of its own.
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
inline void NScript::CPersonalScript_EmptyScript::CUndeadDude::Main()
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
    CScriptThing marker1 = Game->GetThingWithScriptName("Marker1");
    CScriptThing marker2 = Game->GetThingWithScriptName("Marker2");
    while (!IsActiveThreadTerminating()) {
        Game->EntitySetMaxWalkingSpeed(Me, 1.5f);
        scripted.MoveToThing(marker1, 0.0f, ENTITY_MOVE_WALK, true, true, false, true);
        Game->EntityResetMaxWalkingSpeed(Me);
        scripted.MoveToThing(marker2, 0.0f, ENTITY_MOVE_WALK, true, true, false, true);
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CUndeadDude& other) { return new NScript::CPersonalScript_EmptyScript::CUndeadDude(other); }
}
