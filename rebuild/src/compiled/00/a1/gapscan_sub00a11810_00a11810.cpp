// CPhysicsMeshObject::GetAllDummyObjectNames(std::vector<CCharString>&) const -- forward to the mesh
// Leaf: ?GetAllDummyObjectNames@CPhysicsMeshObject@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A11810.
// Name: both PDBs; the sibling GetNoDummyObjects 0x00A11800 has the same shape. Callee: CPhysicsMesh::GetAllDummyObjectNames 0x00A6D090.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_GETNOHELPERS
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_GETALLDUMMYOBJECTNAMES
#define FABLE_RETAIL_CPHYSICSMESH_GETNOHELPERS
#define FABLE_RETAIL_CPHYSICSMESH_GETALLDUMMYOBJECTNAMES
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#include "engine/C2DLineF.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"

void CPhysicsMeshObject::GetAllDummyObjectNames(std::vector<CCharString>& names) const
{
    Mesh->GetAllDummyObjectNames(names);
}
