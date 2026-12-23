// C2DBoxI::Overlapping(const C2DBoxI&) const -- separating-axis overlap test of two integer boxes
// Leaf: ?Overlapping@C2DBoxI@@QBE_NABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FAB40, 157 bytes, no callees. Name: Ego_r.pdb 0x004CE520 and FableWin.pdb.
// Shape: one conjunction of the two axes. Returned as an expression it gives the full `mov eax,1` / `xor eax,eax`; an `if` with `return true` gives `mov al,1`.
//   Per axis: |centre - other.centre| <= halfExtent + other.halfExtent; the halves are signed `/ 2`.
// B_CALLERNAMES_6 (2026-12-23): the body is in the file of 0x004FF150, which needs it visible; the row is that file. Bytes unchanged.
// Pick-any: ?erase@?$vector@KV?$allocator@K@std@@@std@@QAEPAKPAK0@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x005E9820's copy; a shared header emits it.
#include "../src/compiled/00/4f/CWorldMap_GetAllMapsInArea_004ff150.cpp"
