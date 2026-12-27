// CTCPhysicsStandard::IsOnAnyStationarySurface() const -- on the ground, or on a mesh whose thing is immoveable or not moving (or that has no thing with physics)
// Leaf: ?IsOnAnyStationarySurface@CTCPhysicsStandard@@UBE_NXZ
// Name: slot 54 of the class table 0x01265F84, in the virtual function order of both PDBs.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00723A60.
// Virtual slots called: IsOnGroundSurface 56 and IsOnMeshSurface 55 of this body; CThing::GetThingStandingOn 38 (+0x98) of the parent thing; IsImmoveable 52 of the other body.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETASMOVING
#define FABLE_RETAIL_CTCPHYSICSBASE_MOVE_ACCESSORS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCLASS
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
#include "engine/CThing.h"
#include "engine/CTCPhysicsStandard.h"

bool CTCPhysicsStandard::IsOnAnyStationarySurface() const
{
    if (IsOnGroundSurface())
        return true;
    if (IsOnMeshSurface()) {
        CThing* surface = ParentThing->GetThingStandingOn();
        if (surface) {
            CTCPhysicsBase* physics = surface->GetPhysicsTC();
            if (physics) {
                if (physics->IsImmoveable())
                    return true;
                if (surface->GetPhysicsTC()->IsMoving())
                    return false;
            }
        }
        return true;
    }
    return false;
}
