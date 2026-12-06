// NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::Alloc(parent, data, me) -- entity-script factory: new
//   CSecretPassageSkeleton(parent, data, me) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DC3D70, 116 bytes, static __fastcall (hidden result ecx, parent edx, data and me on the stack), `ret 8`:
//   operator new 0x00BFEA1A (0x34 = sizeof(CSecretPassageSkeleton)), the out-of-line ctor 0x00DC3DF0 (parent, data, me), then the CCountedPointer
//   count block; the BEH3 b3 / BEH4 b2 shape.
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Ctor: the landed row 0x00DC3DF0 defines ??0CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (FableWin.pdb only: one PDB, used as proven).
// Model: engine/CQ_OpeningGraveyardSecretPassageScript.h (default branch), add-only opt-in FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CSECRETPASSAGESKELETON_ALLOC_INCLASS:
//   Alloc defined in the class, the ctor declared by _CTORS (coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks all 581 nested
//   entity-script Allocs inline; AUTH30 R2 / nf88 form). Not the _FACTORY_PASS31 branch: its inline "Inferred" ctor is not retail's out-of-line
//   0x00DC3DF0. The anonymous-namespace helper only takes its address so the TU emits the pick-any COMDAT (Fidelity: scaffolding, not retail).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
#define FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CSECRETPASSAGESKELETON_ALLOC_INCLASS
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton) == 0x34);   // retail `push 0x34` before operator new
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn)(NScript::CQ_OpeningGraveyardSecretPassageScript&, CScriptDataBase*, const CScriptThing&);
AllocFn GetAlloc() { return &NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::Alloc; }
}