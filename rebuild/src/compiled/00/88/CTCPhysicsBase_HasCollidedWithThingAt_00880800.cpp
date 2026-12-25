// CTCPhysicsBase::HasCollidedWithThingAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const -- a body with a physics mesh never collides here; otherwise the sphere test
// Leaf: ?HasCollidedWithThingAt@CTCPhysicsBase@@UBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z
// Name: slot 91 of the class table 0x0125D2C4, Ego_r.pdb and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00880800, 52 bytes. Callees: slot 93 (+0x174, GetPhysicsMeshInfo) of the OTHER body, CTCPhysicsBase::HasSphereSphereCollidedAt 0x008803E0.
// Shape: `if (info) return false;` (an `xor al,al` exit with its own epilogue), then the forwarded call.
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
