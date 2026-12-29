// CDynamicObjectHeap<72,16>::CreateMoreBlocks() -- one more block of 16 entries: linked in front of StartBlock.NextEntry, its entries pushed on the free list
// Leaf: ?CreateMoreBlocks@?$CDynamicObjectHeap@$0EI@$0BA@@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B48F90, 122 bytes, thiscall, plain `ret`. Callee: operator new 0x00BFEA1A (1156 bytes).
// Identity (proven): the block is 16 entries of 72 bytes and a link; FableWin.pdb names it, private.
#include "../src/compiled/00/b4/CDynamicObjectHeap7216_CDynamicObjectHeap_00b48cb0.cpp"
