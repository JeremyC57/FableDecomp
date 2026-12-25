// [thunk] NUISystem::CEditBox::`vector deleting destructor' `adjustor{24}'(unsigned int) -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x00540DD0
// Leaf: ??_ECEditBox@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00540D60, 8 bytes: `sub ecx,18h ; jmp 0x00540DD0`. Slot 0 of CEditBox's CActionParam vtable
//   0x01246B5C (rtti-vtables.tsv; the catalog's "vfunc_0"). Compiler-generated adjustor thunk, ??_E alias of ??_G 0x00540DD0.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x005408F0 ??1CEditBox@NUISystem@@UAE@XZ, which stores them; it is included below with no code of
//   its own here (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCEditBox_CEditBox_005408f0.cpp"
