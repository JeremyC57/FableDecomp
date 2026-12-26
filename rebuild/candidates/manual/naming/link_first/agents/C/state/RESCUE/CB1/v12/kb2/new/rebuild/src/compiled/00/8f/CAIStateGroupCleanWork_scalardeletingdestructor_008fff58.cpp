// CAIStateGroup_CleanWork::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CAIStateGroup_CleanWork
//   (which ends in ~CAIStateGroupBase 0x008FD288), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCAIStateGroup_CleanWork@@UAEPAXI@Z
// Respell (agent BEH13, NAME_FIXES_QUEUE PRIORITY beh12 ??_G line; the rsG form of landing beh10_rsG / beh12_rsG): was the free stand-in
//   ?CAIStateGroup_CleanWork_ScalarDeletingDestructor@@YIPAXPAXHI@Z (see orig). Slot 0 of retail vftable 0x01289AEC (RTTI .?AVCAIStateGroup_CleanWork@@); ??_G is VC7.1's
//   scalar deleting destructor (GOTCHAS NF424); FableWin.pdb + Ego_d (carved) name sets. VC7.1 emits ??_G as a pick-any COMDAT beside the vtable in a TU
//   whose code stores the vptr; the landed Alloc row 0x008FFF34 does (/Os TU, as retail; vtgate2: this ??_G's bytes EQ retail 0x008FFF58, relocations
//   masked), so this row compiles that translation unit with no code of its own.
#include "../src/compiled/00/8f/CAIStateGroupCleanWork_Alloc_008fff34.cpp"
