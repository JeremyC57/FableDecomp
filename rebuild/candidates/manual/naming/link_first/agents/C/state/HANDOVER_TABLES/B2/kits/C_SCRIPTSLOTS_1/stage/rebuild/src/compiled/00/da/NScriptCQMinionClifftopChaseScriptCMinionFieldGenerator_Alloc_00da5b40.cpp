// NScript::CQ_MinionClifftopChaseScript::CMinionFieldGenerator::Alloc(CQ_MinionClifftopChaseScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "MinionFieldGenerator" binding: new CMinionFieldGenerator(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA5B40, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_MinionClifftopChaseScript::Main 0x00DA34B0 (slot 2 of the script vtable 0x012D7158, which the "Q_MinionClifftopChase" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_MinionClifftopChaseScript> record named "MinionFieldGenerator" (site 0x00DA3891).
//   Was landed as _global::Create_CVtable_012d7564 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x20 = sizeof(CMinionFieldGenerator), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CMinionFieldGenerator 0x012D7564.
// Layout: Ego_r.pdb CQ_MinionClifftopChaseScript::CMinionFieldGenerator (32 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, DoneIntro +0x1C.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_MinionClifftopChaseScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_MinionClifftopChaseScript::CMinionFieldGenerator::Alloc(CQ_MinionClifftopChaseScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CMinionFieldGenerator(parent, data, me));
}
