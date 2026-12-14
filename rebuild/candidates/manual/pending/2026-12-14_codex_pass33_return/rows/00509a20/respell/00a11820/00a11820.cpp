// Leaf: ?GetAllHelperPointNames@CPhysicsMeshObject@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#include "engine/C2DLineF.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"

void CPhysicsMeshObject::GetAllHelperPointNames(std::vector<CCharString>& names) const
{
    Mesh->GetAllHelperPointNames(names);
}
