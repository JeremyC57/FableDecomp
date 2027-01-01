// CEnginePrimitiveManagerMeshBase::GetDiffuseTexture(const C3DMeshMaterial* material, CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >* surfaces, unsigned long mipmap, bool& preloading, const CGraphicDataBank* bank, bool force) -- the texture of a material's diffuse map frame at the wanted mipmap: the bank's blank texture when the material has no diffuse map, a composed surface texture when the composite surface map yields one, else the per-frame GetFrame body of CGraphicInfoFrame (touch the resource LRU, begin loading, force the load when the renderer blocks on loads or `force` is set) returning the frame's texture, or null with `preloading` set while it is still loading (and for a missing frame)
// Leaf: ?GetDiffuseTexture@CEnginePrimitiveManagerMeshBase@@SIPBVCTexture@@PBVC3DMeshMaterial@@PAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@KAA_NPBVCGraphicDataBank@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BA9360, 613 bytes, static __fastcall (material ecx, surfaces edx; mipmap, preloading, bank, force
//   on the stack; `ret 10h`); `preloading` is written on every frame-less path. Speed TU (no pragma).
// Identity (proven): Ego_r.pdb / FableWin.pdb ?GetDiffuseTexture@CEnginePrimitiveManagerMeshBase@@SIPBVCTexture@@PBVC3DMeshMaterial@@PAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@KAA_NPBVCGraphicDataBank@@_N@Z
//   (Ego_r donor order GetDiffuseTexture 00a5fff0 / GetDiffuseTexture 00a60220 / GetReflectionTexture 00a60440 / Get2DAlphaMaskTexture
//   00a60640 = retail 0x00BA9360 / 0x00BA95D0 / 0x00BA9830 / 0x00BA9A70); the body reads C3DMeshMaterial::DiffuseMapBankIndex (+0x10)
//   and passes `bump = false` to GetComposedTexture; the 25 callers 0x00BA4939.. 0x00BD662F are the mesh renderers. Catalog
//   "_global::GetDiffuseTexture" is right but for the class.
// Callees: CGraphicDataBank::GetBlankTexture(ETextureType) 0x009FD150 (type 0), CEnginePrimitiveManagerMeshBase::GetComposedTexture
//   0x00BEBED0 (private static __fastcall: long& index, surfaces, mipmap, bump, bank), CResource::ListRemove 0x009FBFB0 / ListInsert
//   0x009FBF90, CFrameData::BeginLoading 0x009FDE80, CFrameData::CFrameData(const CGraphicInfoFrame*) 0x009FE380 (operator new
//   0x00BFEA1A, 0x44 bytes), CGraphicInfoFrame::InternalGetFrameForcedLoading 0x009FF6B0; global 0x01436E80 (((CEnginePrimitiveRendererSharedData*)NEngineInternal::GPPrimitiveRenderer), BlockOnLoad +4).
// Shape: as the parked GetReflectionTexture 0x00BA9830 model (2026-10-27_linux_hand683: STLport-style vector member for the double
//   size computation), `long index` address-taken for GetComposedTexture (so the index lives in a stack home and is reloaded after
//   the call), `if (surfaces) { t = GetComposedTexture(..); if (t) return t; }`, `flags = 0; if (BlockOnLoad || force) flags = 0x11;`, the frame body inlined
//   per row because its frame-less result differs between the four siblings: here it is a `bool GetTexture(mipmap, flags,
//   const CTexture*& texture)` that fails on the frame-less paths, and the row ends `if (frame && frame->GetTexture(..)) return
//   texture; preloading = true; return 0;` (one preloading tail for all three failure sites, as retail; a `preloading`-writing
//   inline leaves two tails, 617 v 613).
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
