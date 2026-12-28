// Leaf: ?SetCommonParticleShaderConstants@CEngineWeatherRenderer@@AAEXAAJ@Z
// CEngineWeatherRenderer::SetCommonParticleShaderConstants(long& index) -- upload span and three clipping masks.
// Retail 00b52160, 235 bytes. Shared PDB layout agrees: Settings+0xc0=ParticleBoxSpan;
// WeatherMaskList+0x28=InvTransform. Calls 00989b00 four-float and 00989a60 vector shader setters.
// The function stands in the file of ClipBoxToLandscape 0x00B52DD0, which is included here (engine_weather_renderer.cpp 1156-1169 in FableWin.pdb).
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToLandscape_00b52dd0.cpp"
