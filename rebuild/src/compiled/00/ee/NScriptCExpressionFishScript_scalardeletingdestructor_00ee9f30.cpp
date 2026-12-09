// NScript::CExpression_FishScript::`scalar deleting destructor'(unsigned int flags) -- the destructor (expanded), then free the object when bit 0 is set
// Leaf: ??_GCExpression_FishScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE9F30, 30 bytes, thiscall, `ret 4`; calls 00cbd510=CScriptBase::~CScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Identity (naming wave 35, family sdd): CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00ee9f00 at 00cd9b7c with name "Expression_Fish"; Alloc news + stores script vtable 012f54e4; PDB ?Alloc@CExpression_FishScript@NScript@@SIPAVCScriptBase@@; script vtable slot 0 (slot 1 pushes "Main" 0x012C2F94); PDB sdd; refs=1; was CVtable_012f54e4::`scalar deleting destructor'.
//   ??_GCExpression_FishScript@NScript@@UAEPAXI@Z (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv); PDB: FableWin.pdb ??_GCExpression_FishScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CExpression_FishScript@NScript@@UAE@XZ.
//   Was:  (catalog stand-in CVtable_012f54e4, Leaf `vector_deleting_destructor').
// Shape: the deleting destructor is emitted with the vtable, i.e. in the TU that constructs the object (wave 33 ctor): the class model and
//   the PDB constructor ??0CExpression_FishScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z of the landed row 0x00EE94A0 (rebuild/src/compiled/00/ee/NScriptCExpressionFishScript_CExpression_FishScript_00ee94a0.cpp), its own source unchanged; its user-declared destructor dropped (retail expands the destructor into the ??_G). The constructor body is not part of this graded body.
// Re-port (agent BEH68, run uCT; BEH67 DEBT, the uDC 0x00EE9480 form): was a copy of the class with its own strong out-of-line constructor (an
//   LNK2005 pair with 0x00EE94A0). Now a thin row: VC7.1 emits ??_G as a pick-any COMDAT beside the vtable in a TU whose code stores the vptr, here the
//   (was) the constructor row (its pick-any emitter), included below with no code of its own; now the Alloc TU (below).
// Re-port (agent BEH70, run scaff; BEH68 DEBT, PRIORITY beh69): a thin row of the Alloc 0x00EE9F00 TU, no scaffolding. That TU's own
//   code (new + the in-class constructor, inlined) makes VC7.1 emit the class's scalar deleting destructor as a pick-any COMDAT beside the vtable, the copy
//   retail kept here (pk of the Alloc object: EQ at this address). Option S (GOTCHAS 2026-11-24): link and census sets take one object per TU.
#include "../src/compiled/00/ee/NScriptCExpressionFishScript_Alloc_00ee9f00.cpp"
