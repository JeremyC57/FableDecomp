// [thunk] NUISystem::CFrontEndList::`vector deleting destructor' `adjustor{4}'(unsigned int) -- CObserver-subobject (+4) vtable entry: this -= 4, jump to the deleting destructor 0x0054DA70
// Leaf: ??_ECFrontEndList@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054DA50, 8 bytes: `sub ecx,4 ; jmp 0x0054DA70`. Slot 0 of CFrontEndList's CObserver vtable
//   0x012491FC (rtti-vtables.tsv; the catalog's "vfunc_0"). Compiler-generated adjustor thunk, ??_E alias of ??_G 0x0054DA70 (landed).
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the constructor 0x0054C3A0 ??0CFrontEndList@NUISystem@@QAE@J@Z, which stores them; it is included below with no
//   code of its own here (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCFrontEndList_CFrontEndList_0054c3a0.cpp"
