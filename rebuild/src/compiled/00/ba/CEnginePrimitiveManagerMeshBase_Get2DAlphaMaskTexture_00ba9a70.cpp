// CEnginePrimitiveManagerMeshBase::Get2DAlphaMaskTexture(unsigned long bankIndex, unsigned long mipmap, bool& preloading, const CGraphicDataBank* bank, bool force) -- the texture of a 2D alpha-mask graphic frame at the wanted mipmap: the engine resource manager's saturated RGBA texture when there is no mask, else the per-frame GetFrame body of CGraphicInfoFrame (touch the resource LRU, begin loading, force the load when the renderer blocks on loads or `force` is set) returning the frame's texture, or the saturated texture while it is still loading
// Leaf: ?Get2DAlphaMaskTexture@CEnginePrimitiveManagerMeshBase@@SIPBVCTexture@@KKAA_NPBVCGraphicDataBank@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BA9A70, 563 bytes, static __fastcall (bankIndex ecx, mipmap edx; preloading, bank, force on the
//   stack; `ret 0Ch`); `preloading` is not read. Speed TU (no pragma).
// Identity (proven): Ego_r.pdb / FableWin.pdb ?Get2DAlphaMaskTexture@CEnginePrimitiveManagerMeshBase@@SIPBVCTexture@@KKAA_NPBVCGraphicDataBank@@_N@Z
//   (Ego_r donor order GetDiffuseTexture 00a5fff0 / GetBumpTexture 00a60220 / GetReflectionTexture 00a60440 / Get2DAlphaMaskTexture
//   00a60640 = retail 0x00BA9360 / 0x00BA95D0 / 0x00BA9830 / 0x00BA9A70); the body is the parked GetReflectionTexture 0x00BA9830
//   model (2026-10-27_linux_hand683) with the frame-less result taken from the engine resource manager instead of the bank, and
//   the eight callers 0x00BA323C.. 0x00BD4AA6 are the 2D sprite / mesh managers. Catalog "_global::Get2DAlphaMaskTexture" is right
//   but for the class.
// Callees: CResource::ListRemove 0x009FBFB0 / ListInsert 0x009FBF90, CFrameData::BeginLoading 0x009FDE80, CFrameData::CFrameData(
//   const CGraphicInfoFrame*) 0x009FE380 (operator new 0x00BFEA1A, 0x44 bytes), CGraphicInfoFrame::InternalGetFrameForcedLoading
//   0x009FF6B0; globals 0x01436E80 (((CEnginePrimitiveRendererSharedData*)NEngineInternal::GPPrimitiveRenderer), BlockOnLoad +4) and 0x01436E98 (the CEngineResourceManager
//   singleton: retail +0x2ADC is SatRGBATexture -- Ego_r 14876 / engine header +0x2d0c, retail = header - 0x230 as the landed
//   BuildHWStipplePatterns 0x00B3C4B0 pins HWInverseStipplePatterns at +0x2AB4; the mask's "blank" is the all-ones texture).
// Shape: as the Reflection differ (STLport-style vector member for the double size computation; `flags = 0; if (BlockOnLoad ||
//   force) flags = 0x11;`), the frame body inlined per row because its frame-less result differs between the four siblings.
// NF46 (round 7): the 0x01436E98 stand-in CEngineResourceManager_01436e98 / g_pEngineResourceManager_01436e98 is
//   NEngineInternal::GPResourceManager (?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A) on engine/CEngineResourceManager.h;
//   +0x2ADC is read through FableWin.pdb's inline GetSatRGBATexture (opt-in _SATRGBATEXTURE, which names this row).
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
