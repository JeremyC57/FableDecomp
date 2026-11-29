// NScript::CQ_BreakSiegeScript::CBanditSiegeLeader::Alloc(CQ_BreakSiegeScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "BanditSiegeLeader" binding: new CBanditSiegeLeader(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CBanditSiegeLeader@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D1DCC0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CBanditSiegeLeader@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_BreakSiegeScript::Main 0x00D1D100 (slot 2 of the script vtable 0x012CAB18, which the "Q_BreakSiege" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_BreakSiegeScript> record named "BanditSiegeLeader" (site 0x00D1D365).
//   Was landed as _global::Create_CVtable_012caee4 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x20 = sizeof(CBanditSiegeLeader), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CBanditSiegeLeader 0x012CAEE4.
// Layout: Ego_r.pdb CQ_BreakSiegeScript::CBanditSiegeLeader (32 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, CloseToHero +0x1C, HeroAttacked +0x1D.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
// Shape: the PDB ctor (parent, data, me) inlined: base and ParentClass in the init list, PMasterData assigned in the body;
//   STLport-free counted pointer ctor: Data first, the null test on the argument, the 12-byte {1, deleter, Data} block
//   read back from Data, three exits (block, failed new, null object).
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00D1DCC0; EXTRA_RULES 2026-11-27 R2): Alloc and the ctor are the shared in-class bodies of
//   engine/CQ_BreakSiegeScript.h (opt-in FABLE_RETAIL_SIEGE_LEADER_FACTORY_PASS31 (new HP1 opt-in: the factory half of FABLE_RETAIL_SIEGE_LEADER_MAIN_PASS31; FABLE_RETAIL_SIEGE_LEADER_DECLS_PASS31 keeps the Init / OnPredicateFail slots), the body Codex pass 31 row 0x00D21B40 includes), so this object emits Alloc as a pick-any COMDAT like every
//   includer, not a strong copy (the local CQ_BreakSiegeScript model is gone). The opt-in set is the one 0x00D21B40 compiles Alloc under, without its Main body.
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRGBCOLOUR

#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0) { } else for
#endif
#include "fable_string.h"
#define FABLE_RETAIL_SIEGE_RESOURCE_SPECIALIZATIONS_PASS31
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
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
#include "engine/CSpawnedFunc2.h"
#include "engine/TRetVoid.h"


#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/fable_script_cutscene.h"

#define FABLE_RETAIL_BREAK_SIEGE_ORIGINAL_CTOR_PASS31
#define FABLE_RETAIL_SIEGE_LEADER_FACTORY_PASS31
#define FABLE_RETAIL_SIEGE_LEADER_DECLS_PASS31
#include "engine/CQ_BreakSiegeScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf88): takes the address of the header's inline Alloc so this object emits it as a pick-any
//   COMDAT. Internal to this TU (hashed name), never called.
typedef NScript::CQ_BreakSiegeScript TQuestScript;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL* TEntityFactory)(TQuestScript&, CScriptDataBase*, const CScriptThing&);
TEntityFactory ReferenceEntityFactory() { return &TQuestScript::CBanditSiegeLeader::Alloc; }
}
