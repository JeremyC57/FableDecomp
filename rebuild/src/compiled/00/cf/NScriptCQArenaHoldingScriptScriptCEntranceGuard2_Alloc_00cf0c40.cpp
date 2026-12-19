// NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::Alloc(CQ_ArenaHoldingScriptScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "EntranceGuard2" binding: new CEntranceGuard2(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Inline-budget: call the CScriptThing copy from the entity factories and expand
// it at Guard +df. Use the shared scripted constructor and Orchard release.
// Farmer's scoped cold return retains the call to the complete movie cleanup.
// Flags: /O2 /Oy /W3
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Spellings unified: 00cdee00: ?Destroy_00cdee00@@YIXPAX@Z -> ?DeleteData@?$CCountedPointer@VCEntityScriptBase@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CF0C40, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_ArenaHoldingScriptScript::Main 0x00CF0790 (slot 2 of the script vtable 0x012C60A0, which the "Q_ArenaHoldingScript" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_ArenaHoldingScriptScript> record named "EntranceGuard2" (site 0x00CF0912).
//   Was landed as _global::Create_CVtable_012c6174 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x1C = sizeof(CEntranceGuard2), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CEntranceGuard2 0x012C6174.
// Layout: Ego_r.pdb CQ_ArenaHoldingScriptScript::CEntranceGuard2 (28 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
// Shape: the PDB ctor (parent, data, me) inlined: base and ParentClass in the init list, PMasterData assigned in the body;
//   STLport-free counted pointer ctor: Data first, the null test on the argument, the 12-byte {1, deleter, Data} block
//   read back from Data, three exits (block, failed new, null object).
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT

#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CScriptThing.h"
#undef FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
#include "engine/CEntityScriptBase.h"
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#include "engine/CScriptGameResourceObjectBase.h"
#define FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#undef FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"

#include "engine/fable_script_animation_defaults.h"
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE

#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_FANMARKER
#define FABLE_RETAIL_ARENA_FAN_MAIN_PASS33
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include <stdlib.h>
#define FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
#include "engine/CQ_ArenaHoldingScriptScript.h"
#include "engine/CQ_HobbeToothContestScript.h"
// Fidelity: scaffolding, not retail. The four registered factories are group members.
namespace {
typedef NScript::CQ_ArenaHoldingScriptScript Arena;
typedef NScript::CQ_HobbeToothContestScript Quest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *ArenaFactory)(Arena&, CScriptDataBase*, const CScriptThing&);
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *FarmerFactory)(Quest&, CScriptDataBase*, const CScriptThing&);
typedef CScriptBase* (FABLE_FASTCALL *QuestFactory)(CScriptDataBase*, CGameScriptInterfaceBase&);
ArenaFactory ReferenceEntranceGuard2() { return &Arena::CEntranceGuard2::Alloc; }
ArenaFactory ReferenceFanMarker() { return &Arena::CFanMarker::Alloc; }
QuestFactory QuestFactoryAddress() { return &Quest::Alloc; }
FarmerFactory FarmerFactoryAddress() { return &Quest::COrchardFarmFarmer::Alloc; }
}
