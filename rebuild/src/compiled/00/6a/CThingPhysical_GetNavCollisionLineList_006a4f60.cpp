// CThingPhysical::GetNavCollisionLineList(std::vector<C2DLineF>&, long) const -- fills the caller's nav collision line list from the thing's physics mesh
// Leaf: ?GetNavCollisionLineList@CThingPhysical@@QBEXAAV?$vector@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@J@Z
// Retail: Fable.exe 0x006A4F60, 73 bytes.
// Callees: CTCPhysicsBase vtable slot 93 (+0x174, mesh parameters), CTCPhysicsBase::GetPhysicsMeshObject
// 0x006B0850 (0x40-byte CPhysicsMeshObject by hidden pointer), CPhysicsMeshObject::GetNavigationLineList
// 0x00A12D20 (two arguments, the second selects the mesh lines), ~CPhysicsMeshObject 0x00A127D0.
// PhysicsTC is CThing +0x60 in retail (PDB +0x70).
// C32X k1 respell (2026-12-12): the PDB signatures (Ego_r / FableWin): this owner is
//   ?GetNavCollisionLineList@CThingPhysical@@QBEXAAV?$vector@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@J@Z (const, the
//   out list is a std::vector<C2DLineF>&) and the callee 0x00A12D20 is CPhysicsMeshObject::GetNavigationLineList (const, same
//   arguments), the name the Codex row 0x00A12D20 defines (was the descriptive BuildCollisionLines(SCollisionLineList*, long)).
// Shape: unlike 0x006A4F10 the member is re-read for every use through an inline accessor (which loads
// it straight into ecx for the null test); the mesh object is a named local destroyed at the end of the if body.
// C32X k1 (2026-12-12): the row-local CThingPhysical / CTCPhysicsBase / CPhysicsMeshObject models replaced by the shared headers
//   (the define set of the landed 0x00875F00 NCameraModes::CTools::GetMeshExtent, which makes the same slot-93 GetPhysicsMeshInfo
//   test and by-value GetPhysicsMeshObject call); the object is identical to the landed one apart from the respelt names.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31        // CThingPhysical::GetNavCollisionLineList declaration
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31          // CPhysicsMeshObject::GetNavigationLineList declaration
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DLineF.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"

void CThingPhysical::GetNavCollisionLineList(std::vector<C2DLineF>& lines, long layer) const
{
    if (GetPhysicsTC() && GetPhysicsTC()->GetPhysicsMeshInfo())
    {
        CPhysicsMeshObject mesh = GetPhysicsTC()->GetPhysicsMeshObject();
        mesh.GetNavigationLineList(lines, layer);
    }
}
