// CEnginePrimitiveManagerStaticMeshesBase::RenderMeshPrimitiveBlocksDegenerateTriangles(C3DPrimitive2& primitive, const C3DTextureStages& textureStages) -- unbind the material's diffuse / bump texture stages, then draw every static block flagged DegenerateTriangles of the mesh primitive through its index buffer (strip or list)
// Leaf: ?RenderMeshPrimitiveBlocksDegenerateTriangles@CEnginePrimitiveManagerStaticMeshesBase@@CIXAAVC3DPrimitive2@@ABVC3DTextureStages@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9E750, 361 bytes, private static __fastcall (primitive ecx, textureStages edx),
//   plain `ret`.
// Identity (proven): the Ego_r.pdb and FableWin.pdb name sets both carry
//   ?RenderMeshPrimitiveBlocksDegenerateTriangles@CEnginePrimitiveManagerStaticMeshesBase@@CIXAAVC3DPrimitive2@@ABVC3DTextureStages@@@Z,
//   and the landed caller RenderMeshPrimitiveBlocks 0x00BA1110 binds this address to it (its other caller is 0x00BA60FE);
//   donor order IndexBuffer (0x00B9E5B0) then DegenerateTriangles matches retail. Manifest label correct.
// Callees: IDirect3DDevice9::SetTexture (+0x104, through the inline CRenderManagerCore texture cache), ::SetIndices
//   (+0x1A0), ::DrawIndexedPrimitive (+0x148); CRenderStateManager::RealiseRenderState 0x00A058C0.
// Globals: NEngineInternal::GPRenderManager 0x01436E18 (CurrentTextures +0x3D00, NumTextureStagesUsed +0x3CB8, PD3DDevice +0x3CF0;
//   the spelling of the landed SetupFirstTextures 0x00B9D670 / CEngine::Uninitialise 0x00B25D80);
//   NEngineInternal::GPShaderRenderManager 0x01436E14 (RenderManager +0x1D0, D3DDevice +0x1D4, as the landed DrawBuffersIndexed 0x00BA7DB0).
// Layout: C3DPrimitive2 (Ego_r.pdb, retail offsets 4 lower past the 12-byte ClothPrimitives CArray): IndexBuffer +0x34,
//   StaticBlockCount +0x40, StaticBlocks +0x44 (CStaticBlock, 0x20 bytes, base N3DPrimitive::CBaseBlock {PrimitiveCount,
//   StartIndex, IsStrip, DegenerateTriangles, ChangeFlags}), VertexCount +0x58.
// Shape: the two stage unbinds are CRenderManagerCore::AttachTextureToStage(stage, 0) inlined (core pointer re-read after
//   each device call); the block draw is the inline six-argument CShaderRenderManager::DrawBuffersIndexed (SetIndices,
//   the -1 type default from the index buffer, RealiseRenderState, DrawIndexedPrimitive) with IsStrip ? strip : list.
//   The block count is read once into a local (retail's count-down loop and the primitive spilled from edi); the draw
//   arguments are named locals in the order primitiveCount, startIndex, vertexCount (that order puts PrimitiveCount in
//   ebx and spills StartIndex / VertexCount as retail does; the direct-argument form swaps them).
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
