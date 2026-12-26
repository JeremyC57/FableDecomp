// NHitLocations::CPhysicalPrimitiveSphere::GetSphereBase(const CThing&) const -- the centre of the sphere in the world
// Leaf: ?GetSphereBase@CPhysicalPrimitiveSphere@NHitLocations@@QBE?AVC3DVector@@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814C70, 156 bytes.
// Name and access: both PDBs. Callees: CDefString::operator== 0x005B3440, CDefStringTable::GetString 0x009D49B0,
//   CTCGraphicAppearance::GetDummyObject 0x004C08C0. The place of the dummy object, or of the thing when there is none.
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
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_SHARED_BASE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"

namespace NHitLocations {
C3DVector CPhysicalPrimitiveSphere::GetSphereBase(const CThing& thing) const
{
    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    C3DVector pos;
    CRightHandedSet orientation;
    bool found = false;
    if (!(BaseName == ""))
        found = thing.GetTCGraphicAppearance()->GetDummyObject(BaseName.GetString(), 0, 0, pos, orientation, 1.0f);
    if (!found)
        pos = physics->GetPosition();
    return pos;
}
}
