// NUISystem::CSwappingStateComponent::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CObserver-subobject (+4) vtable entry: this -= 4, jump to the deleting destructor 0x00547AB0
// Leaf: ??_ECSwappingStateComponent@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00547980, 8 bytes: `sub ecx,4 ; jmp 0x00547AB0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CSwappingStateComponent's CObserver vtable 0x01248584 at +4 (rtti-vtables.tsv, RTTI .?AVCSwappingStateComponent@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x00547AB0 is slot 0 of the primary vtable 0x012485AC, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// Callees: ??_GCSwappingStateComponent@NUISystem@@UAEPAXI@Z 0x00547AB0 (bound as its ??_E alias).
// Header: engine/NUISystem_CSwappingStateComponent.h.
// Twin: 0x00547990 is the other adjustor thunk of the same vtable set (same TU).
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00547600 ??0CSwappingStateComponent@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCSwappingStateComponent_CSwappingStateComponent_00547600.cpp"
