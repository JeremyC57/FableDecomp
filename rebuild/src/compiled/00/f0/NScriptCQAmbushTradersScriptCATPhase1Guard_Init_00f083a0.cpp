// NScript::CQ_AmbushTradersScript::CAT_Phase1Guard::Init() -- the ambush-traders phase-1 guard: make him and the hero enemies of each other, then each living bandit of the parent script's AllBandits (stopping if the thread is done), and spawn the parent's WatchForEnemyDeath thread on him
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 29 (family sfbr): the thread class derives from the retail CSpawnedFuncBase (engine/CSpawnedFuncBase.h; Ego_r.pdb / FableWin.pdb
//   ??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z 0x00CDD450, implicit ??1CSpawnedFuncBase@@UAE@XZ 0x00CDD4C0). Was the invented
//   CScriptProcessBaseRuntime / CSpawnedFuncBaseRuntime pair (virtual ~CSpawnedFuncBaseRuntime, RuntimeHookCDD410 / CDD420).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F083A0, 481 bytes (496 with padding), plain `ret`.
// Identity: Ego_r.pdb CAT_Phase1Guard (28 bytes, ParentClass CQ_AmbushTradersScript*); the spawned callback 0x00F08590
//   (catalog "Script_Hero_Morphs_Thread") is CQ_AmbushTradersScript::WatchForEnemyDeath (literal 0x012F8114).
// Callees: CGameScriptInterface GetHero 70 (+0x118), EntitySetThingAsEnemyOfThing 597 (+0x954); CScriptThing IsAlive
//   slot 75 (+0x12c); IsDone 0x00F35B30 on `this` (catalog "CCreatureAction_TrollWhackGroundBase::Initialise", as the
//   landed CHTE_Prisoner::Main); the spawn block callees of the landed CQ_HobbeToothWhisper::Init (0x00D9D4F0):
//   operator new 0x00BFEA1A, CCharString 0x0099EBF0 / ~ 0x0099EAE0, operator+ 0x0099F570, CSpawnedFuncBase ctor
//   0x00CDD450, CScriptThing copy 0x004ABE90 / dtor 0x004AA840, AddSpawnedFunction 0x00CB7E50; CSpawnedFunc1 vtable 0x012F7EBC.
// Layout: retail CQ_AmbushTradersScript::AllBandits is at +0xA8 (begin +0xA8 / end +0xAC read; Ego_r.pdb says +0xBC with
//   wider containers above it), elements 12-byte CScriptThings.
// Shape: the nested GetHero call fetches the interface vtable once; the loop recomputes size() each pass.
// Naming wave 35: identity reg 00f02641 "AT_Phase1Guard" in 00f024c0; Alloc 00f038a0; vtable 012f7da4 slot 2; PDB ?Init@CAT_Phase1Guard@CQ_AmbushTradersScript@NScript@@; refs=1; was under-qualified NScript::CAT_Phase1Guard::Init (wave3/labels_alloc.tsv); PDB ?Init@CAT_Phase1Guard@CQ_AmbushTradersScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CAT_Phase1Guard@NScript@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (base CEntityScriptBase made polymorphic); NScript-level CAT_Phase1Guard nested into CQ_AmbushTradersScript); same bytes.
// Naming (NF464, queue nf458 line 0x00F08590): the script callback takes the retail CScriptThing by value (engine/CScriptThing.h, included here), as Ego_r.pdb + FableWin.pdb spell ?WatchForEnemyDeath@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z and the landed self
//   0x00F08590 defines; was the local CScriptThing view (UCScriptThingRuntime). Only the member-pointer parameter type changes: the functor
//   stays the row's local model and keeps its CScriptThing copy (Revisit marker above unchanged).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same retail CScriptThing view, using the native out-of-line copy constructor
//   for CSpawnedFunc1::Par1; the caller's by-value argument uses the inline copy above.
//   CSpawnedFuncBase: the retail model of engine/CSpawnedFuncBase.h (FABLE_RETAIL_SUSPENDABLE_PROCESS: : CSuspendableProcessMicrothread
//   : CASuspendableProcess : CBaseClassNonCopyable : CBaseClass, 0x34, vtable 0x012C2F9C; ctor 0x00CDD450, implicit dtor 0x00CDD4C0).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00f083a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Init@CAT_Phase1Guard@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_DEATH_WATCH_PASS32
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITCONTACT
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYMEMBER
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_AmbushTradersScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_AmbushTradersScript* pclass,
    void (NScript::CQ_AmbushTradersScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_AmbushTradersScript::CAT_Phase1Guard::Init()
{
    Game.EntitySetThingAsEnemyOfThing(Me, Game.GetHero());
    Game.EntitySetThingAsEnemyOfThing(Game.GetHero(), Me);
    for (unsigned int i = 0; i < ParentClass.AllBandits.size(); ++i) {
        if (ParentClass.AllBandits[i].IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            Game.EntitySetThingAsEnemyOfThing(Me, ParentClass.AllBandits[i]);
            Game.EntitySetThingAsEnemyOfThing(ParentClass.AllBandits[i], Me);
        }
    }
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForEnemyDeath"),
            0, &ParentClass, &CQ_AmbushTradersScript::WatchForEnemyDeath, Me), CCharString(""));
}
