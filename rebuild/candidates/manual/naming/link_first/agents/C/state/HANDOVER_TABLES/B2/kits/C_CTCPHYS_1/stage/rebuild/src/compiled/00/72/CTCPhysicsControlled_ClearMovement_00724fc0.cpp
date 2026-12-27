// CTCPhysicsControlled::ResetMovementState() -- zero ImpulseVelocity, clear ForcedMoveToPosSet, set ForcedMoveToPosUsePhysics, zero Velocity
// Leaf: ?ResetMovementState@CTCPhysicsControlled@@UAEXXZ
// Name: slot 35 of the class table 0x0126616C, Ego_r.pdb and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00724FC0, 48 bytes. No callees.
// Shape: C3DVector::Clear in line (FableWin.pdb); one xor zero register for all six float stores (Z, Y, X order), the bit pair updated in one byte read-modify-write.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR_CLEAR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_OVERRIDES
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_SETPHYSICSMESHBANKINDEX
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_VSLOTS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLUSHNORMAL_PASS26
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLUSHONGROUND
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_UPDATEINTERPOLATION
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE_OVERRIDE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_WHOLE_TABLE
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED_VTABLE
#include "engine/CTCPhysicsControlled.h"

void CTCPhysicsControlled::ResetMovementState()
{
    ImpulseVelocity.Clear();
    ForcedMoveToPosSet = false;
    ForcedMoveToPosUsePhysics = true;
    Velocity.X = Velocity.Y = Velocity.Z = 0.0f;
}
