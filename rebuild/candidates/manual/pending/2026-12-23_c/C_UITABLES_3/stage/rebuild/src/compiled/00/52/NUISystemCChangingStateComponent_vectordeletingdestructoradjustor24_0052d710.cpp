// NUISystem::CChangingStateComponent::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable
//   entry: this -= 0x18, jump to the deleting destructor 0x0052D770
// Leaf: ??_ECChangingStateComponent@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052D710, 8 bytes: `sub ecx,18h ; jmp 0x0052D770`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CChangingStateComponent's CActionParam vtable 0x01245DB4 at +0x18 (its only reference; RTTI .?AVCChangingStateComponent@NUISystem@@),
//   and its jump target 0x0052D770 is slot 0 of the primary vtable 0x01245DE4, the class's ??_G (it stores the three vptrs and destroys
//   the members); VC7.1 spells the +0x18 thunk ??_E...W BI@ (adjustor 24), as objdump -t of this object shows. Twin of the matched +4
//   thunk 0x0052D700 (??_ECChangingStateComponent@NUISystem@@W3AEPAXI@Z).
// Callee: ??_ECChangingStateComponent@NUISystem@@UAEPAXI@Z 0x0052D770 (the weak ??_E alias of the ??_G), as 0x0052D700 binds it.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x0052CCF0 ??1CChangingStateComponent@NUISystem@@UAE@XZ, which stores them; it is included below
//   with no code of its own here (an Option S thin row).
#include "../src/compiled/00/52/NUISystemCChangingStateComponent_CChangingStateComponent_0052ccf0.cpp"
