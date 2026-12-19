// NScript::CV_LostTraderScript::CLostTraderBrother::Alloc -- entity-script factory: new CLostTraderBrother(parent, data, me) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CLostTraderBrother@CV_LostTraderScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA4FF0, 145 bytes, static __fastcall (result ecx, parent edx, data and me on the stack, `ret 8`).
// Identity: Ego_r.pdb ?Alloc@CLostTraderBrother@CV_LostTraderScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z; bound by the landed CV_LostTraderScript::Main ("LostTraderBrother" binding); in the full-link probe's 109 unresolved symbols.
// Shape: the family-pass Alloc (as the landed CFinalMaze::Alloc 0x00D62270): operator new 0x2C (sizeof CLostTraderBrother), the PDB ctor
//   (FableWin.pdb ??0, no retail body: expanded here, defined inline below) storing CEntityScriptBase then vtable 0x012EE034, ParentClass +0x14
//   and PMasterData +0x18; the 12-byte count block {1, CCountedPointer<CEntityScriptBase>::DeleteData 0x00CDEE00, object}.
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CV_LostTraderScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_LOSTTRADERSCRIPT_BROTHER_ENTITY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_LostTraderScript.h"
inline NScript::CV_LostTraderScript::CLostTraderBrother::CLostTraderBrother(CV_LostTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CV_LostTraderScript::CLostTraderBrother::Alloc(CV_LostTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CLostTraderBrother(parent, data, me));
}
