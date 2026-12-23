// CEngineInternalPrimitiveMorphedAnimatedMesh::Update(const CEnginePrimitive& primitive, unsigned long flags) -- the base class's Update, then the morph data of the primitive: texture decals, composite surfaces and hidden materials
// Leaf: ?Update@CEngineInternalPrimitiveMorphedAnimatedMesh@@UAEXABVCEnginePrimitive@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD2B70.
// Identity: slot 5 of CEngineInternalPrimitiveMorphedAnimatedMesh's vftable 0x012A7C04 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CEngineInternalPrimitiveAnimatedMesh::Update 0x00BD2920, CEngineInternalPrimitiveMorphInfo::InitialiseTextureDecals 0x00BECDE0, InitialiseCompositeSurfaces 0x00BECBA0, SetHiddenMaterials 0x00BEBE90.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMORPHEDANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_SETHIDDENMATERIALS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_DECALS_PASS26
#include "engine/CEngineTextureMorph.h"
#include "engine/CEngineInternalPrimitiveMorphedAnimatedMesh.h"
#include "engine/CEnginePrimitiveAnimatingMesh.h"
void CEngineInternalPrimitiveMorphedAnimatedMesh::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const CEnginePrimitiveMorphedAnimatingMesh& morphed = static_cast<const CEnginePrimitiveMorphedAnimatingMesh&>(primitive);
    CEngineInternalPrimitiveAnimatedMesh::Update(primitive, flags);
    Morph.InitialiseTextureDecals(morphed.TextureDecals);
    Morph.InitialiseCompositeSurfaces(morphed.TextureMorphs);
    Morph.SetHiddenMaterials(morphed.HiddenMaterialNames);
}
