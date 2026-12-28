// CEngineMap::PeekThemeId(long xp, long yp, long level) const -- the engine theme of a cell in one layer; a cell outside this map is asked of the map that
//   holds it, or clamped to the edge.
// Leaf: ?PeekThemeId@CEngineMap@@QBEJJJJ@Z
// Flags: /d2inlT1283
// Inline-budget: /d2inlT1283 -- the smallest number for the whole file: 1282 fails at 0x00B40260 (see the included file).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B43720, 324 bytes, `ret 0Ch`.
// The body is inline in engine/CEngineMap.h (engine_world_map_inline.hpp); the compiler writes this copy in the file of PeekMapNormal 0x00B3F5E0
//   (engine_world_map.cpp), which is included here.
#include "../src/compiled/00/b3/CEngineMap_PeekMapNormal_00b3f5e0.cpp"
