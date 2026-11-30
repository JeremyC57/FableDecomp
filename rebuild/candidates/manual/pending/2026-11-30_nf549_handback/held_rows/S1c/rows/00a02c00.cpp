// Leaf: ?GrowFreeArea@CHandleBasedMemoryPool@@AAE_NAAPAVCHeader@1@@Z
// CHandleBasedMemoryPool::GrowFreeArea(CHeader*& area) -- grow a free area by merging a free neighbour or moving a movable neighbour out of the way (next side first, then previous); the area reference follows the merged area
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02C00, 285 bytes (+ int3 padding), thiscall, `ret 4`.
// Option S unit (NF549, 2026-11-30; ruling NF547-1): this function's one body lives in its retail TU-mate's row 0x00A02DF0
//   (CHandleBasedMemoryPool::PartialDefragment, the strong definer of the unit), included below with no code of its own; that object's
//   ?GrowFreeArea copy grades against this address. Before the unit this row defined the stand-in
//   ?GrowFreeArea@CHandleBasedMemoryPool@@QAE_NAAPAUHeader@@@Z on a row-local class (a global Header struct), binding CombineAreas
//   0x00A01E40, FindFreeArea 0x00A01ED0, MoveArea 0x00A028F0 and CombineAdjacentAreas 0x00A02470 in Header spellings; the owner TU
//   binds them in the header's CHeader spellings. Ego_r.pdb / FableWin.pdb ?GrowFreeArea@CHandleBasedMemoryPool@@AAE_NAAPAVCHeader@1@@Z.
#include "../src/compiled/00/a0/CHandleBasedMemoryPool_PartialDefragment_00a02df0.cpp"
