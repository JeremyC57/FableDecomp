// [thunk] CBankFileAsyncData::`vector deleting destructor' `adjustor{4}'(unsigned int) -- CMovableResource-subobject (+4) table entry: this -= 4, jump to the deleting destructor 0x009D8180
// Leaf: ??_ECBankFileAsyncData@@W3AEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D80A0, 8 bytes: `sub ecx,4 ; jmp 0x009D8180`; slot 0 of the class table 0x0129B8A0 (second base CMovableResource).
// Naming (2026-12-22, kit B_DELDTOR_3): the compiler's spelling of the thunk (no PDB record), as the landed 0x0041C6E0; was CMulti_009d8180::Override_009d8180.
// TU: VC7.1 emits both beside the class tables, only in a unit whose code stores the vptr. The constructor 0x009D5D30 stores 0x0129B8B4 and 0x0129B8A0, so
//   this function is produced by that translation unit, included below with no code of its own (Option S thin row, EXTRA_RULES).
#include "../src/compiled/00/9d/CBankFileAsyncData_CBankFileAsyncData_009d5d30.cpp"
