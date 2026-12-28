// CEngineWeatherRenderer::ClipBoxToLandscape(const C3DVector& box_centre) const -- a weather box is clipped when the landscape under all four corners
//   of its footprint lies at or above the top of the box; a corner without map data, or with landscape below the top, leaves it visible.
// Leaf: ?ClipBoxToLandscape@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@@Z
// Retail-asm: 0x00B52E22 `fld ; fsub ; fistp dword ptr [ebp-1Ch] ; fild ; fadd ; fstp ; mov ; cmp ; jne ; inc` and the like: the shared helpers
//   GFFloatToLongFloor, GFFloatToLongCeil (0x00B532A3) and GFFloatToLongNear (0x00B53231); all addresses in the included file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B52DD0, 4489 bytes, thiscall, `ret 4`. Callers: RenderRain 0x00B54C65, RenderSnow 0x00B55395.
// Callees: the copy of CEngineMap::PeekLandscapeHeight 0x00B439C0 (four times, for a cell in another map), CIDrawMap::DrawBlockGetSizeZAt (slot 5).
// Names of the locals: FableWin.pdb.
// The body stands in the file of ClipBoxToCamera 0x00B51F60 (engine_weather_renderer.cpp), which is included here.
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToCamera_00b51f60.cpp"
