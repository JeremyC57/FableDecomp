// NScript::CQ_SecretPassageScript::CSP_UndeadTrigger::Alloc(parent, data, me) -- entity-script factory: new CSP_UndeadTrigger(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DEF620, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x34 = sizeof(CSP_UndeadTrigger)), the out-of-line ctor 0x00DEF6A0 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00DEF6A0 defines ??0CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
// Model: engine/NScript_CQ_SecretPassageScript.h, add-only opt-in FABLE_RETAIL_CQ_SECRETPASSAGESCRIPT_UNDEADTRIGGER_ALLOC_INCLASS: Alloc defined in the class (NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581 nested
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
#define FABLE_RETAIL_CQ_SECRETPASSAGESCRIPT_UNDEADTRIGGER
#define FABLE_RETAIL_CQ_SECRETPASSAGESCRIPT_UNDEADTRIGGER_ALLOC_INCLASS
#include "engine/NScript_CQ_SecretPassageScript.h"
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CQ_SecretPassageScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CQ_SecretPassageScript::CSP_UndeadTrigger::Alloc; }
}