// CEngineInternalPrimitive2DMorphedAnimatedMesh::Update(const CEnginePrimitive& primitive, unsigned long flags) -- the base class's Update, then the morph data of the primitive: composite surfaces and hidden materials
// Leaf: ?Update@CEngineInternalPrimitive2DMorphedAnimatedMesh@@UAEXABVCEnginePrimitive@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD2D50.
// Identity: slot 5 of CEngineInternalPrimitive2DMorphedAnimatedMesh's vftable 0x012A7ADC and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CEngineInternalPrimitive2DAnimatedMesh::Update 0x00BD2BC0, CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0, SetHiddenMaterials 0x00BEBE90.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DMORPHEDANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_SETHIDDENMATERIALS
#include "engine/CEngineTextureMorph.h"
#include "engine/CEngineInternalPrimitive2DMorphedAnimatedMesh.h"
#include "engine/CEnginePrimitive2DMorphedAnimatingMesh.h"
void CEngineInternalPrimitive2DMorphedAnimatedMesh::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const CEnginePrimitive2DMorphedAnimatingMesh& morphed = static_cast<const CEnginePrimitive2DMorphedAnimatingMesh&>(primitive);
    CEngineInternalPrimitive2DAnimatedMesh::Update(primitive, flags);
    Morph.InitialiseCompositeSurfaces(morphed.TextureMorphs);
    Morph.SetHiddenMaterials(morphed.HiddenMaterialNames);
}
