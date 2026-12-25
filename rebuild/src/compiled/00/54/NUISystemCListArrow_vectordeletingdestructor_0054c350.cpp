// NUISystem::CListArrow::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x0054C360
// Leaf: ??_ECListArrow@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054C350, 8 bytes: `sub ecx,18h ; jmp 0x0054C360`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CListArrow's CActionParam vtable 0x01248F64 at +0x18 (rtti-vtables.tsv, RTTI .?AVCListArrow@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x0054C360 is slot 0 of the primary vtable 0x01248F94, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// Callees: ??_GCListArrow@NUISystem@@UAEPAXI@Z 0x0054C360 (bound as its ??_E alias).
// Header: engine/NUISystem_CListArrow.h.
// Twin: 0x0054C340 is the other adjustor thunk of the same vtable set (same TU).
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x0054C1D0 ??0CListArrow@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCListArrow_CListArrow_0054c1d0.cpp"
