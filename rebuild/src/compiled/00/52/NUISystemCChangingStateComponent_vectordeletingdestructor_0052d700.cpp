// NUISystem::CChangingStateComponent::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CObserver-subobject (+4) vtable entry: this -= 4, jump to the deleting destructor 0x0052D770
// Leaf: ??_ECChangingStateComponent@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052D700, 8 bytes: `sub ecx,4 ; jmp 0x0052D770`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CChangingStateComponent's CObserver vtable 0x01245DBC at +4 (rtti-vtables.tsv, RTTI .?AVCChangingStateComponent@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x0052D770 is slot 0 of the primary vtable 0x01245DE4, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// Callees: ??_GCChangingStateComponent@NUISystem@@UAEPAXI@Z 0x0052D770 (bound as its ??_E alias).
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x0052CCF0 ??1CChangingStateComponent@NUISystem@@UAE@XZ, which stores them; it is included below
//   with no code of its own here (an Option S thin row).
#include "../src/compiled/00/52/NUISystemCChangingStateComponent_CChangingStateComponent_0052ccf0.cpp"
