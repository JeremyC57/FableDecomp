// CDynamicObjectHeap<12,16>::~CDynamicObjectHeap() -- the class table, Release(), then the base destructor
// Leaf: ??1?$CDynamicObjectHeap@$0M@$0BA@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B495A0, 22 bytes, thiscall. Callees: Release 0x00B48C70, CDynamicObjectHeapBase::~CDynamicObjectHeapBase 0x00F36C90 (tail jump).
// Identity (proven): it stores the class table 0x012A20E4; FableWin.pdb names it. The out-of-line copy of the header's inline destructor.
#include "../src/compiled/00/b4/CDynamicObjectHeap1216_CDynamicObjectHeap_00b48be0.cpp"
