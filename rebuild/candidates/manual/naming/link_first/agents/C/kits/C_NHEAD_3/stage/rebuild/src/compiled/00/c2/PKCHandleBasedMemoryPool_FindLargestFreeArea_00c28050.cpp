// Leaf: ?FindLargestFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@XZ
// PKCHandleBasedMemoryPool::FindLargestFreeArea() -- walk the free list of the bucket holding the largest-free-area size (+0x1c; bucket = size >> 9 capped at 255) and return the first area of exactly that size; null when none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28050, length 47 bytes.
// Shape: `shr eax,9 ; cmp eax,0FFh ; jb`, the aligned loop over `[eax+14h]`, `xor eax,eax`.
// Host: the body stands in the unit of PartialDefragment 0x00C28870, included below (no code of its own). Ego_r.pdb lists the engine twins in one
//   object, lib_handle_based_memory_pool.obj; the functions of Fable.exe stand in the same order.
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the host's)
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_PartialDefragment_00c28870.cpp"
