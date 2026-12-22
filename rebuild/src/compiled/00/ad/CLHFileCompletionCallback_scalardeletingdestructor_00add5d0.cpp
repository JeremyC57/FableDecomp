// CLHFileCompletionCallback::`scalar deleting destructor'(unsigned int) -- calls the base destructor 0x0099A300, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCLHFileCompletionCallback@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADD5D0, 30 bytes, thiscall `ret 4`; slot 0 of the class table 0x0129F084 (type descriptor .?AVCLHFileCompletionCallback@@).
// Naming (2026-12-22, kit B_DELDTOR_3): the type descriptor and the slot; the class is in no PDB name set. Was ?CLHFileCompletionCallback_scalar_deleting_destructor@@ on a local model.
// TU: VC7.1 emits it beside the class table, only in a unit whose code stores the vptr. The constructor 0x00ADD1C0 stores 0x0129F084, so this function is
//   produced by that translation unit, included below with no code of its own (Option S thin row, EXTRA_RULES).
#include "../src/compiled/00/ad/CLHFileCompletionCallback_CLHFileCompletionCallback_00add1c0.cpp"
