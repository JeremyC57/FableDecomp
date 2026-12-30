// CTCPhysicsBase::IsPhysicsMeshTypeCylinder() const
// Leaf: ?IsPhysicsMeshTypeCylinder@CTCPhysicsBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B0170.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"

bool CTCPhysicsBase::IsPhysicsMeshTypeCylinder() const
{
    if (GetPhysicsMeshInfo() == 0 && (ParentThing->GetTypeFlags() & 8))
        return true;
    return false;
}
