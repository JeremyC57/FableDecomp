// CEngineMap::PeekLandscapeHeight(long xp, long yp) const -- the height of the landscape at a cell in steps of 1/128; cells outside this map as in PeekThemeId.
// Leaf: ?PeekLandscapeHeight@CEngineMap@@QBEMJJ@Z
// Flags: /d2inlT1283
// Inline-budget: /d2inlT1283 -- the smallest number for the whole file: 1282 fails at 0x00B40260 (see the included file).
// Retail-asm: 0x00B43AFC `fld dword ptr [esp+1Ch]` + 0x00B43B00 `fistp dword ptr [esp+18h]`: the shared engine/GFFloatToLongNear.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B439C0, 356 bytes, `ret 8`.
// The body is inline in engine/CEngineMap.h (engine_world_map_inline.hpp); the compiler writes this copy in the file of PeekMapNormal 0x00B3F5E0
//   (engine_world_map.cpp), which is included here.
#include "../src/compiled/00/b3/CEngineMap_PeekMapNormal_00b3f5e0.cpp"
