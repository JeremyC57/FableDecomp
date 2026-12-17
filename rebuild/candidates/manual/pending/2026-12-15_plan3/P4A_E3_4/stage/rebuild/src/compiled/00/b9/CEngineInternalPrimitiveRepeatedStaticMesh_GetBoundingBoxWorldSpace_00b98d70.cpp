// CEngineInternalPrimitiveRepeatedStaticMesh::GetBoundingBoxWorldSpace(C3DBoundingBox&): vftable slot of CEngineInternalPrimitiveRepeatedStaticMesh (retail RTTI);
// copies BoundingBox (+0x58) out and answers true.
// Leaf: ?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NAAVC3DBoundingBox@@@Z
// Naming (PLAN5 agent A, E3): was a stand-in member (?M@C_00b98d70@@QAEEPAUP_00b98d70@@@Z) on a local model; now the override declared in
// engine/CEngineInternalPrimitiveRepeatedStaticMesh.h behind FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_BOUNDS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_BOUNDS
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"

bool CEngineInternalPrimitiveRepeatedStaticMesh::GetBoundingBoxWorldSpace(C3DBoundingBox& box)
{
    box = BoundingBox;
    return true;
}
