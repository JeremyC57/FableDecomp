// PKCHandleBasedMemoryPool::InsertFreeArea_00c27ef0(CHeader* area) -- fold the area's padding into its size (a compound add on the member: the padding converted first), push it on the free list for its size bucket (size >> 9, capped at 255; the lists at +0x3c) with the back link maintained, and raise the largest-free-area word (+0x1c) when it is bigger
// Leaf: ?InsertFreeArea_00c27ef0@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@@Z
// Vendor naming wave V1 (one address, one name): 0x00C27EF0 ?InsertFreeArea_00c27ef0@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@@Z (was ?InsertFreeArea@PKCHandleBasedMemoryPool@@QAEXPAUSFreeArea_00c27ef0@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27EF0, length 96 bytes.
// Shape: `movsx` of the padding short, `shr edx,9 ; cmp edx,0FFh ; jb`, `lea edx,[ecx+edx*4+3Ch]`, `ret 4`.
// Host: the body stands in the unit of PartialDefragment 0x00C28870, included below (no code of its own). Ego_r.pdb lists the engine twins in one
//   object, lib_handle_based_memory_pool.obj; the functions of Fable.exe stand in the same order.
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the host's)
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_PartialDefragment_00c28870.cpp"
