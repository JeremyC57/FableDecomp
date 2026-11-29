// NScript::CQ_BanditCampScript::CGate1GuardOuter::Alloc(CQ_BanditCampScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "Gate1GuardOuter" binding: new CGate1GuardOuter(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CGate1GuardOuter@CQ_BanditCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D014C0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CGate1GuardOuter@CQ_BanditCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_BanditCampScript::Main 0x00D00AF0 (slot 2 of the script vtable 0x012C8300, which the "Q_BanditCamp" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_BanditCampScript> record named "Gate1GuardOuter" (site 0x00D00B3C).
//   Was landed as _global::Create_CVtable_012c8604 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x20 = sizeof(CGate1GuardOuter), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CGate1GuardOuter 0x012C8604.
// Layout: Ego_r.pdb CQ_BanditCampScript::CGate1GuardOuter (32 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, AIState +0x1C.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
// Shape: the PDB ctor (parent, data, me) inlined: base and ParentClass in the init list, PMasterData assigned in the body;
//   STLport-free counted pointer ctor: Data first, the null test on the argument, the 12-byte {1, deleter, Data} block
//   read back from Data, three exits (block, failed new, null object).
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00D014C0; EXTRA_RULES 2026-11-27 R2): Alloc and the ctor are the shared in-class bodies of
//   engine/CQ_BanditCampScript.h (opt-in FABLE_RETAIL_BANDIT_GATE_ONE_FACTORY_PASS31, the body Codex pass 31 row 0x00D01630 includes), so this object emits Alloc as a pick-any COMDAT like every
//   includer, not a strong copy (the local CQ_BanditCampScript model is gone). The opt-in set is the one 0x00D01630 compiles Alloc under, without its Main body.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0) { } else for
#endif
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
extern CDefPointer<const CScriptDef> pGlobalScriptDef;                  // 0x0143E90C
#include "engine/TRetVoid.h"


#define FABLE_RETAIL_BANDIT_GATE_ONE_FACTORY_PASS31
#include "engine/CQ_BanditCampScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf88): takes the address of the header's inline Alloc so this object emits it as a pick-any
//   COMDAT. Internal to this TU (hashed name), never called.
typedef NScript::CQ_BanditCampScript TQuestScript;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL* TEntityFactory)(TQuestScript&, CScriptDataBase*, const CScriptThing&);
TEntityFactory ReferenceEntityFactory() { return &TQuestScript::CGate1GuardOuter::Alloc; }
}
