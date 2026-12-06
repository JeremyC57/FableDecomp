// CAIStateGroup_BirdStartled::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CAIStateGroup_BirdStartled, then operator
//   delete when bit 0 of flags is set; returns this
// Leaf: ??_GCAIStateGroup_BirdStartled@@UAEPAXI@Z
// Respell (agent BEH10, NAME_FIXES_QUEUE PRIORITY beh8 ??_G line): was a free __fastcall stand-in (see orig). Slot 0 of retail vftable 0x012896C0
//   (RTTI .?AVCAIStateGroup_BirdStartled@@); ??_G is VC7.1's scalar deleting destructor (GOTCHAS NF424). Form of the landed 0x008FF8F2 BirdGroundWander row (NF474):
//   VC7.1 emits ??_G as a pick-any COMDAT beside the vtable in a TU whose code stores the vptr; the landed Alloc row 0x008FF90E stores it (its inline
//   constructor; the out-of-line ctor row's model declares no virtual destructor), so this row compiles that translation unit with no code of its own.
#include "../src/compiled/00/8f/CAIStateGroupBirdStartled_Alloc_008ff90e.cpp"
