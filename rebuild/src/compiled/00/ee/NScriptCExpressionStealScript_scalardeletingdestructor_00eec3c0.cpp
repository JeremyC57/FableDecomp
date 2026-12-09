// NScript::CExpression_StealScript::`scalar deleting destructor'(unsigned int flags) -- the destructor (expanded), then free the object when bit 0 is set
// Leaf: ??_GCExpression_StealScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC3C0, 30 bytes, thiscall, `ret 4`; calls 00cbd510=CScriptBase::~CScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Identity (naming wave 35, family sdd): CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eec390 at 00cd9f12 with name "Expression_Steal"; Alloc news + stores script vtable 012f5700; PDB ?Alloc@CExpression_StealScript@NScript@@SIPAVCScriptBase@@; script vtable slot 0 (slot 1 pushes "Main" 0x012C2F94); PDB sdd; refs=1; was CVtable_012f5700::`scalar deleting destructor'.
//   ??_GCExpression_StealScript@NScript@@UAEPAXI@Z (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv); PDB: FableWin.pdb ??_GCExpression_StealScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CExpression_StealScript@NScript@@UAE@XZ.
//   Was:  (catalog stand-in CVtable_012f5700, Leaf `vector_deleting_destructor').
// Shape: the deleting destructor is emitted with the vtable, i.e. in the TU that constructs the object (wave 33 ctor): the class model and
//   the PDB constructor ??0CExpression_StealScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z of the landed row 0x00EEBDC0 (rebuild/src/compiled/00/ee/NScriptCExpressionStealScript_CExpression_StealScript_00eebdc0.cpp), its own source unchanged; its user-declared destructor dropped (retail expands the destructor into the ??_G). The constructor body is not part of this graded body.
// Re-port (agent DEF63, run steal; PRIORITY beh71 nb1, the BEH70 run scaff form): a thin row of the Alloc 0x00EEC390 TU. That TU's own code
//   (new + the in-class constructor of engine/CExpression_StealScript.h's NOMASTERBASE opt-in, inlined) makes VC7.1 emit the class's scalar deleting destructor as a
//   pick-any COMDAT beside the vtable, the copy retail kept here (pk of the Alloc object: EQ at this address). The row's own class copy (and, in the
//   constructor row, its user-declared virtual destructor, which neither PDB has: Ego_r / FableWin mark ~CExpression_StealScript compiler-generated)
//   goes. Option S (GOTCHAS 2026-11-24): link and census sets take one object per TU.
#include "../src/compiled/00/ee/NScriptCExpressionStealScript_Alloc_00eec390.cpp"
