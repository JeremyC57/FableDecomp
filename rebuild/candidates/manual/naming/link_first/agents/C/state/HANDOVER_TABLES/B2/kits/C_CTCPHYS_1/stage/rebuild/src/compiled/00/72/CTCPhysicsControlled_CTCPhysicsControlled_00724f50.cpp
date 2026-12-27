// CTCPhysicsControlled::CTCPhysicsControlled(CThing& thing) -- CTCPhysicsStandard base, both forced-move bits cleared, RenderZOffset and LastRenderZOffset zeroed
// Leaf: ??0CTCPhysicsControlled@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00724F50, 45 bytes; stores the class table 0x0126616C. Callee: CTCPhysicsStandard::CTCPhysicsStandard(CThing&) 0x00723FD0.
// Shape: everything is stored before the class table as body assignments in source order: the bit pair cleared in one `and 0FCh`,
//   then the two floats from the xor zero register (as initialisers the floats are stored first).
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
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED_VTABLE
#include "engine/CTCPhysicsControlled.h"

CTCPhysicsControlled::CTCPhysicsControlled(CThing& thing)
    : CTCPhysicsStandard(thing)
{
    ForcedMoveToPosSet = false;
    ForcedMoveToPosUsePhysics = false;
    RenderZOffset = 0.0f;
    LastRenderZOffset = 0.0f;
}
