// CEngineMap::PeekHasWater(const long mapx, const long mapy) const -- one of the first three theme layers has a water type and the water is deeper than 0.001.
// Leaf: ?PeekHasWater@CEngineMap@@QBE_NJJ@Z
// Flags: /d2inlT1283
// Inline-budget: /d2inlT1283 -- the smallest number for the whole file: 1282 fails at 0x00B40260 (see the included file).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B412A0, 1081 bytes, `ret 8`.
// The body stands in the file of PeekMapNormal 0x00B3F5E0 (engine_world_map.cpp), which is included here.
#include "../src/compiled/00/b3/CEngineMap_PeekMapNormal_00b3f5e0.cpp"
