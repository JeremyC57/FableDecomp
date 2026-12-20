// long CPhysicsMeshObject::GetNoDummyObjects(const CCharString&) const -- the Mesh's GetNoDummyObjects for the named mesh part (forwards to CPhysicsMesh::GetNoDummyObjects)
// Leaf: ?GetNoDummyObjects@CPhysicsMeshObject@@QBEJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A11800, `mov ecx,[ecx+4] ; jmp 0x00A6C5F0` (the Mesh's object, then CPhysicsMesh::GetNoDummyObjects, landed).
// Name evidence: Ego_r.pdb 0x00B7F2A0 + FableWin.pdb 0x031D1960 ?GetNoDummyObjects@CPhysicsMeshObject@@QBEJABVCCharString@@@Z; Ego_r donor order
//   GetNoHelperPoints 0x00B7F1F0 / GetHelperPointPositionStatic 0x00B7F200 / GetNoDummyObjects 0x00B7F2A0 / GetAllDummyObjectNames 0x00B7F2B0 /
//   GetAllHelperPointNames 0x00B7F2C0 = retail 0x00A11750 / 0x00A11760 (landed) / 0x00A11800 / 0x00A11810 / 0x00A11820 (landed), the same gaps;
//   the callee is the same-named CPhysicsMesh method (Ego_r 0x00B4D9F0). Was the shared stand-in ?Run@T@@QAEXXZ (local T / Sub models: group-1 collision).
//   Form and include set: the landed sibling forwarder 0x00A11820 CPhysicsMeshObject::GetAllHelperPointNames.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_GETNOHELPERS
#define FABLE_RETAIL_CPHYSICSMESH_GETNOHELPERS
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#include "engine/C2DLineF.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"

long CPhysicsMeshObject::GetNoDummyObjects(const CCharString& name) const
{
    return Mesh->GetNoDummyObjects(name);
}
