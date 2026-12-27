// NHitLocations::CPhysicalPrimitiveCylinder::GetFirstIntersectionWithTriangle(const CThing&, const std::vector<C3DVector>&, C3DVector&, C3DVector&, float) const -- test the cylinder at its place in the world
// Leaf: ?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveCylinder@NHitLocations@@UBE_NABVCThing@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815C40, 153 bytes, slot 8 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callees: GetCylinderBaseAndTop 0x008158D0, CThingCreatureBase::GetCombatRadius 0x00661F90,
//   NBBBMaths::CCylinder::GetFirstIntersectionWithTriangle 0x00A593F0. GetCylinderRadius is expanded here; the last parameter is not used.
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
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CDefString.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"
#include "engine/NBBBMaths_CCylinder.h"

namespace NHitLocations {
bool CPhysicalPrimitiveCylinder::GetFirstIntersectionWithTriangle(const CThing& thing, const std::vector<C3DVector>& triangle,
    C3DVector& position, C3DVector& normal, float) const
{
    C3DVector base;
    C3DVector top;
    GetCylinderBaseAndTop(thing, base, top);
    NBBBMaths::CCylinder cylinder(base, top, GetCylinderRadius(thing));
    return cylinder.GetFirstIntersectionWithTriangle(triangle, position, normal);
}
}
