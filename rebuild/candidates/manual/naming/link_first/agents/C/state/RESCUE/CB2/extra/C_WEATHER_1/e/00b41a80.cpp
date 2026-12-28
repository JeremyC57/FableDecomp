// CEngineMap::PeekWaterHeight(const long mapx, const long mapy) const -- the height of the water surface at a cell, 0 where the water is not deeper than 0.001.
// Leaf: ?PeekWaterHeight@CEngineMap@@QBEMJJ@Z
// Flags: /d2inlT1283
// Inline-budget: /d2inlT1283 -- the smallest number for the whole file: 1282 fails at 0x00B40260 (see the included file).
// Retail-asm: the shared engine/GFFloatToLongNear.h; addresses in the included file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B41A80, 424 bytes, `ret 8`.
// The body stands in the file of PeekMapNormal 0x00B3F5E0 (engine_world_map.cpp), which is included here.
#include "../src/compiled/00/b3/CEngineMap_PeekMapNormal_00b3f5e0.cpp"
