// CEngineInternalPrimitiveMorphedStaticMesh::Update(const CEnginePrimitive& primitive, unsigned long flags) -- the base class's Update, then the morph data of the primitive: composite surfaces and hidden materials
// Leaf: ?Update@CEngineInternalPrimitiveMorphedStaticMesh@@UAEXABVCEnginePrimitive@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9E570.
// Identity: slot 5 of CEngineInternalPrimitiveMorphedStaticMesh's vftable 0x012A51B4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CEngineInternalPrimitiveStaticMesh::Update 0x00B9D8E0, CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0, SetHiddenMaterials 0x00BEBE90.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMORPHEDSTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_SETHIDDENMATERIALS
#define FABLE_RETAIL_CENGINEPRIMITIVESTATICMESH_PASS22
#define FABLE_RETAIL_CENGINEPRIMITIVEMORPHEDSTATICMESH_EYEDRAW_PASS24
#include "engine/CEngineTextureMorph.h"
#include "engine/CEngineInternalPrimitiveMorphedStaticMesh.h"
#include "engine/CEnginePrimitiveMorphedStaticMesh.h"
void CEngineInternalPrimitiveMorphedStaticMesh::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const CEnginePrimitiveMorphedStaticMesh& morphed = static_cast<const CEnginePrimitiveMorphedStaticMesh&>(primitive);
    EnginePrimitiveFlags = flags;
    CEngineInternalPrimitiveStaticMesh::Update(primitive, flags);
    Morph.InitialiseCompositeSurfaces(morphed.TextureMorphs);
    Morph.SetHiddenMaterials(morphed.HiddenMaterialNames);
}
