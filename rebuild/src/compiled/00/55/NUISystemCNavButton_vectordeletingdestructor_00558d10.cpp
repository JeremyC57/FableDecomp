// NUISystem::CNavButton::`vector deleting destructor'(unsigned int) `adjustor{4}' -- the CObserver sub-object's (+4) vftable entry: this -= 4, then the deleting destructor 0x00558D30
// Leaf: ??_ECNavButton@NUISystem@@W3AEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00558D10, 8 bytes `sub ecx,4 ; jmp 0x00558D30` (+ int3 padding). Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CNavButton's CObserver vftable 0x0124B024 at +4 (rtti-vtables.tsv, RTTI .?AVCNavButton@NUISystem@@), and
//   its jump target 0x00558D30 is slot 0 of the primary vftable 0x0124B04C, the class's ??_G (FableWin.pdb ??_ECNavButton@NUISystem@@UAEPAXI@Z);
//   VC7.1 spells the slot-0 thunk ??_E with the adjustor (W3 = 4), as the landed CIconText pair 0x00543B30 / 0x00543B40.
// TU (Option S thin row): VC7.1 emits the thunk beside the vftables, in the translation unit that stores the vptr, the constructor
//   CNavButton(long) 0x00558B90, included below with no code of its own.
// Callees: ??_ECNavButton@NUISystem@@UAEPAXI@Z (the ??_G alias, bound to 0x00558D30).
#include "../src/compiled/00/55/NUISystemCNavButton_CNavButton_00558b90.cpp"
