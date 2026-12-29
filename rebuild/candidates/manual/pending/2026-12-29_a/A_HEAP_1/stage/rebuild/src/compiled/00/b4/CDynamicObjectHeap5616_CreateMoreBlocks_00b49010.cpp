// CDynamicObjectHeap<56,16>::CreateMoreBlocks() -- one more block of 16 entries: linked in front of StartBlock.NextEntry, its entries pushed on the free list
// Leaf: ?CreateMoreBlocks@?$CDynamicObjectHeap@$0DI@$0BA@@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B49010, 114 bytes, thiscall, plain `ret`. Callee: operator new 0x00BFEA1A (900 bytes).
// Identity (proven): the block is 16 entries of 56 bytes and a link; FableWin.pdb names it, private.
#include "../src/compiled/00/b4/CDynamicObjectHeap5616_CDynamicObjectHeap_00b48d80.cpp"
