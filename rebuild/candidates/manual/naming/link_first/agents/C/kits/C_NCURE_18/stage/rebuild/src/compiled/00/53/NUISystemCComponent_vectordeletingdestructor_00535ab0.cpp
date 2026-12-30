// NUISystem::CComponent::`vector deleting destructor'(unsigned int) [thunk: this-=4] -- adjustor thunk: delete a UI component through its CObserver base subobject
// Leaf: ??_ECComponent@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00535ab0, 8 bytes: `sub ecx,4 ; jmp 0x00535C10` (??_ECComponent@NUISystem@@UAEPAXI@Z).
// Identity (two sources): slot 0 of the CComponent vtable for the CObserver base at +4 (vtable 0x01246064) is this thunk, and its jump target 0x00535C10 is
//   slot 0 of the primary CComponent vtable 0x0124608C (the deleting destructor); VC7.1 spells the adjustor{4} thunk ??_ECComponent@NUISystem@@W3AEPAXI@Z.
//   The catalog's "vfunc_0" was a placeholder.
// Unit: thin row of 0x005334A0: that file writes the class tables and with them this thunk (was: the same constructor written out here).
#include "../src/compiled/00/53/NUISystemCComponent_CComponent_005334a0.cpp"
