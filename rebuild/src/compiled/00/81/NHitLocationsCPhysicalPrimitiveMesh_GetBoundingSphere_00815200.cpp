// NHitLocations::CPhysicalPrimitiveMesh::GetBoundingSphere(const CThing&, C3DVector&, float&) const -- the bounding sphere of the thing's physics
// Leaf: ?GetBoundingSphere@CPhysicalPrimitiveMesh@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815200, 25 bytes, slot 11 of the class table 0x0125B9B0.
// Name and access: both PDBs. Callee: CTCPhysicsBase::GetBoundingInfo 0x006AF640.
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
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
void CPhysicalPrimitiveMesh::GetBoundingSphere(const CThing& thing, C3DVector& centre, float& radius) const
{
    thing.GetPhysicsTC()->GetBoundingInfo(centre, radius);
}
}
