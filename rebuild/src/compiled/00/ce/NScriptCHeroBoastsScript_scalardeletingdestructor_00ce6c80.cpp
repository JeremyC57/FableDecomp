// NScript::CHeroBoastsScript::`scalar deleting destructor'(unsigned int flags) -- the destructor (expanded), then free the object when bit 0 is set
// Leaf: ??_GCHeroBoastsScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE6C80, 40 bytes, thiscall, `ret 4`; calls 0099eae0=CCharString::~CCharString ; 00cbd510=CScriptBase::~CScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Identity (naming wave 35, family sdd): CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00ce6c40 at 00cd53df with name "HeroBoasts"; Alloc news + stores script vtable 012c3688; PDB ?Alloc@CHeroBoastsScript@NScript@@SIPAVCScriptBase@@; script vtable slot 0 (slot 1 pushes "Main" 0x012C2F94); PDB sdd; refs=1; was CVtable_012c3688::`scalar deleting destructor'.
//   ??_GCHeroBoastsScript@NScript@@UAEPAXI@Z (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv); PDB: Ego_r.pdb / FableWin.pdb ??_ECHeroBoastsScript@NScript@@UAEPAXI@Z; FableWin.pdb ??1CHeroBoastsScript@NScript@@UAE@XZ.
//   Was:  (catalog stand-in CVtable_012c3688, Leaf `scalar_deleting_destructor').
// Option S thin row (owner ruling 2026-11-24) of 0x00CE1A00: the PDB puts the functions of NScript::CHeroBoastsScript (heroboasts.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/ce/NScriptCHeroBoastsScript_CHeroBoastsScript_00ce1a00.cpp"
