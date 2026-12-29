// Leaf: ?GrowFreeArea@PKCHandleBasedMemoryPool@@AAEHAAPAVCHeader@1@@Z
// PKCHandleBasedMemoryPool::GrowFreeArea(CHeader*&) -- relocate an adjacent block into a free area.
// Retail00c286f0,231 bytes. Labels incorrectly call this PartialDefragment.
// c27f50 RemoveFreeArea,c27fd0 FindFreeArea,c27ef0 InsertFreeArea,
// c28580 MoveArea,c282e0 CombineAdjacentAreas, as established by their bodies.
// Host: the body stands in the unit of PartialDefragment 0x00C28870, included below (no code of its own). Ego_r.pdb lists the engine twins in one
//   object, lib_handle_based_memory_pool.obj; the functions of Fable.exe stand in the same order.
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the host's)
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_PartialDefragment_00c28870.cpp"
