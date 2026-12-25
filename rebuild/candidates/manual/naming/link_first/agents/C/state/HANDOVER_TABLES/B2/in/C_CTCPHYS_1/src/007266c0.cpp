// CTCPhysicsNavigator::CTCPhysicsNavigator(CThing& thing) -- CTCPhysicsStandard base, not navigating, AdditionalImpulse zeroed, both forced-move bits cleared
// Leaf: ??0CTCPhysicsNavigator@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007266C0, 58 bytes; stores the class table 0x01266314. Callee: CTCPhysicsStandard::CTCPhysicsStandard(CThing&) 0x00723FD0.
// Shape: Navigating (a plain initialiser) is stored before the class table; AdditionalImpulse is a C3DVector member built by its inline
//   value constructor (after the class table, from the shared zero register); the two bits are body assignments (one `and 0FCh`).
#define FABLE_RETAIL_CTCBASE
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
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_CTOR
#include "engine/CTCPhysicsNavigator.h"

CTCPhysicsNavigator::CTCPhysicsNavigator(CThing& thing)
    : CTCPhysicsStandard(thing), Navigating(false), AdditionalImpulse(0.0f, 0.0f, 0.0f)
{
    ForcedMoveToPosSet = false;
    ForcedMoveToPosUsePhysics = false;
}
