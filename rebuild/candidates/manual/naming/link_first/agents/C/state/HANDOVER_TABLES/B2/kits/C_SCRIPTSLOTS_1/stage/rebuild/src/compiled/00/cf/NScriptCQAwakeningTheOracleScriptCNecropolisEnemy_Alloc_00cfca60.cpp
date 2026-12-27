// NScript::CQ_AwakeningTheOracleScript::CNecropolisEnemy::Alloc(CQ_AwakeningTheOracleScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "NecropolisEnemy" binding: new CNecropolisEnemy(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CNecropolisEnemy@CQ_AwakeningTheOracleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Spellings unified: 00cdee00: ?Destroy_00cdee00@@YIXPAX@Z -> ?DeleteData@?$CCountedPointer@VCEntityScriptBase@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CFCA60, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CNecropolisEnemy@CQ_AwakeningTheOracleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_AwakeningTheOracleScript::Main 0x00CFB080 (slot 2 of the script vtable 0x012C78B0, which the "Q_AwakeningTheOracle" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_AwakeningTheOracleScript> record named "NecropolisEnemy" (site 0x00CFB326).
//   Was landed as _global::Create_CVtable_012c7c94 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x1C = sizeof(CNecropolisEnemy), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CNecropolisEnemy 0x012C7C94.
// Layout: Ego_r.pdb CQ_AwakeningTheOracleScript::CNecropolisEnemy (28 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISENEMY
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISENEMY_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_AwakeningTheOracleScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_AwakeningTheOracleScript::CNecropolisEnemy::Alloc(CQ_AwakeningTheOracleScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CNecropolisEnemy(parent, data, me));
}
