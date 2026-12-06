// CAIStateGroup_CleanHouse::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CAIStateGroup_CleanHouse
//   (which ends in ~CAIStateGroupBase 0x008FD288), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCAIStateGroup_CleanHouse@@UAEPAXI@Z
// Respell (agent BEH13, NAME_FIXES_QUEUE PRIORITY beh12 ??_G line; the rsG form of landing beh10_rsG / beh12_rsG): was the free stand-in
//   ?CAIStateGroup_CleanHouse_ScalarDeletingDestructor@@YIPAXPAXHI@Z (see orig). Slot 0 of retail vftable 0x01289A9C (RTTI .?AVCAIStateGroup_CleanHouse@@); ??_G is VC7.1's
//   scalar deleting destructor (GOTCHAS NF424); the ??_G spelling is in the FableWin + Ego_d (carved) name sets for CleanWork, Ego_d only for CleanHouse (one PDB set; FableWin has its ??_E). VC7.1 emits ??_G as a pick-any COMDAT beside the vtable in a TU
//   whose code stores the vptr; the landed Alloc row 0x008FFEF4 does (/Os TU, as retail; vtgate2: this ??_G's bytes EQ retail 0x008FFF18, relocations
//   masked), so this row compiles that translation unit with no code of its own.
#include "../src/compiled/00/8f/CAIStateGroupCleanHouse_Alloc_008ffef4.cpp"
