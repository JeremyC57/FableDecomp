// CScopedMemoryHandle::Clear(), compiled where the unit uses it, with the bytes of Fable.exe: free the handle back to its pool and reset to the empty state (no pool, handle -1)
// Leaf: ?Clear@CScopedMemoryHandle@@QAEXXZ
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00A039F0; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A03870, 33 bytes; the callee is named by the unit.
// Name: Ego_d.pdb and FableWin.pdb (lib_handle_based_memory_pool.obj, number 19, on line 224 of lib_handle_based_memory_pool.hpp: inline).
#include "../src/compiled/00/a0/CScopedMemoryHandle_Initialise_00a039f0.cpp"
