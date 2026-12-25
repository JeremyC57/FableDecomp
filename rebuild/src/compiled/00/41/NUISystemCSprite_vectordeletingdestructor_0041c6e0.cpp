// [thunk] NUISystem::CSprite::`vector deleting destructor' `adjustor{4}'(unsigned int) -- CObserver-subobject (+4) vtable entry: this -= 4, jump to the deleting destructor 0x0041C760
// Leaf: ??_ECSprite@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C6E0, 8 bytes: `sub ecx,4 ; jmp 0x0041C760`. Slot 0 of CSprite's CObserver vtable 0x0122F5AC
//   (rtti-vtables.tsv; the catalog's "vfunc_0"). Compiler-generated adjustor thunk (no PDB symbol record); VC7.1 names the slot-0
//   entry of a class without array delete `??_E` (weak alias of ??_G 0x0041C760, landed).
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x0041AB40 ??1CSprite@NUISystem@@UAE@XZ, which stores them; it is included below with no code of
//   its own here (an Option S thin row).
#include "../src/compiled/00/41/NUISystemCSprite_CSprite_0041ab40.cpp"
