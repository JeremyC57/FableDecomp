// CDynamicObjectHeap<72,16>::~CDynamicObjectHeap() -- the class table, Release(), then the base destructor
// Leaf: ??1?$CDynamicObjectHeap@$0EI@$0BA@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B495F0, 22 bytes, thiscall. Callees: Release 0x00B48D40, CDynamicObjectHeapBase::~CDynamicObjectHeapBase 0x00F36C90 (tail jump).
// Identity (proven): it stores the class table 0x012A20F0; FableWin.pdb names it. The out-of-line copy of the header's inline destructor.
#include "../src/compiled/00/b4/CDynamicObjectHeap7216_CDynamicObjectHeap_00b48cb0.cpp"
