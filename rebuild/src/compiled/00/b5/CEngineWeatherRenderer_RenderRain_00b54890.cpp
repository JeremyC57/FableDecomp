// CEngineWeatherRenderer::RenderRain(const CEngineComponentRenderParams& params) -- sets the state, the volume texture, the buffers and the shader constants
//   of the rain, walks the particle boxes round the camera, and draws those that the camera and the landscape leave visible.
// Leaf: ?RenderRain@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54890, 1431 bytes, thiscall, `ret 4`.
// Callees: CGraphicInfo::GetVolumeTexture 0x009FFB20, CShaderRenderManager 0x00989B00 / 0x00988140 / 0x00988020, the four functions above it in the file,
//   vector<C3DVector>::_M_insert_overflow 0x0066E370, RenderRainBox 0x00B54100, CRenderStateManager::RestoreCaptureBlock 0x00A05840.
// The body stands in the file of ClipBoxToCamera 0x00B51F60 (engine_weather_renderer.cpp), which is included here.
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToCamera_00b51f60.cpp"
