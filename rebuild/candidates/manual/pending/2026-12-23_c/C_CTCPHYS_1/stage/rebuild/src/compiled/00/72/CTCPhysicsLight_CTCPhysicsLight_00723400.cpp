// CTCPhysicsLight::CTCPhysicsLight(CThing& thing) -- CTCPhysicsBase base, AffectedByGravity cleared
// Leaf: ??0CTCPhysicsLight@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00723400, 29 bytes; stores the class table 0x01265DFC. Callee: CTCPhysicsBase::CTCPhysicsBase(CThing&) 0x006B0730.
// Shape: the bit cleared (`and byte ptr [esi+40h],0FEh`) before the class table store.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#include "engine/CTCPhysicsLight.h"

CTCPhysicsLight::CTCPhysicsLight(CThing& thing)
    : CTCPhysicsBase(thing), AffectedByGravity(false)
{
}
