// CEngineWeatherRenderer::ClipBoxToCamera(const C3DVector& pos, float radius) const -- rejects weather boxes outside the distance /
// frustum limits: the box's smallest particle span is its radius; a box whose centre lies further than radius + span from the camera,
// or whose span matrix the camera clips, is WEATHER_BOX_CLIPPED.
// Leaf: ?ClipBoxToCamera@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B51F60, 292 bytes. Native minimum uses ordered less-than (including NaNs); distance
// rejection treats unordered as outside.
// The function stands in the file of ClipBoxToLandscape 0x00B52DD0, which is included here (engine_weather_renderer.cpp 915-933 in FableWin.pdb).
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToLandscape_00b52dd0.cpp"
