// CTCPhysicsBase::IsPhysicsMeshTypeMesh() const
// Leaf: ?IsPhysicsMeshTypeMesh@CTCPhysicsBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AFD30.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_ISPHYSICSMESHTYPEMESH_ONE
#include "engine/CTCPhysicsBase.h"

bool CTCPhysicsBase::IsPhysicsMeshTypeMesh() const
{
    return GetPhysicsMeshInfo() != 0;
}
