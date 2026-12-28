// CEngineWeatherRenderer::RenderRain(const CEngineComponentRenderParams& params) -- draw the rain particle boxes: inside a render-state capture block, bind the environment's PC rain volume texture and the rain vertex / index buffers, upload the camera's two non-homogenous view matrices (transposed, constants 1..6), the drop size / fade / wind / time constants and the five per-set wind and speed factors, then walk the 81 particle box columns over nine height levels (each box clipped against the camera unless the boxes are locked, then against the landscape; boxes inside a weather mask sphere go to the clipping list) and render the plain boxes with the particle vertex shader and the masked ones with the clipping vertex shader
// Retail-asm: same-TU callee body only (this row's own leaf has no asm): ClipBoxToLandscape 0x00B52DD0 expands the shared helpers GFFloatToLongFloor (0x00B52E22 `fld [v] ; fsub [half] ; fistp dword ptr [r] ; fild [r] ; fadd [one] ; fstp [n] ; mov eax,[v] ; cmp eax,[n] ; jne ; inc dword ptr [r]`), GFFloatToLongCeil (0x00B532A3 `fld ; fadd ; fistp dword ptr ; fild ; fsub ; fstp ; mov ; cmp ; jne ; dec`) and GFFloatToLongNear (0x00B53231 `fld [v] ; fistp dword ptr [r]`); each helper header holds the proof that VC7.1 emits no bare dword fistp from C++.
// Leaf: ?RenderRain@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54890, 1431 bytes, thiscall, `ret 4`.
// Identity (two sources): Ego_r.pdb 0x009FAAD0 / FableWin.pdb 0x02D3BE30 ?RenderRain@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z
//   (private); the body renders through RenderRainBox 0x00B54100 (Ego_r ?RenderRainBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z) with the
//   Rain* shaders and reads Settings.Rain* only (the snow twin is RenderSnow).
// Callees: CGraphicInfo::GetVolumeTexture 0x009FFB20 (graphic bank 0 of NEngineInternal::GPResourceManager 0x01436E98, the environment def's
//   RainTexturePC), CShaderRenderManager::SetUserVertexShaderConstant(unsigned long, float x 4) 0x00989B00 / ApplyPixelShader 0x00988140 /
//   ApplyVertexShader 0x00988020 (NEngineInternal::GPShaderRenderManager 0x01436E14), SetCommonParticleShaderConstants 0x00B52160,
//   ClipBoxToCamera 0x00B51F60, ClipBoxToLandscape 0x00B52DD0, ClipBoxToWeatherMaskSphere 0x00B52090, STLport
//   vector<C3DVector>::_M_insert_overflow 0x0066E370, RenderRainBox 0x00B54100, free 0x00BFEA14, RestoreCaptureBlock 0x00A05840; the inline
//   CRenderManagerCore AttachVolumeTextureToStage / SelectVertexBuffer / SelectIndexBuffer (NEngineInternal::GPRenderManager 0x01436E18).
// The function stands in the file of ClipBoxToLandscape 0x00B52DD0, which is included here (engine_weather_renderer.cpp 1200-1282 in FableWin.pdb).
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToLandscape_00b52dd0.cpp"
