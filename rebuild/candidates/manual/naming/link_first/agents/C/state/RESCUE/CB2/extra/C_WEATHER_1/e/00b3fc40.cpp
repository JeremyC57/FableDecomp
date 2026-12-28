// CEngineMap::PeekInterpolatedMapNormal(float xp, float yp) const -- the normals of the four corner cells, blended and normalised.
// Leaf: ?PeekInterpolatedMapNormal@CEngineMap@@QBE?AVC3DVector@@MM@Z
// Flags: /d2inlT1283
// Inline-budget: /d2inlT1283 -- the smallest number for the whole file: 1282 fails at 0x00B40260 (see the included file).
// Retail-asm: the shared engine/GFFloatToLongFloor.h; addresses in the included file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3FC40, 528 bytes, `ret 0Ch`.
// The body stands in the file of PeekMapNormal 0x00B3F5E0 (engine_world_map.cpp), which is included here.
#include "../src/compiled/00/b3/CEngineMap_PeekMapNormal_00b3f5e0.cpp"
