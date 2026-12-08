// NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::Alloc(parent, data, me) -- entity-script factory: new CHTG_Executioner(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D731A0, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x28 = sizeof(CHTG_Executioner)), the out-of-line ctor 0x00D73220 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00D73220 defines ??0CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
// Model: engine/CQ_HangingTreeGoodScript.h, add-only opt-in FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS: Alloc defined in the class (NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581 nested
//   entity-script Allocs inline; AUTH30 R2 / nf88 form, the 0x00E5DD60 model). The anonymous-namespace helper only takes its address so the TU
//   emits the pick-any COMDAT (Fidelity: scaffolding, not retail).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS
#include "engine/CQ_HangingTreeGoodScript.h"
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CQ_HangingTreeGoodScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::Alloc; }
}