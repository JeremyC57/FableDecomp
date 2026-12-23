// CTCHeroCentre::`scalar deleting destructor'(unsigned int) -- slot 0 of vftable 0x0126AF94: ~CTCHeroCentre 0x0077EE70, then operator delete on request
// Leaf: ??_GCTCHeroCentre@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077EE50, 30 bytes.
// Implicit destructor (EXTRA_RULES 2026-12-19): Ego_r.pdb and FableWin.pdb flag ~CTCHeroCentre as compiler-generated, and retail stores no vftable of its own.
// Option S thin row (owner ruling 2026-11-24): the constructor 0x0077D470 stores the vftable and its unit emits this function with the
//   retail bytes and call targets; it is included below with no code of its own and compiled with that unit's catalog flags.
#include "../src/compiled/00/77/CTCHeroCentre_CTCHeroCentre_0077d470.cpp"
