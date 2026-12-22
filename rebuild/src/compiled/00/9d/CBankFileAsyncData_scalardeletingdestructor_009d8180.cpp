// CBankFileAsyncData::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x009D61F0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBankFileAsyncData@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D8180, 30 bytes, thiscall `ret 4`; slot 0 of the class table 0x0129B8B4 (first base CThreadedFileCallback).
// Naming (2026-12-22, kit B_DELDTOR_3): Ego_r.pdb + FableWin.pdb; was the __fastcall CBankFileAsyncData_scalar_deleting_destructor on a local model.
// TU: VC7.1 emits both beside the class tables, only in a unit whose code stores the vptr. The constructor 0x009D5D30 stores 0x0129B8B4 and 0x0129B8A0, so
//   this function is produced by that translation unit, included below with no code of its own (Option S thin row, EXTRA_RULES).
#include "../src/compiled/00/9d/CBankFileAsyncData_CBankFileAsyncData_009d5d30.cpp"
