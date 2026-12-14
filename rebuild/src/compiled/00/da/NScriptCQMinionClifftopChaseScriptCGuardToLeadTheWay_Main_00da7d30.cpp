// NScript::CQ_MinionClifftopChaseScript::CGuardToLeadTheWay::Main() -- the minion clifftop-chase guard who leads the hero: register a thing-alive filter, attach Me to the active quest, wait for the nearest minion attacker to appear and fight it (healing 100 each time Me is hit) until it dies, take scripted control, say the "lead the way" hint once, release control, follow the hero, show Me's health bar, spawn the quest's GuardChatter thread on Me, wait for the mission to end and remove Me
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA7D30, 1472 bytes, plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / default ctor 0x006E7B40 / dtor 0x004AA840 (inline copies in the first loop) /
//   operator= 0x008AB980 (inline in the first loop), ~CBaseClass 0x0099A2E0, operator new 0x00BFEA1A / delete 0x00BFE9BC, RegisterFilter
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380, scripted-thing handle IsValid
//   0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0, CCharString 0x0099EBF0 / 0x0099EAE0, operator+ 0x0099F690 (const char*,
//   CCharString) / 0x0099F600 (CCharString, const char*) / 0x0099F570 (CCharString, CCharString), CSpawnedFuncBase ctor
//   0x00CDD450, CScriptBase::Add 0x00CB7E50; GameCalls slots 7, 8, 70, 77, 108, 229, 265, 321, 325, 364-366, 376, 451, 465,
//   480, 655; CScriptThing slots 3 GetDataString, 21 MsgIsHitBy, 75 IsAlive, 76 IsDead.
// Layout: Ego_r.pdb CGuardToLeadTheWay (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CQ_MinionClifftopChaseScript, retail = PDB - 0x14: MissionFailed +0x49, MissionSucceeded +0x4a, PointedToPrisonPath +0x4e),
//   PMasterData +0x18, HealthBarID +0x1c. Spawned function as the landed CUndeadRisingZombieAttackerBoss::Main 0x00E0E2E0.
// Shape: ~CScriptThing and operator= are plain inline bodies (expanded in the attacker-search loop); inline_depth(0) on the hint
//   line sends the later temporaries and every exit out of line; the __forceinline CSpawnedFunc1 constructor is defined under
//   inline_depth(0) so it still expands while its by-value CScriptThing is destroyed out of line.
// Naming wave 35: identity reg 00da3b73 "GuardToLeadTheWay" in 00da34b0; Alloc 00da6560; vtable 012d7654 slot 1; PDB ?Main@CGuardToLeadTheWay@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGuardToLeadTheWay::Main (wave3/labels_alloc.tsv); PDB ?Main@CGuardToLeadTheWay@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGuardToLeadTheWay@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_MinionClifftopChaseScript moved into NScript); same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The filter's destructor is inlined into Main, but the CScriptThing member it destroys stays an out-of-line call (0x004AA840).
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
//   The constructor expands in Main, but the by-value CScriptThing it destroys stays an out-of-line call (0x004AA840).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00da7d30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Main@CGuardToLeadTheWay@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#include "engine/EScriptAIPriority.h"
#define FABLE_RETAIL_MINION_LEAD_GUARD_PASS33
#define FABLE_RETAIL_MINION_LEAD_MAIN_PASS33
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
#define FABLE_RETAIL_CCOUNTEDPOINTER_EXPAND_ASSIGN_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CCountedPointer.h"
#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CSpawnedFunc1.h"
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    PImp = other.PImp;
    return *this;
}

inline bool CScriptThing::IsAlive() const
{
    return !PImp.IsNull() && PImp->IsAlive();
}
inline bool CScriptThing::IsDead() const { return !IsAlive(); }

inline CScriptThing::~CScriptThing() { }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CQ_MinionClifftopChaseScript.h"
#undef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29

namespace {
// Fidelity: scaffolding, not retail. The original factory at 00DA6560.
typedef NScript::CQ_MinionClifftopChaseScript Parent;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Parent&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceGuard() { return &Parent::CGuardToLeadTheWay::Alloc; }
}
