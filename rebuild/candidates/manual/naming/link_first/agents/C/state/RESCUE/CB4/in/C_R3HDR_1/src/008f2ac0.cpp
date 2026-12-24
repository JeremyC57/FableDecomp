// CTCTavernGameCardBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: runs the destructor, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCTCTavernGameCardBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F2AC0, 30 bytes, thiscall, `ret 4`; slot 0 of the class table 0x01288294.
// Callees: ~CTCTavernGameCardBase 0x007D5E80, operator delete 0x00BFE9BC.
// TU: VC7.1 emits the function as a pick-any COMDAT beside the class table, only in a unit whose code stores the vptr. The constructor
//   0x008F1CD0 stores 0x01288294, so its unit produces this function; it is included below with no code of its own.
#include "../src/compiled/00/8f/CTCTavernGameCardBase_CTCTavernGameCardBase_008f1cd0.cpp"
