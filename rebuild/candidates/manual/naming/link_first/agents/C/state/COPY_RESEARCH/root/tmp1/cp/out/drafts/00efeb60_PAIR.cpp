// NScript::CBenTestScriptsScript::CBalvMarker::Main() -- spooky balverine marker: hold an alive filter over Me; each round create "CREATURE_BALVERINE_01" (script name "SpookyBalv") at the marker, take it under scripted control (priority 4), wait until the marker is on screen, play its "ATTACK_THEN_JUMP_INTO_SKY" combat animation, wait for it to finish, remove the creature, then wait until the marker is off screen again
// Leaf: ?Main@CBalvMarker@CBenTestScriptsScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EFEB60, 751 bytes (752 with padding); entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy ctor 0x004ABE90 / ~CScriptThing 0x004AA840 (out-of-line copy) / ~CBaseClass 0x0099A2E0,
//   ~CIsThingAlive 0x00E241B0 (out of line in this module, filter vtable 0x012C32F0), CEntityScriptBase::SetPredicate
//   0x00F35B10 / IsActiveThreadTerminating 0x00F35B30, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   CBaseObject ctor 0x0099A380 / dtor 0x0099A430, handle (vtable 0x0127094C) PlayCombatAnimation 0x007E73E0,
//   IsPerformingScriptTask 0x007E7450, out-of-line dtor 0x007E74D0, operator delete 0x00BFE9BC;
//   CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity (result dropped), 91 CreateCreature,
//   108 RemoveThing, 421 IsCameraPosOnScreen; CScriptThing slot 6 GetPos.
//   Literals "SpookyBalv" 0x012F6F68, "CREATURE_BALVERINE_01" 0x012DFD08, "ATTACK_THEN_JUMP_INTO_SKY" 0x013AC86C.
// Layout: Ego_r.pdb CBalvMarker (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
// Shape: the text of the debug build (FableWin.exe, this function at 0x03B02950): `return _Fail_Val.Return();` at every way out, the locals balv and seh_balv in the loop, and the
//   loop written with the macro for the scope of loop variables, `if (false) { } else for (...)` (its constant test stands at 0x03B029D9). The macro leaves no code, but
//   VC7.1 counts the branch when it estimates how often a block runs: the return in the first wait has both destructors expanded, every later one calls 0x007E74D0 and 0x004AA840.
// Model: engine/CBenTestScriptsScript.h, FABLE_RETAIL_CBENTESTSCRIPTSSCRIPT_BALVMARKER; every class is the shared one. The class body of CBalvMarker is Ego_r.pdb's.
// Naming wave 35: identity reg 00efe5c6 "BalvMarker" in 00efe4b0; Alloc 00efea80; vtable 012f6f4c slot 1; PDB ?Main@CBalvMarker@CBenTestScriptsScript@NScript@@; refs=1; was under-qualified CBalvMarker::Main (wave3/labels_alloc.tsv); PDB ?Main@CBalvMarker@CBenTestScriptsScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CBENTESTSCRIPTSSCRIPT_BALVMARKER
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
#include "engine/CBenTestScriptsScript.h"
#include "engine/CIsThingAlive.h"
inline CScriptThing::~CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* thing = PImp.operator->(); if (!thing) return NullCoord; return thing->GetPos(); }   // 0x004AA980
class NScript::CBenTestScriptsScript::CBalvMarker : public CEntityScriptBase {
protected:
    CBenTestScriptsScript& ParentClass;                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
    virtual void Init();
public:
    virtual CScriptBase* GetParentScript() const;
};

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
inline void NScript::CBenTestScriptsScript::CBalvMarker::Main()
{
    TRetVoid _Fail_Val;
    {
        CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (false) { } else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptThing balv = Game->CreateCreature("CREATURE_BALVERINE_01", Me.GetPos(), "SpookyBalv", false);
        CScriptGameResourceObjectScriptedThingBase seh_balv;
        Game->StartScriptingEntity(balv, seh_balv, SCRIPT_AI_PRIORITY_HIGHEST);
        while (!Game->IsCameraPosOnScreen(Me.GetPos())) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        seh_balv.PlayCombatAnimation("ATTACK_THEN_JUMP_INTO_SKY", true, false, false, true, false, false);
        while (seh_balv.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->RemoveThing(balv, false, true);
        while (Game->IsCameraPosOnScreen(Me.GetPos())) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CBenTestScriptsScript::CBalvMarker& other) { return new NScript::CBenTestScriptsScript::CBalvMarker(other); }
}
