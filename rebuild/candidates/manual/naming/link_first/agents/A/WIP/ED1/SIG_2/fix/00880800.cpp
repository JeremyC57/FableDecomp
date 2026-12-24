// Leaf: ?HasCollidedWithThingAt@CTCPhysicsBase@@UBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z
// CTCPhysicsBase::HasCollidedWithThingAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const -- a body with a physics mesh never collides here; otherwise the sphere/sphere test
// Retail: Fable.exe (TLC, VC7.1) @ 0x00880800, 52 bytes, CTCPhysicsBase vtable slot 91.
// Callees: virtual slot 93 (+0x174, GetPhysicsMeshInfo) on the OTHER body, CTCPhysicsBase::HasSphereSphereCollidedAt @ 0x008803E0.
// Naming: Ego_r + FableWin have this name for slot 91; class, slots and the callee come from engine/CTCPhysicsBase.h.
// Shape: `if (info) return false;` (an `xor al,al` exit with its own epilogue) then the forwarded call; bool result.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SPHERESPHERE
#include "engine/CTCPhysicsBase.h"

bool CTCPhysicsBase::HasCollidedWithThingAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const
{
    if (other.GetPhysicsMeshInfo())
        return false;
    return HasSphereSphereCollidedAt(other, pos, response);
}
