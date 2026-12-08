// NScript::CV_FisticuffsClubScript::CFisticuffsMember::Alloc(parent, data, me) -- entity-script factory: new CFisticuffsMember(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CFisticuffsMember@CV_FisticuffsClubScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E838A0, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x30 = sizeof(CFisticuffsMember)), the out-of-line ctor 0x00E83920 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CFisticuffsMember@CV_FisticuffsClubScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00E83920 defines ??0CFisticuffsMember@CV_FisticuffsClubScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
// Model: engine/CV_FisticuffsClubScript.h, add-only opt-in FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_ALLOC_INCLASS: Alloc defined in the class (NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581 nested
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
#include "engine/CTimer.h"
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_ALLOC_INCLASS
#include "engine/CV_FisticuffsClubScript.h"
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CV_FisticuffsClubScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CV_FisticuffsClubScript::CFisticuffsMember::Alloc; }
}