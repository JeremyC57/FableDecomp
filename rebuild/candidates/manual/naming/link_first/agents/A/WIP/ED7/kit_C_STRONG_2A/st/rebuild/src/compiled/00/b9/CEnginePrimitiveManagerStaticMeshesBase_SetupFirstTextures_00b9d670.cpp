// CEnginePrimitiveManagerStaticMeshesBase::SetupFirstTextures(C3DPrimitive2& primitive, C3DTextureStages& textureStages) -- bind the first static block's diffuse and bump textures to the stages the material uses (a stage of -1 is skipped), through the render core's cached SetTexture
// Leaf: ?SetupFirstTextures@CEnginePrimitiveManagerStaticMeshesBase@@SIXAAVC3DPrimitive2@@AAVC3DTextureStages@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9D670, 179 bytes, static __fastcall (primitive ecx, textureStages edx), `ret`.
// Identity: Ego_r.pdb ?SetupFirstTextures@CEnginePrimitiveManagerStaticMeshesBase@@SIXAAVC3DPrimitive2@@AAVC3DTextureStages@@@Z;
//   callers CEngineBillboardGenerator::RenderBillboard 0x00B8C033, CEnginePrimitiveManagerStaticMeshesBase::
//   RenderMeshPrimitive 0x00BA5E8F and ::RenderPrimitiveToShadowBuffer 0x00BA6CA1. Catalog name agrees.
// Callees: IDirect3DDevice9::SetTexture (vtable slot 65, +0x104) through the inline CRenderManagerCore::SetTexture.
// Layout: C3DPrimitive2::StaticBlocks at retail +0x44 (Ego_r +0x48, less 4 for the 12-byte ClothPrimitives CArray);
//   CStaticBlock (Ego_r.pdb) DiffuseTexture +0x14, BumpTexture +0x18; CTexture::PD3DTexture +0; C3DTextureStages
//   {DiffuseTextureStage, BumpTextureStage, UseBlankTextures}; NEngineInternal::GPRenderManager 0x01436E18 (CurrentTextures +0x3D00,
//   NumTextureStagesUsed +0x3CB8, PD3DDevice +0x3CF0) as in the landed CEngine::Uninitialise 0x00B25D80.
// Shape: two inlined cached SetTexture calls (the core pointer re-read after each device call); each texture is
//   `texture ? texture->PD3DTexture : 0` inside a __forceinline CRenderManagerCore::SetTexture(long, const CTexture*)
//   overload (the landed 0x00BA7DB0 device) with the -1 stage tests outside it: that loads NEngineInternal::GPRenderManager at entry
//   and names block/stages ebx/ebp as retail; the select written in this body loads the core after it.
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
