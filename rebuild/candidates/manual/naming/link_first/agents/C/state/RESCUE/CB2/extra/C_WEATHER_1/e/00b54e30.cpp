// CEngineWeatherRenderer::RenderSnow(const CEngineComponentRenderParams& params) -- the snow twin of RenderRain: a texture frame and point sprites, wind and
//   flake size constants, and the same walk over the particle boxes; draws nothing while the texture is not loaded.
// Leaf: ?RenderSnow@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z
// Inline-budget: FABLE_FORCEINLINE helpers of the shared headers, as at the landing of this row (retail never calls their copies): CGraphicDataBank::
//   PeekGraphicInfoFrame, CGraphicInfoFrame::GetFrame, CManagedTexture::TouchTexture, CResource::TouchResource, ~CGraphicFrame,
//   CEngineEnvironment::GetClampedScaledCurrentWindVector. The device of the landscape test stands in the included file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54E30, 1901 bytes, thiscall, `ret 4`.
// Callees: CFrameData::BeginLoading 0x009FDE80, CFrameData(const CGraphicInfoFrame*) 0x009FE380, CResource::ListRemove 0x009FBFB0 / ListInsert 0x009FBF90,
//   CGraphicFrameData::Uninitialise 0x009FCBA0, CShaderRenderManager 0x00989B00 / 0x00988140 / 0x00988020, the four functions of the file that RenderRain
//   calls too, vector<C3DVector>::_M_insert_overflow 0x0066E370, RenderSnowBox 0x00B54210, CRenderStateManager::RestoreCaptureBlock 0x00A05840.
// The body stands in the file of ClipBoxToCamera 0x00B51F60 (engine_weather_renderer.cpp), which is included here.
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToCamera_00b51f60.cpp"
