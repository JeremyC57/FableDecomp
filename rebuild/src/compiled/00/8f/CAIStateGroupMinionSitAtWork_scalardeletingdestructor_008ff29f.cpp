// CAIStateGroup_MinionSitAtWork::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CAIStateGroup_MinionSitAtWork (no members of its own: it is the base's ~CAIStateGroup_MinionSitOnSeatBase 0x008FD56A), then operator delete when
//   bit 0 of flags is set; returns this
// Leaf: ??_GCAIStateGroup_MinionSitAtWork@@UAEPAXI@Z
// Respell (agent BEH13, NAME_FIXES_QUEUE PRIORITY beh12 ??_G line; the rsG form of landings beh10_rsG / beh12_rsG): was the free stand-in
//   ?CAIStateGroup_MinionSitAtWork_ScalarDeletingDestructor@@YIPAXPAXHI@Z (see orig). Slot 0 of retail vftable 0x0128B5D4 (RTTI
//   .?AVCAIStateGroup_MinionSitAtWork@@); ??_G is VC7.1's scalar deleting destructor (GOTCHAS NF424; FableWin.pdb name set, one PDB). VC7.1 emits ??_G as a pick-any COMDAT beside
//   the vtable in a TU whose code stores the vptr; the ctor row 0x008FF28D does (size-optimised, as retail: 0x008FF29F follows 0x008FF28D), so this
//   row compiles that translation unit with no code of its own.
#include "../src/compiled/00/8f/CAIStateGroupMinionSitAtWork_CAIStateGroupMinionSitAtWork_008ff28d.cpp"
