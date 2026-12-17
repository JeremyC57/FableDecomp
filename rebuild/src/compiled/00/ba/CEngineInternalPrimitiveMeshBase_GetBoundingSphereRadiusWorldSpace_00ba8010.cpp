// CEngineInternalPrimitiveMeshBase::GetBoundingSphereRadiusWorldSpace(float&): vftable slot of CEngineInternalPrimitiveMeshBase (retail RTTI);
// the mesh's safe bounding radius (C3DMeshInfo +0x38) times Scale (+0x58), answers true.
// Leaf: ?GetBoundingSphereRadiusWorldSpace@CEngineInternalPrimitiveMeshBase@@UAE_NAAM@Z
// Naming (PLAN5 agent A, E3): was a stand-in member (?GetR@CEngineInternalPrimitiveMeshBase@@QAE_NPAM@Z) on a local model; now the override
// declared in engine/CEngineInternalPrimitiveMeshBase.h behind FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETBOUNDINGSPHERERADIUSWORLDSPACE.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETBOUNDINGSPHERERADIUSWORLDSPACE
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_SAFEBOUNDINGRADIUS
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DMeshInfo.h"
#include "engine/CEngineInternalPrimitiveMeshBase.h"

bool CEngineInternalPrimitiveMeshBase::GetBoundingSphereRadiusWorldSpace(float& radius)
{
    radius = MeshInfo->GetSafeBoundingRadius() * Scale;
    return true;
}
