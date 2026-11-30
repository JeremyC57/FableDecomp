// Leaf: ?TestIfAreaIsGrowable@CHandleBasedMemoryPool@@AAE_NPAVCHeader@1@J@Z
// CHandleBasedMemoryPool::TestIfAreaIsGrowable(CHeader* area, long size) -- inspect the contiguous movable areas on both sides of a free area: true when the free area plus the movable neighbours reaches size bytes
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02020, 209 bytes (+ int3 padding), thiscall, `ret 8`. Slot 2 CanMoveResource(Resource, Handle).
// Option S unit (NF549, 2026-11-30; ruling NF547-1): this function's one body lives in its retail TU-mate's row 0x00A02DF0
//   (CHandleBasedMemoryPool::PartialDefragment, the strong definer of the unit), included below with no code of its own; that object's
//   ?TestIfAreaIsGrowable copy grades against this address. Before the unit this row defined the stand-in
//   ?TestIfAreaIsGrowable@CHandleBasedMemoryPool@@QAE_NPAUCHeader@@J@Z on a row-local class (the donor header renamed away, a global
//   CHeader). Ego_r.pdb / FableWin.pdb ?TestIfAreaIsGrowable@CHandleBasedMemoryPool@@AAE_NPAVCHeader@1@J@Z.
#include "../src/compiled/00/a0/CHandleBasedMemoryPool_PartialDefragment_00a02df0.cpp"
