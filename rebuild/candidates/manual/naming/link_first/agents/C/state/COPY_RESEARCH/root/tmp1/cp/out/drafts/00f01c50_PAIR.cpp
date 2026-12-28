// NScript::CQ_CinemaTestScript::CDummy::Main() -- entity-script Main (vtable 0x012F7338 slot 1): register an is-alive functor over Me, run one script frame, then (unless done) keep trying, a frame at a time, to start scripting Me through a fresh local handle
// Leaf: ?Main@CDummy@CQ_CinemaTestScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Identity (naming wave 11): ?Main@CDummy@CQ_CinemaTestScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F7338 slot 1 is stored by the factory 0x00F01B60 registered as "Dummy"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F01C50, 205 bytes (+ int3 padding).
// Identity: the catalog/BSim label "NScript::CQ_EndGameFocalSitesScript::CEndGameScarletRobe::Main" is a 0.58-similarity guess;
//   the body is slot 1 of vtable 0x012F7338, built by the 0x1c-byte factory 0x00F01B60 (registered under the name "Dummy"
//   at 0x00F018D9); a sibling of 0x00EFF4D0 (same shape without the SetThingHasInformation call, priority 1). 28 bytes matches the PDB CEndGameScarletRobe, so the label is kept; the true class is unproven.
// Callees: CScriptThing copy ctor 0x004ABE90 (the functor's member), the functor registration 0x00F35B10 and IsDone 0x00F35B30
//   (on `this`), the functor's out-of-line dtor 0x00EF7AB0 (vtable 0x012C2FE8: NScript::CIsThingConscious::~CIsThingConscious, Ego_r + FableWin; was CScriptThingFunctor_00ef7ab0),
//   CBaseObject::CBaseObject() 0x0099A380, the handle's IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0
//   (vtable 0x0127094C = CScriptGameResourceObjectScriptedThingBase), game interface slots 7 NewScriptFrame, 8
//   StartScriptingEntity.
// Layout: CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass +0x14, PMasterData +0x18.
// Shape: the functor is a scoped frame object (its own {} block); the handle is a function-scope local default-constructed
//   inline (CBaseObject ctor, own vtable, PImp {0,0} as an embedded member object so the zero stores follow the vtable store);
//   the `while (!Start(...)) { NewScriptFrame(); if (IsActiveThreadTerminating()) return; } IsActiveThreadTerminating();` loop is rotated with &Me in edi.
// Naming wave 35: identity reg 00f01902 "Dummy" in 00f018b0; Alloc 00f01b60; vtable 012f7338 slot 1; PDB ?Main@CDummy@CQ_CinemaTestScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces CEndGameScarletRobe::Main: current name also held by 00efe700,00eff4d0; CEndGameScarletRobe::Main is at 00d2d060 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Main@CDummy@CQ_CinemaTestScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
namespace NScript { class CPredicateBase; }
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"

// NScript::CIsThingConscious: the retail model (vtable 0x012C2FE8, Thing +0x04, 0x10); its dtor 0x00EF7AB0 is called out of line
//   (agentNF25b: was the address-named local CScriptThingFunctor_00ef7ab0).
#include "engine/CIsThingConscious.h"

#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)

struct CCountedPointer_ScriptedThing {                 // PImp {Data, Info}
    void* Data;
    void* Info;
    CCountedPointer_ScriptedThing() : Data(0), Info(0) { }
};

#include "engine/fable_slot_types.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"


enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOW = 1 };

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
#include "engine/CEntityScriptBase.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840

namespace NScript {
class CQ_CinemaTestScript {                // the PDB owner script (naming wave 11); only its nested entity class is modelled
public:
    class CDummy;                        // the entity class below (naming wave 11)
};
}
using NScript::CQ_CinemaTestScript;
namespace NScript {
class CQ_CinemaTestScript::CDummy : public CEntityScriptBase {
public:
        void*                 ParentClass;                 // +0x14
    void*                 PMasterData;                 // +0x18
private:
    virtual void Main();   // PDB ?Main@<entity>@..@@EAEXXZ: every entity override is private (slot 1)
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
public:
};
}

inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingConscious(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingConscious there (0x00EF7AB0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CQ_CinemaTestScript::CDummy::Main()
{
    {
        CIsThingConscious predicate(Me);
        SetPredicate(predicate);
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
    CScriptGameResourceObjectScriptedThingBase handle;
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_LOW)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    IsActiveThreadTerminating();
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CQ_CinemaTestScript::CDummy& other) { return new NScript::CQ_CinemaTestScript::CDummy(other); }
}
