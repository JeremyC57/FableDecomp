// CEnginePrimitiveManagerStaticMeshesBase::RenderMeshPrimitiveBlocksIndexBuffer(C3DPrimitive2& mesh_primitive, const C3DTextureStages& texture_stages) -- draw every static block that is not flagged DegenerateTriangles through the primitive's index buffer, first binding the block's diffuse texture (change flag 1) and bump texture (change flag 2, when the bump stage is in use)
// Leaf: ?RenderMeshPrimitiveBlocksIndexBuffer@CEnginePrimitiveManagerStaticMeshesBase@@CIXAAVC3DPrimitive2@@ABVC3DTextureStages@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9E5B0, 402 bytes (extent 0x00B9E5B0..0x00B9E741 `ret`), private static __fastcall (mesh_primitive ecx,
//   texture_stages edx).
// Identity: Ego_r.pdb / FableWin.pdb ?RenderMeshPrimitiveBlocksIndexBuffer@CEnginePrimitiveManagerStaticMeshesBase@@CIXAAVC3DPrimitive2@@
//   ABVC3DTextureStages@@@Z (FableWin 02e9fba0); caller: the inline RenderMeshPrimitiveBlocks expanded in RenderMeshPrimitive 0x00BA5260.
// Callees: AttachTextureToStage (inline, CRenderManagerCore), the six-argument CShaderRenderManager::DrawBuffersIndexed (inline;
//   SetIndices, RealiseRenderState 0x00A058C0, DrawIndexedPrimitive). FableWin accessors CBaseBlock::GetDegenerateTriangles /
//   GetChangeFlags / GetStartIndex / GetPrimitiveCount / GetPrimitiveType (opt-in FABLE_RETAIL_STATICBLOCKS_ORIGINAL_ACCESSORS_BLOCKDRAW)
//   and C3DPrimitive2::GetVertexCount (existing FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS): the draw arguments go straight into the call
//   (named locals or the plain VertexCount field read give other register choices: DIFFER 403v402 / 402v402).
// Same retail TU as RenderMeshPrimitive 0x00BA5260 (whose row source carries this body).
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
