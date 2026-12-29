// CDynamicObjectHeap<56,16>::~CDynamicObjectHeap() -- the class table, Release(), then the base destructor
// Leaf: ??1?$CDynamicObjectHeap@$0DI@$0BA@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B49640, 22 bytes, thiscall. Callees: Release 0x00B48E10, CDynamicObjectHeapBase::~CDynamicObjectHeapBase 0x00F36C90 (tail jump).
// Identity (proven): it stores the class table 0x012A20FC; FableWin.pdb names it. The out-of-line copy of the header's inline destructor.
#include "../src/compiled/00/b4/CDynamicObjectHeap5616_CDynamicObjectHeap_00b48d80.cpp"
