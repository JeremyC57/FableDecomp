// [thunk] NUISystem::CDraggableInto::`vector deleting destructor' `adjustor{24}'(unsigned int) -- secondary-vtable (+0x18) entry: this -= 0x18, jump to the deleting destructor 0x00559040
// Leaf: ??_ECDraggableInto@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559030, 8 bytes: `sub ecx,0x18 ; jmp 0x00559040'. Slot 0 of NUISystem::CDraggableInto's vtable 0x0124B2A8
//   (rtti-vtables.tsv; the catalog's "vfunc_0"). Compiler-generated adjustor thunk: the class's virtual destructor overrides the
//   destructor of the base whose vptr sits at +0x18, so that base's vtable gets a thunk that rebases `this' to the full object and
//   tail-jumps to NUISystem::CDraggableInto::`scalar deleting destructor' 0x00559040 (landed, slot 0 of the primary vtable 0x0124B2D4).
//   Thunks are not in the PDB name sets (no symbol records); the spelling is VC7.1's own: the vtable entry is the weak ??_E alias of the ??_G, so the thunk is ??_E...W<adj>AE and jumps to ??_E (resolved to ??_G 0x00559040; no delete[] of the class exists, so no vector form).
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00558EC0 ??0CDraggableInto@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCDraggableInto_CDraggableInto_00558ec0.cpp"
