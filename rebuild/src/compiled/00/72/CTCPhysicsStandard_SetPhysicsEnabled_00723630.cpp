// CTCPhysicsStandard::EnablePhysics(bool enabled) -- store the PhysicsEnabled flag; enabling clears the velocity, marks the body moving, clears OnGround / OnMesh and the thing stood on; disabling stops it
// Leaf: ?EnablePhysics@CTCPhysicsStandard@@UAEX_N@Z
// Name: slot 36 of the class table 0x01265F84, Ego_r.pdb and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00723630, 99 bytes. Callees: CTCPhysicsBase::SetAsMoving(bool) 0x006B0130, CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase*) const 0x006AF6D0.
// Shape: the velocity is cleared by a chained store run (highest address first); the two OnGround / OnMesh clears merge into one
//   `and byte ptr [esi+84h],0CFh`, the two Moving bits into one load / and / or / store.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETASMOVING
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
#define FABLE_RETAIL_CTCPHYSICSBASE_SETTHINGSTANDINGON
#include "engine/CTCPhysicsStandard.h"

void CTCPhysicsStandard::EnablePhysics(bool enabled)
{
    PhysicsEnabled = enabled;
    if (enabled) {
        Velocity.X = Velocity.Y = Velocity.Z = 0.0f;
        SetAsMoving(true);
        OnGround = false;
        OnMesh = false;
        SetThingStandingOn(0);
        return;
    }
    Moving = false;
    OldMoving = true;
}
