// Leaf: ?ClipBoxToWeatherMaskSphere@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@@Z
// CEngineWeatherRenderer::ClipBoxToWeatherMaskSphere(const C3DVector& pos) const -- WEATHER_BOX_CLIPPED (1) when the point lies within any of the three weather masks' bounding spheres grown by the weather box's bounding-sphere radius
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B52090, 142 bytes (+ int3 padding).
// Callees: CEngineWeatherRenderer::GetBoxBoundingSphereRadiusSquared() @ 0x00B50E50 (float), the `fsqrt` intrinsic.
// The function stands in the file of ClipBoxToLandscape 0x00B52DD0, which is included here (engine_weather_renderer.cpp 984-997 in FableWin.pdb).
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToLandscape_00b52dd0.cpp"
