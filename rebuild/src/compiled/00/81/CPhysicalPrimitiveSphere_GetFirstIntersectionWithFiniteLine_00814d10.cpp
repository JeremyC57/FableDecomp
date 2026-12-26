// NHitLocations::CPhysicalPrimitiveSphere::GetFirstIntersectionWithFiniteLine(const CThing&, const C3DVector&, const C3DVector&, C3DVector&, C3DVector&, float) const -- test the sphere at its place in the world
// Leaf: ?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@1AAV4@2M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814D10, 127 bytes, slot 7 of the class table 0x0125B9FC.
// Name and access: both PDBs. Callees: GetSphereBase 0x00814C70, CThingCreatureBase::GetCombatRadius 0x00661F90,
//   NBBBMaths::CSphere::GetFirstIntersectionWithFiniteLine 0x00A58790. GetSphereRadius is expanded here; the last parameter is not used.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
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
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_SHARED_BASE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#define FABLE_RETAIL_CSPHERE_INLINE_CTOR
#define FABLE_RETAIL_CSPHERE_TRIANGLE
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"
#include "engine/CSphere.h"

namespace NHitLocations {
bool CPhysicalPrimitiveSphere::GetFirstIntersectionWithFiniteLine(const CThing& thing, const C3DVector& start, const C3DVector& end,
    C3DVector& position, C3DVector& normal, float) const
{
    C3DVector centre = GetSphereBase(thing);
    NBBBMaths::CSphere sphere(centre, GetSphereRadius(thing));
    return sphere.GetFirstIntersectionWithFiniteLine(start, end, position, normal);
}
}
