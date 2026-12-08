// CAIStateGroup_MinionLeaveRegion::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CAIStateGroup_MinionLeaveRegion (only ~CAIStateGroupBase 0x008FD288 remains), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCAIStateGroup_MinionLeaveRegion@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900DC2, 28 bytes (/Os: `pop ecx` after the delete call), thiscall, `ret 4`; vftable 0x0128A380 slot 0 (RTTI
//   .?AVCAIStateGroup_MinionLeaveRegion@@).
// Identity (agent BEH66, run uMG): slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   FableWin.pdb ??_GCAIStateGroup_MinionLeaveRegion@@UAEPAXI@Z (0x02B18A25, ai_brain_tables.obj 830, beside Alloc 827 and the ctor 829; one PDB name set,
//   used as proven, owner 2026-11-30); Ego_d carves the debug ??_E. Was ?CAIStateGroup_MinionLeaveRegion_ScalarDeletingDestructor@@YIPAXPAXHI@Z (a made-up
//   free __fastcall stand-in).
// TU: VC7.1 emits ??_GCAIStateGroup_MinionLeaveRegion@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the Alloc
//   0x00900D9E (it inlines the implicit ctor), included below with no code of its own (the NF467 / nf424 unit form, as 0x0073FD80). Option S: one retail
//   compiland (FableWin ai_brain_tables.obj).
#include "../src/compiled/00/90/CAIStateGroupMinionLeaveRegion_Alloc_00900d9e.cpp"
