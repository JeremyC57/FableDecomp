// NScript::CQ_HangingTreeGoodScript::CHTG_Audience::Alloc(parent, data, me) -- entity-script factory: new CHTG_Audience(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D720E0, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x40 = sizeof(CHTG_Audience)), the out-of-line ctor 0x00D72160 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object).
// Identity: Ego_r.pdb 0x00D8FAB0 + FableWin.pdb 0x037926D0
//   ?Alloc@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
//   (bound by the landed CQ_HangingTreeGoodScript::Main 0x00D6F4B0, record "HTG_Audience"). Ctor: run p0d72160's
//   ??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (0x00D72160).
// Model: engine/CQ_HangingTreeGoodScript.h, add-only opt-in FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS (run p0d72160): Alloc defined in the
//   class (NESTED_ALLOC_FORM.md; the sibling 0x00D731A0 CHTG_Executioner::Alloc form). The anonymous-namespace helper only takes its address so the TU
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
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS
#include "engine/CQ_HangingTreeGoodScript.h"
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CQ_HangingTreeGoodScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CQ_HangingTreeGoodScript::CHTG_Audience::Alloc; }
}