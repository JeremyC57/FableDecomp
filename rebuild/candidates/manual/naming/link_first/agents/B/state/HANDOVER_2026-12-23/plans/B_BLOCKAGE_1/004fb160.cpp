// CWorldMap::AreaCoversOneLevel(const C2DBoxI&) const -- true when all four corners of a world-map area fall in the same (non-zero) map
// Leaf: ?AreaCoversOneLevel@CWorldMap@@QBE_NABVC2DBoxI@@@Z
// Retail: Fable.exe @ 0x004FB160, 231 bytes. PDB ?AreaCoversOneLevel@CWorldMap@@QBE_NABVC2DBoxI@@@Z
// Callees: CWorldMap virtual slot 17 GetMapNumberAt(const C2DCoordI&) const (vtable 0x01244AEC -> 0x004FC080; slot 16
// is the C3DVector overload 0x004FC0C0).
// Shape: three chained corner comparisons (TL==TR, TR==BL, BL==BR) then BR != 0; each comparison builds two C2DCoordI
// temporaries (VC7.1 calls the right-hand side first), all in two 8-byte frame slots; one shared `xor al,al` exit.
// B_CALLERNAMES_6 (2026-12-23): the body is in the file of 0x004FF150, which needs it visible; the row is that file. Bytes unchanged.
// Pick-any: ?erase@?$vector@KV?$allocator@K@std@@@std@@QAEPAKPAK0@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x005E9820's copy; a shared header emits it.
#include "../src/compiled/00/4f/CWorldMap_GetAllMapsInArea_004ff150.cpp"
