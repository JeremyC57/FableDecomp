// CTCHitOnCollision::CTCHitOnCollision(CThing*) -- CTCBase(thing), own vtable, an empty collided list, the hit flags (pass through if blocked set, the rest clear), damage 2.0
// Leaf: ??0CTCHitOnCollision@@AAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C81B0, length 55 bytes (+ int3 padding).
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800 (the manifest label "CEngineSubPrimitive2DClockSprite"
// is propagated). Vtable 0x0126E7A4 = CTCHitOnCollision (rtti-vtables.tsv): the chunk label
// "CTCCreatureFlyOnSpline::CTCCreatureFlyOnSpline" is propagated.
// Layout = Ego_r.pdb CTCHitOnCollision less 4 bytes from +0x18 (the retail std::vector is 12 bytes):
// CollidedList +0xc, DontHitWhenCombatAction +0x18, Blockable +0x19, PassThroughIfBlocked +0x1a,
// PushSideways +0x1b, Damage +0x1c.
// Shape: every store follows the vtable store (the vector is a member object with an inline
// constructor); the zero bytes share al and are scheduled before the `1` byte store.
// Class: engine/CTCHitOnCollision.h, which declares every virtual function: the object now carries the whole class table 0x0126E7A4.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_VT_CTCHITONCOLLISION
#include "engine/CTCHitOnCollision.h"

CTCHitOnCollision::CTCHitOnCollision(CThing& thing)
    : CTCBase(thing), DontHitWhenCombatAction(false), Blockable(false), PassThroughIfBlocked(true), PushSideways(false), Damage(2.0f)
{
}
