// NHitLocations::CPhysicalPrimitiveMesh::GetFirstIntersectionWithFiniteLine(const CThing&, const C3DVector&, const C3DVector&, C3DVector&, C3DVector&, float) const -- test the bounding sphere, then the physics mesh of the thing
// Leaf: ?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@1AAV4@2M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815070, 398 bytes, slot 7 of the class table 0x0125B9B0.
// Name and access: both PDBs. Callees: GetBoundingSphere through slot 11, NBBBMaths::CSphere::GetFirstIntersectionWithFiniteLine 0x00A58790,
//   CTCPhysicsBase::GetPhysicsMeshObject 0x006B0850, ~CPhysicsMeshObject 0x00A127D0.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATRADIUS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CSPHERE_INLINE_CTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSphere.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
bool CPhysicalPrimitiveMesh::GetFirstIntersectionWithFiniteLine(
    const CThing& thing, const C3DVector& from, const C3DVector& to,
    C3DVector& outPosition, C3DVector& outNormal, float unused) const
{
    C3DVector line = to - from;
    if (!(line.GetSquaredMagnitude() >
          DELTA_NOTIONAL_ZERO *
          DELTA_NOTIONAL_ZERO))
        return false;

    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    if (!physics || !physics->GetPhysicsMeshInfo())
        return false;

    C3DVector center;
    float radius;
    GetBoundingSphere(thing, center, radius);
    C3DVector dummyPosition;
    C3DVector dummyNormal;
    if (!NBBBMaths::CSphere(center,radius).GetFirstIntersectionWithFiniteLine(from, to,
                                                    dummyPosition, dummyNormal))
        return false;

    CPhysicsMeshObject mesh = physics->GetPhysicsMeshObject();
    CMeshIntersectionData hit;
    if (mesh.GetPointIntersectionFromTo(from, to, hit)) {
        outPosition = hit.IntersectionPosition;
        outNormal = hit.Normal * -1.0f;
        return true;
    }
    return false;
}
}
