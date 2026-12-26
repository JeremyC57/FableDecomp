// NHitLocations::CPhysicalPrimitiveSphere::IsPosInside(const CThing&, const C3DVector&) const -- is the position inside the sphere at its place in the world
// Leaf: ?IsPosInside@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814E10, 140 bytes, slot 9 of the class table 0x0125B9FC.
// Name and access: both PDBs. Callees: GetSphereBase 0x00814C70, CThingCreatureBase::GetCombatRadius 0x00661F90.
// GetSphereRadius is expanded here; true and false have an exit each.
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
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"

namespace NHitLocations {
bool CPhysicalPrimitiveSphere::IsPosInside(const CThing& thing, const C3DVector& pos) const
{
    C3DVector centre = GetSphereBase(thing);
    float radius = GetSphereRadius(thing);
    float dx = pos.X - centre.X;
    float dy = pos.Y - centre.Y;
    float dz = pos.Z - centre.Z;
    if (dx * dx + dy * dy + dz * dz < radius * radius)
        return true;
    return false;
}
}
