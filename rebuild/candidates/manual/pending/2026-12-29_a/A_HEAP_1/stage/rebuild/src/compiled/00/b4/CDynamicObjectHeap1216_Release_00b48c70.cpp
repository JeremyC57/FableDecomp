// CDynamicObjectHeap<12,16>::Release() -- free every allocator block behind the heap's own block, then empty the free list
// Leaf: ?Release@?$CDynamicObjectHeap@$0M@$0BA@@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B48C70, 59 bytes, thiscall, plain `ret`. Callee: operator delete 0x00BFE9BC.
// Identity (proven): slot 1 of the class table 0x012A20E4; FableWin.pdb and Ego_r.pdb name it, private and virtual. StartBlock.NextEntry +0xD8, the link of a block +0xC0.
#include "../src/compiled/00/b4/CDynamicObjectHeap1216_CDynamicObjectHeap_00b48be0.cpp"
