// CEnginePrimitiveManagerStaticMeshesBase::SetupStaticBlocks(C3DPrimitive2& mesh_prim, CEngineInternalPrimitiveStaticMesh& prim,
//   C3DTextureStages& stages, const C3DMeshMaterial* material, CVectorMap<long,CCompositeSurfaceInfo,...>* composite_surfaces,
//   long mipmap_level, bool* already_set_up) -- give every static block of a mesh primitive its diffuse / bump textures for this pass:
//   blank textures when the stages ask for them, nothing when the bank frame and the recorded stages show they are already set, else the
//   first block's from the material and every later block whose change flags say so from its own material; false if a texture failed
// Leaf: ?SetupStaticBlocks@CEnginePrimitiveManagerStaticMeshesBase@@AAE_NAAVC3DPrimitive2@@AAVCEngineInternalPrimitiveStaticMesh@@AAVC3DTextureStages@@PBVC3DMeshMaterial@@PAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@JPA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BA50A0, 441 bytes (`ret 1Ch`), private thiscall. Caller: RenderMeshPrimitive 0x00BA5260 (landed).
// Identity: Ego_r.pdb ?SetupStaticBlocks@CEnginePrimitiveManagerStaticMeshesBase@@AAE_N...@Z (0x00A5B8F0; SetupStaticBlocksBlankTextures is Ego_r
//   0x00A5A8A0, retail 0x00BA4A40).
// Callees: SetupStaticBlocksBlankTextures 0x00BA4A40, CEnginePrimitiveManagerMeshBase::GetDiffuseTexture 0x00BA9360 (twice) / GetBumpTexture
//   0x00BA95D0 (twice) (fastcall statics, out of line; their bodies are kept visible here as in the retail TU); the rest is inline.
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
