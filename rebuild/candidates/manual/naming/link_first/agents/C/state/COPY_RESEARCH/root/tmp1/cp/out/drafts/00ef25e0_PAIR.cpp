// NScript::CPersonalScript_EmptyScript::CTriggerCrate::Main() -- test-script crate: each time the hero uses it, activate the "TestTheInventory" quest and drop a 10-point experience orb beside it; the next use deactivates the quest again
// Leaf: ?Main@CTriggerCrate@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF25E0, length 568 bytes.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, the is-alive predicate (vtable 0x012C32F0, out-of-line dtor
//   0x00E241B0), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0;
//   CScriptThing slots 6 GetPos, 20 MsgIsUsedBy; GameCalls slots 7 NewScriptFrame, 103 CreateExperienceOrb (by value,
//   result dropped), 276 ActivateQuest, 280 DeactivateQuest. Strings "SCRIPT_NAME_HERO", "TestTheInventory"; 1.0f 0x0122DED8.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8} (as the landed CMuteGuardOutsideWoods::Main 0x00D86150).
// Shape: script WAIT loops; the orb position is `Me.GetPos() + C3DVector(1, 1, 0)` through an inline operator+: VC7.1
//   folds the `Z + 0.0f` term to a plain x87 load of Z, and the three sums stay on the FPU stack (Z loaded first) until the
//   temporary is stored after the argument pushes. The orb handle is a discarded by-value result.
// Naming wave 35: identity reg 00ef082f "TriggerCrate" in 00ef0090; Alloc 00ef2500; vtable 012f6208 slot 1; PDB ?Main@CTriggerCrate@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTriggerCrate::Main (wave3/labels_alloc.tsv); PDB ?Main@CTriggerCrate@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CTriggerCrate@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
// Inline-budget: inline_depth(0) where a thing is destroyed: Fable.exe calls ~CScriptThing 0x004AA840 there, which stood compiled in its object long before this Main; in this small file it does not.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/C3DVector.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }   // 0x00E241B0
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts made the predicate before this Main; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
inline void NScript::CPersonalScript_EmptyScript::CTriggerCrate::Main()
{
    // Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
    {
        CIsThingAlive alive(Me);
        SetPredicate(alive);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    while (!IsActiveThreadTerminating()) {
        while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        Game.ActivateQuest("TestTheInventory");
        C3DVector position = Me.GetPos() + C3DVector(1.0f, 1.0f, 0.0f);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        Game.CreateExperienceOrb(position, 10);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        Game.DeactivateQuest("TestTheInventory", 0);
        Game.NewScriptFrame();
    }
}

inline NScript::CPersonalScript_EmptyScript::CTriggerCrate::CTriggerCrate(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent)
{
    PMasterData = static_cast<CEmptyData*>(data);
}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_EmptyScript::CTriggerCrate::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CTriggerCrate(parent, data, me));
}

// Fidelity: scaffolding, not retail. In retail CPersonalScript_EmptyScript::RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CPersonalScript_EmptyScript::CTriggerCrate::Alloc; }
}
