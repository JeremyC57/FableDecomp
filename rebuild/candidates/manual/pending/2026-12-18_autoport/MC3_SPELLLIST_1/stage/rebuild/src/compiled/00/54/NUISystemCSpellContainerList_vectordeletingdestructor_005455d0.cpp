// NUISystem::CSpellContainerList::`vector deleting destructor'(unsigned int) `adjustor{4}' -- the CObserver sub-object's (+4) vftable entry: this -= 4, then the deleting destructor 0x005455F0
// Leaf: ??_ECSpellContainerList@NUISystem@@W3AEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005455D0, 8 bytes `sub ecx,4 ; jmp 0x005455F0` (+ int3 padding). Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CSpellContainerList's CObserver vftable 0x012475A0 at +4 (rtti-vtables.tsv, RTTI
//   .?AVCSpellContainerList@NUISystem@@), and its jump target 0x005455F0 is slot 0 of the primary vftable 0x012475C4, the class's ??_G;
//   VC7.1 spells the slot-0 thunk ??_E with the adjustor (W3 = 4), as the landed CIconText pair 0x00543B30 / 0x00543B40.
// TU (Option S thin row): emitted beside the vftables in the constructor's translation unit, 0x00544B70, included below with no code of its own.
// Callees: ??_ECSpellContainerList@NUISystem@@UAEPAXI@Z (the ??_G alias, bound to 0x005455F0).
#include "../src/compiled/00/54/NUISystemCSpellContainerList_CSpellContainerList_00544b70.cpp"
