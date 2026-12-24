// CTCPhysicsBase::IsGravityEnabled() const -- whether the physics def's mass is greater than zero
// Leaf: ?IsGravityEnabled@CTCPhysicsBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B14B0, 28 bytes, slot 39 of the CTCPhysicsBase class table. No callees.
// Name: Ego_r.pdb and FableWin.pdb. The row was landed as HasPositiveMass, a made-up name.
// Layout: engine/CTCPhysicsBase.h (PhysicsDef +0x38), engine/CPhysicsDef.h (Mass +0x38).
// Shape: `fcomp [zero] ; test ah,41h ; jne` = `value > zero`; both exits load the whole register.
// Naming wave 18: the shared const float at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CTCPhysicsBase.h"

extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C

bool CTCPhysicsBase::IsGravityEnabled() const
{
    return PhysicsDef->Mass > DELTA_NOTIONAL_ZERO;
}
