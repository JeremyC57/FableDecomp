// CDynamicObjectHeap<72,16>::Release() -- free every allocator block behind the heap's own block, then empty the free list
// Leaf: ?Release@?$CDynamicObjectHeap@$0EI@$0BA@@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B48D40, 59 bytes, thiscall, plain `ret`. Callee: operator delete 0x00BFE9BC.
// Identity (proven): slot 1 of the class table 0x012A20F0; FableWin.pdb and Ego_r.pdb name it, private and virtual. StartBlock.NextEntry +0x498, the link of a block +0x480.
#include "../src/compiled/00/b4/CDynamicObjectHeap7216_CDynamicObjectHeap_00b48cb0.cpp"
