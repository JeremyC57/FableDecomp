// Leaf: ?UpdateLargestFreeArea@PKCHandleBasedMemoryPool@@AAEXXZ
// PKCHandleBasedMemoryPool::UpdateLargestFreeArea() -- find the highest non-empty free-list bucket at or below the one of the current largest size (+0x1c) and set the largest-free-area word to the biggest size on that list; zero when every bucket down to 0 is empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28080, length 85 bytes.
// Shape: the bucket scan downwards by `sub edx,4`, then the max scan over `[eax+8]` in esi.
// Host: the body stands in the unit of PartialDefragment 0x00C28870, included below (no code of its own). Ego_r.pdb lists the engine twins in one
//   object, lib_handle_based_memory_pool.obj; the functions of Fable.exe stand in the same order.
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the host's)
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_PartialDefragment_00c28870.cpp"
