// NScript::CQ_MinionCampScript::CMC_SpawnPoint::Alloc(CQ_MinionCampScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "MC_SpawnPoint" binding: new CMC_SpawnPoint(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CMC_SpawnPoint@CQ_MinionCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9ED50, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CMC_SpawnPoint@CQ_MinionCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_MinionCampScript::Main 0x00D9E5E0 (slot 2 of the script vtable 0x012D6C60, which the "Q_MinionCamp" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_MinionCampScript> record named "MC_SpawnPoint" (site 0x00D9E720).
//   Was landed as _global::Create_CVtable_012d6d44 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x20 = sizeof(CMC_SpawnPoint), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CMC_SpawnPoint 0x012D6D44.
// Layout: Ego_r.pdb CQ_MinionCampScript::CMC_SpawnPoint (32 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, DoneIntroMinion +0x1C.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_MinionCampScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_MinionCampScript::CMC_SpawnPoint::Alloc(CQ_MinionCampScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CMC_SpawnPoint(parent, data, me));
}
