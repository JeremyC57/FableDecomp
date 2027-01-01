// CEnginePrimitiveManagerStaticMeshesBase::SetupStaticBlocksNoMorph(C3DPrimitive2& primitive, const C3DMesh2& mesh, C3DTextureStages& stages, long level, const CGraphicDataBank* bank, bool load) -- resolve the diffuse / bump textures of a static mesh primitive's blocks: block 0 always (per active texture stage), later blocks only where their change flags say the texture changes (a changed diffuse with no diffuse stage marks failure); then invalidate the recorded frame and return true when nothing failed
// Leaf: ?SetupStaticBlocksNoMorph@CEnginePrimitiveManagerStaticMeshesBase@@SI_NAAVC3DPrimitive2@@ABVC3DMesh2@@AAVC3DTextureStages@@JPBVCGraphicDataBank@@_N@Z
// Retail: 0x00BA48F0, 324 bytes, static fast call.
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
