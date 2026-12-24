// CTCTavernGameCardSorting::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: runs the destructor, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCTCTavernGameCardSorting@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D5F10, 30 bytes, thiscall, `ret 4`; slot 0 of the class table 0x0126F5B4.
// Callees: ~CTCTavernGameCardBase 0x007D5E80 (the destructor of the derived class is implicit and expanded), operator delete 0x00BFE9BC.
// TU: VC7.1 emits the function as a pick-any COMDAT beside the class table, only in a unit whose code stores the vptr. The constructor
//   0x007D5AD0 stores 0x0126F5B4, so its unit produces this function; it is included below with no code of its own.
#include "../src/compiled/00/7d/CTCTavernGameCardSorting_CTCTavernGameCardSorting_007d5ad0.cpp"
