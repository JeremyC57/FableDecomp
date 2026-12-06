// NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::Alloc(parent, data, me) -- entity-script factory: new CEndGameBarrier(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDFE30, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x34 = sizeof(CEndGameBarrier)), the out-of-line ctor 0x00CDFEB0 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object); the BEH3 b3 shape.
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00CDFEB0 defines ??0CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (FableWin.pdb only: one PDB, used as proven).
// Model: engine/CPersonalScript_GlobalThingsScript.h, add-only opt-in FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_ALLOC_INCLASS: Alloc defined in the class with the ctor declared
//   (coordinator ruling, NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581 nested entity-script Allocs inline; AUTH30 R2 / nf88 form). The
//   anonymous-namespace helper only takes its address so the TU emits the pick-any COMDAT (Fidelity: scaffolding, not retail).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_ALLOC_INCLASS
#include "engine/CPersonalScript_GlobalThingsScript.h"
FABLE_STATIC_ASSERT(sizeof(NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier) == 0x34);   // retail `push 0x34` before operator new
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::Alloc; }
}