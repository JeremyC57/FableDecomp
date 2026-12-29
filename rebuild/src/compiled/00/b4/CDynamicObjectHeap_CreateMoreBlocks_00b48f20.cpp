// CDynamicObjectHeap<12,16>::CreateMoreBlocks() -- one more block of 16 entries: linked in front of StartBlock.NextEntry, its entries pushed on the free list
// Leaf: ?CreateMoreBlocks@?$CDynamicObjectHeap@$0M@$0BA@@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B48F20, 112 bytes, thiscall, plain `ret`. Callee: operator new 0x00BFEA1A (196 bytes).
// Identity (proven): the block is 16 entries of 12 bytes and a link; FableWin.pdb names it, private.
#include "../src/compiled/00/b4/CDynamicObjectHeap1216_CDynamicObjectHeap_00b48be0.cpp"
