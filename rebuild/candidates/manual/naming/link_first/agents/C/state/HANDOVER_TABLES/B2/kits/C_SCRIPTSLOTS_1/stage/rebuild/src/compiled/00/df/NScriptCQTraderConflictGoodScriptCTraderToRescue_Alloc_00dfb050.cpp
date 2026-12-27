// NScript::CQ_TraderConflictGoodScript::CTraderToRescue::Alloc(CQ_TraderConflictGoodScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "TraderToRescue" binding: new CTraderToRescue(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CTraderToRescue@CQ_TraderConflictGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DFB050, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CTraderToRescue@CQ_TraderConflictGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_TraderConflictGoodScript::Main 0x00DFA450 (slot 2 of the script vtable 0x012DEAC8, which the "Q_TraderConflictGood" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_TraderConflictGoodScript> record named "TraderToRescue" (site 0x00DFA49F).
//   Was landed as _global::Create_CVtable_012dec68 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x20 = sizeof(CTraderToRescue), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CTraderToRescue 0x012DEC68.
// Layout: Ego_r.pdb CQ_TraderConflictGoodScript::CTraderToRescue (32 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, BarIndex +0x1C.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_TRADERTORESCUE
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_TRADERTORESCUE_CTOR
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_CTRADERTORESCUE_VIRTUALS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TraderConflictGoodScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_TraderConflictGoodScript::CTraderToRescue::Alloc(CQ_TraderConflictGoodScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CTraderToRescue(parent, data, me));
}
