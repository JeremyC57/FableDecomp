// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::Alloc(parent, data, me) -- entity-script factory: new CMurderTwistSheriff(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EAED10, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x38 = sizeof(CMurderTwistSheriff)), the out-of-line ctor 0x00EAED90 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object); the BEH3 b3 shape.
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00EAED90 defines ??0CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (FableWin.pdb only: one PDB, used as proven).
// Model: engine/CV_MurderTwistFinalScript.h, add-only opt-in FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTSHERIFF_ALLOC_INCLASS: Alloc defined in the class with the ctor declared
//   (coordinator ruling, NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581 nested entity-script Allocs inline; AUTH30 R2 / nf88 form). The
//   anonymous-namespace helper only takes its address so the TU emits the pick-any COMDAT (Fidelity: scaffolding, not retail).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTSHERIFF_ALLOC_INCLASS
#include "engine/CV_MurderTwistFinalScript.h"
FABLE_STATIC_ASSERT(sizeof(NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff) == 0x38);   // retail `push 0x38` before operator new
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CV_MurderTwistFinalScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::Alloc; }
}