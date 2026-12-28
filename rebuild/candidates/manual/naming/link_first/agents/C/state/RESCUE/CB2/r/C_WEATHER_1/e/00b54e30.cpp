// CEngineWeatherRenderer::RenderSnow(const CEngineComponentRenderParams& params) -- draw the snow particle boxes: inside a render-state capture block, fetch frame 0 of the environment's snow texture (requesting the load and drawing nothing while it is not loaded), bind it on stage 3 with the snow vertex buffer, point sprites and point scaling on, upload the clamped scaled current wind times the snow wind speed with the snow time (constant 1), the snow fade terms (2), the viewport-height flake size and the flake scale distance factors (3) and limits (4), the common particle constants and the five per-set snow wind / speed factors, then walk the 81 particle box columns over nine height levels (each box clipped against the camera unless the boxes are locked, then against the landscape; boxes inside a weather mask sphere go to the clipping list) and render the plain boxes with the snow particle vertex shader and the masked ones with the clipping vertex shader
// Retail-asm: same-TU callee body only (this row's own leaf has no asm): ClipBoxToLandscape 0x00B52DD0 expands the shared helpers GFFloatToLongFloor (0x00B52E22 `fld [v] ; fsub [half] ; fistp dword ptr [r] ; fild [r] ; fadd [one] ; fstp [n] ; mov eax,[v] ; cmp eax,[n] ; jne ; inc dword ptr [r]`), GFFloatToLongCeil (0x00B532A3 `fld ; fadd ; fistp dword ptr ; fild ; fsub ; fstp ; mov ; cmp ; jne ; dec`) and GFFloatToLongNear (0x00B53231 `fld [v] ; fistp dword ptr [r]`); each helper header holds the proof that VC7.1 emits no bare dword fistp from C++.
// Leaf: ?RenderSnow@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z
// Inline-budget: FABLE_FORCEINLINE Lionhead header helpers (owner 2026-11-01 rule: retail copies uncalled or absent), measured with the c2
//   inline trace (tools/inl.sh, default threshold 74): CGraphicDataBank::PeekGraphicInfoFrame (c1 102, score 102 at f 1; retail copy 0x0041C1F0
//   uncalled), CGraphicInfoFrame::GetFrame (overlay; retail copy 0x0041C260 uncalled), CManagedTexture::TouchTexture (c1 56, score 133;
//   copy 0x0041BB70 uncalled), CResource::TouchResource (c1 51, score 199; copy 0x0041B9C0 uncalled), ~CGraphicFrame (c1 88, score 88;
//   ~CFrameData 0x009FE6C0 calls UnInitialise yet expands the member destructor), CEngineEnvironment::GetClampedScaledCurrentWindVector
//   (c1 73, score 83 at f 0.5) -- with them every other inline decision of the trace is r=1 as retail.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54E30, 1901 bytes (the extent is right: prologue at the function start after RenderRain's int3
//   padding, last instruction `ret 4` at 0x00B5559A, int3 padding after), thiscall, `ret 4`, 0x44-byte frame, no EH frame.
// Identity (two sources): Ego_r.pdb 0x009FB0F0 / FableWin.pdb ?RenderSnow@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z
//   (private), Ego_r donor order RenderRain 0x009FAAD0 -> RenderSnow 0x009FB0F0 = retail 0x00B54890 -> 0x00B54E30; the body renders
//   through RenderSnowBox 0x00B54210 (Ego_r ?RenderSnowBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z, landed) and reads Settings.Snow*.
// Callees: CFrameData::BeginLoading 0x009FDE80 / CFrameData(const CGraphicInfoFrame*) 0x009FE380, CResource::ListRemove 0x009FBFB0 /
//   ListInsert 0x009FBF90, CGraphicFrameData::Uninitialise 0x009FCBA0, operator new 0x00BFEA1A / delete 0x00BFE9BC (the expanded
//   GetFrame / ~CGraphicFrame), CShaderRenderManager::SetUserVertexShaderConstant 0x00989B00 / ApplyPixelShader 0x00988140 /
//   ApplyVertexShader 0x00988020, SetCommonParticleShaderConstants 0x00B52160, ClipBoxToCamera 0x00B51F60, ClipBoxToLandscape 0x00B52DD0,
//   ClipBoxToWeatherMaskSphere 0x00B52090, STLport vector<C3DVector>::_M_insert_overflow 0x0066E370, RenderSnowBox 0x00B54210,
//   free 0x00BFEA14, CRenderStateManager::RestoreCaptureBlock 0x00A05840; D3D device SetTexture (+0x104) / SetStreamSource (+0x190).
// Globals: NEngineInternal::GPResourceManager 0x01436E98 (graphic bank 0, +0x954), GPRenderManager 0x01436E18, GPShaderRenderManager
//   0x01436E14, NEngineInternal::GPEnvironmentDef 0x01436E24 (SnowTexture +0xFC), GPEngineEnvironment 0x01436E48 (CEngineEnvironment), NEngineInternal::GPDisplayManager 0x01436E1C (ViewportBox +0x1F4), the capture-block
//   state manager 0x013CB508.
// Shape: the twin of RenderRain 0x00B54890 (same box walk; the body of SetCommonParticleShaderConstants stands in the same file, so
//   `constant` stays in ebp). The texture index is read into a named local before the bank (`long texture = ...`): c2
//   then generates the def load first (rotation eax) and the GPResourceManager load second (ecx), retail's 0x00B54E60..0x00B54E71
//   allocation; inline in the call it is generated after the bank (eax / edx). The frame-fetch is the shared GetFrame (overlay
//   engine/CGraphicInfo.h; compiled out of line it grades RELOCATION_MATCH against retail's uncalled copy 0x0041C260). The frame's
//   destructor runs on the success path only: after `frame.GetTexture()` dereferenced the copied frame data, VC7.1 drops its null test
//   (0x00B55542) because the frame never escapes.
// The function stands in the file of ClipBoxToLandscape 0x00B52DD0, which is included here (engine_weather_renderer.cpp 1308-1385 in FableWin.pdb).
#include "../src/compiled/00/b5/CEngineWeatherRenderer_ClipBoxToLandscape_00b52dd0.cpp"
