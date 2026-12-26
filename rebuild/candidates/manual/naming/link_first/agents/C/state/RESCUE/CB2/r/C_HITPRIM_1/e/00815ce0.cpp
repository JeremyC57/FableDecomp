// NHitLocations::CPhysicalPrimitiveCylinder::IsPosInside(const CThing&, const C3DVector&) const -- is the position inside the cylinder at its place in the world
// Leaf: ?IsPosInside@CPhysicalPrimitiveCylinder@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815CE0, 409 bytes, slot 9 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callees: GetCylinderBaseAndTop 0x008158D0, CThingCreatureBase::GetCombatRadius 0x00661F90.
// GetCylinderRadius is expanded here.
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
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_ZYX
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_ZYX
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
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
bool CPhysicalPrimitiveCylinder::IsPosInside(const CThing& thing, const C3DVector& pos) const
{
    C3DVector base, top;
    GetCylinderBaseAndTop(thing, base, top);
    float radius = GetCylinderRadius(thing);
    C3DVector axis = top - base;
    float length = axis.GetAccurateMagnitude();
    if (length > DELTA_NOTIONAL_ZERO)
        axis *= 1.0f / length;
    C3DVector offset = pos - base;
    float along = offset.Dot(axis);
    if (-DELTA_NOTIONAL_ZERO < along && along < DELTA_NOTIONAL_ZERO + length) {
        offset -= axis * along;
        float limit = DELTA_NOTIONAL_ZERO + radius;
        if (offset.GetSquaredMagnitude() < limit * limit)
            return true;
    }
    return false;
}
}
