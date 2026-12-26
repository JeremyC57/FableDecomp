// NHitLocations::CPhysicalPrimitiveCylinder::GetBoundingSphere(const CThing&, C3DVector&, float&) const -- the middle of the axis, and half its diagonal
// Leaf: ?GetBoundingSphere@CPhysicalPrimitiveCylinder@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815AA0, 256 bytes, slot 11 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callees: GetCylinderBaseAndTop 0x008158D0, CThingCreatureBase::GetCombatRadius 0x00661F90.
// GetCylinderHeight and GetCylinderRadius are expanded here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATRADIUS
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_HEIGHT
#include "math.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

#pragma intrinsic(sqrt)
namespace NHitLocations {
void CPhysicalPrimitiveCylinder::GetBoundingSphere(const CThing& thing, C3DVector& centre, float& radius) const
{
    C3DVector base;
    {
        C3DVector top;
        GetCylinderBaseAndTop(thing, base, top);
        centre = (base + top) * 0.5f;
    }
    float halfHeight = GetCylinderHeight(thing) * 0.5f;
    float cylinderRadius = GetCylinderRadius(thing);
    radius = (float)sqrt(cylinderRadius * cylinderRadius + halfHeight * halfHeight);
}
}
