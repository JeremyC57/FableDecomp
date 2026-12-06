// NScript::CQ_MinionCampScript::CBriarRose::Alloc(parent, data, me) -- entity-script factory: new CBriarRose(parent, data, me) handed to a fresh
//   CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CBriarRose@CQ_MinionCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9E8B0, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack),
//   `ret 8`: operator new 0x00BFEA1A (0x50 = sizeof(CBriarRose)), the out-of-line ctor 0x00D9E930 (parent, data, me), then the CCountedPointer
//   count block (new 0x0C: {1, DeleteData 0x00CDEE00, Data}), three exits (block, failed block new, null object).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CBriarRose@CQ_MinionCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00D9E930 defines ??0CBriarRose@CQ_MinionCampScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (Ego_r.pdb + FableWin.pdb).
// Model: engine/CQ_MinionCampScript.h, add-only opt-in FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CBRIARROSE_ALLOC_INCLASS: Alloc defined in the class (coordinator ruling, NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581
//   nested entity-script Allocs inline; AUTH30 R2 / nf88 form, agent BEH4 redo of BEH3 b3). The anonymous-namespace helper only takes its address so
//   the TU emits the pick-any COMDAT (Fidelity: scaffolding, not retail).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CBRIARROSE_CTOR
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CBRIARROSE_ALLOC_INCLASS
#include "engine/CQ_MinionCampScript.h"
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CQ_MinionCampScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CQ_MinionCampScript::CBriarRose::Alloc; }
}