// NUISystem::CFrontEndButton::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x0054E1C0
// Leaf: ??_ECFrontEndButton@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054E1B0, 8 bytes: `sub ecx,18h ; jmp 0x0054E1C0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CFrontEndButton's CActionParam vtable 0x01249528 at +0x18 (rtti-vtables.tsv, RTTI .?AVCFrontEndButton@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x0054E1C0 is slot 0 of the primary vtable 0x01249554, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// Callees: ??_GCFrontEndButton@NUISystem@@UAEPAXI@Z 0x0054E1C0 (bound as its ??_E alias).
// Header: engine/NUISystem_CFrontEndButton.h.
// Twin: 0x0054E1A0 is the other adjustor thunk of the same vtable set (same TU).
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x0054E0B0 ??0CFrontEndButton@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCFrontEndButton_CFrontEndButton_0054e0b0.cpp"
