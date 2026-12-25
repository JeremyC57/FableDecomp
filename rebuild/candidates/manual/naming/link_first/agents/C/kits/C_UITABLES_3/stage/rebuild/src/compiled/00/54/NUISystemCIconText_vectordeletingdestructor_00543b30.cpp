// NUISystem::CIconText::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CObserver-subobject (+4) vtable entry: this -= 4, jump to the deleting destructor 0x00543C70
// Leaf: ??_ECIconText@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543B30, 8 bytes: `sub ecx,4 ; jmp 0x00543C70`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CIconText's CObserver vtable 0x012470A8 at +4 (rtti-vtables.tsv, RTTI .?AVCIconText@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x00543C70 is slot 0 of the primary vtable 0x012470CC, the class's ??_G (it calls
//   ~CIconText 0x005424B0; FableWin.pdb ??_ECIconText@NUISystem@@UAEPAXI@Z). VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G
//   when the TU has no array new) and spells the thunk with the adjustor (W3 = 4); objdump -t of this object shows the leaf.
// Callees: ??_GCIconText@NUISystem@@UAEPAXI@Z 0x00543C70 (bound as its ??_E alias).
// Twin: 0x00543B40 is the +0x18 (CActionParam) adjustor thunk of the same vtable set.
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00542330 ??0CIconText@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/CIconText_CIconText_00542330.cpp"
