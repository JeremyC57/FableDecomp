// NScript::CGlobal_GiveHeroItemsFromRewardChestScript::`scalar deleting destructor'(unsigned int flags) -- the destructor (expanded), then free the object when bit 0 is set
// Leaf: ??_GCGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC780, 30 bytes, thiscall, `ret 4`; calls 00cbd510=CScriptBase::~CScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Identity (naming wave 35, family sdd): CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eec750 at 00cda0dd with name "Global_GiveHeroItemsFromRewardChest"; Alloc news + stores script vtable 012f5730; PDB ?Alloc@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@SIPAVCScriptBase@@; script vtable slot 0 (slot 1 pushes "Main" 0x012C2F94); PDB sdd; refs=1; was CVtable_012f5730::`scalar deleting destructor'.
//   ??_GCGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAEPAXI@Z (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv); PDB: FableWin.pdb ??_ECGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAE@XZ.
//   Was:  (catalog stand-in CVtable_012f5730, Leaf `vector_deleting_destructor').
// Shape: the deleting destructor is emitted with the vtable, i.e. in the TU that constructs the object (wave 33 ctor): the class model and
//   the PDB constructor ??0CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z of the landed row 0x00EEC3E0 (rebuild/src/compiled/00/ee/NScriptCGlobalGiveHeroItemsFromRewardChestScript_CGlobal_GiveHeroItemsFromRewardChestScript_00eec3e0.cpp), its own source unchanged; its user-declared destructor dropped (retail expands the destructor into the ??_G). The constructor body is not part of this graded body.
// Re-port (agent DEF63, run givechest; PRIORITY beh71 nb1, the BEH70 run scaff form): a thin row of the Alloc 0x00EEC750 TU. That TU's own code
//   (new + the in-class constructor of the NEW engine/CGlobal_GiveHeroItemsFromRewardChestScript.h, inlined) makes VC7.1 emit the class's scalar deleting destructor as a pick-any COMDAT
//   beside the vtable, the copy retail kept here (pk of the Alloc object: EQ at this address). The row's own class copy with its strong
//   constructor (an LNK2005 pair with the Alloc row)
//   goes. Option S (GOTCHAS 2026-11-24): link and census sets take one object per TU.
#include "../src/compiled/00/ee/NScriptCGlobalGiveHeroItemsFromRewardChestScript_Alloc_00eec750.cpp"
