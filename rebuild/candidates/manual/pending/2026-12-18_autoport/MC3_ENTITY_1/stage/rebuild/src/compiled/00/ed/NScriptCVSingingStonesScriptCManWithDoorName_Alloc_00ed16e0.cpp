// NScript::CV_SingingStonesScript::CManWithDoorName::Alloc -- entity-script factory: new CManWithDoorName(parent, data, me) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CManWithDoorName@CV_SingingStonesScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED16E0, 145 bytes, static __fastcall (result ecx, parent edx, data and me on the stack, `ret 8`).
// Identity: Ego_r.pdb ?Alloc@CManWithDoorName@CV_SingingStonesScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z; bound by the landed CV_SingingStonesScript::Main 0x00ED10A0 ("ManWithDoorName" binding); in the full-link probe's 109 unresolved symbols.
// Shape: the family-pass Alloc (as the landed CFinalMaze::Alloc 0x00D62270): operator new 0x1C (sizeof CManWithDoorName), the PDB ctor
//   (FableWin.pdb ??0, no retail body: expanded here, defined inline below) storing CEntityScriptBase then vtable 0x012F2C98, ParentClass +0x14
//   and PMasterData +0x18; the 12-byte count block {1, CCountedPointer<CEntityScriptBase>::DeleteData 0x00CDEE00, object}.
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CV_SingingStonesScript.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_MANWITHDOORNAME_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CV_SingingStonesScript.h"
inline NScript::CV_SingingStonesScript::CManWithDoorName::CManWithDoorName(CV_SingingStonesScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CV_SingingStonesScript::CManWithDoorName::Alloc(CV_SingingStonesScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CManWithDoorName(parent, data, me));
}
