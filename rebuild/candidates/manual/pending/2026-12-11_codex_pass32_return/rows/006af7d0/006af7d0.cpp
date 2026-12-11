// Leaf: ?ImpulseRespondToCollision@CTCPhysicsBase@@IBEXABVCPhysicsCollideResponse@@AAVC3DVector@@@Z
// Flags: /O2 /Oy /W3
// FableWin 0246FCD0 constructs all three coordinates with Dot and uses Cross twice.
// Bracket: retaining the X and Z difference groups together with the three leading products
// matches both inline Cross operations and their independent 00C25860 standalone owner.
#define FABLE_RETAIL_C3DVECTOR_CROSS_GROUP_LEADING_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
// CTCPhysicsBase::ImpulseRespondToCollision(const CPhysicsCollideResponse&, C3DVector&) const -- remove motion into an impact plane
// Leaf: ?ImpulseRespondToCollision@CTCPhysicsBase@@IBEXABVCPhysicsCollideResponse@@AAVC3DVector@@@Z
// Retail: 0x006AF7D0, 612 bytes, const thiscall.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE_COLLISION
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#include "fable_string.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsCollideResponse.h"

namespace NGlobalConsole { extern bool GJossTestPhysics; }

void CTCPhysicsBase::ImpulseRespondToCollision(const CPhysicsCollideResponse& response_info, C3DVector& current_velocity) const
{
    if (NGlobalConsole::GJossTestPhysics) {
        C3DVector ax_z = response_info.CollideNormal;
        C3DVector ax_x = ax_z.Cross(ax_z.Y > ax_z.Z ? C3DVector(0.0f, 0.0f, 1.0f) : C3DVector(0.0f, 1.0f, 0.0f));
        ax_x.AccurateNormalise();
        C3DVector ax_y = ax_z.Cross(ax_x);
        ax_y.AccurateNormalise();
        C3DVector velocity_in_new_coords(ax_z.Dot(current_velocity), ax_x.Dot(current_velocity), ax_y.Dot(current_velocity));
        if (velocity_in_new_coords.X < 0.0f)
            velocity_in_new_coords.X = 0.0f;
        current_velocity = ax_z * velocity_in_new_coords.X + ax_x * velocity_in_new_coords.Y + ax_y * velocity_in_new_coords.Z;
    } else {
        float dot = response_info.CollideNormal.X * current_velocity.X + response_info.CollideNormal.Y * current_velocity.Y + response_info.CollideNormal.Z * current_velocity.Z;
        current_velocity -= response_info.CollideNormal * dot;
    }
}
