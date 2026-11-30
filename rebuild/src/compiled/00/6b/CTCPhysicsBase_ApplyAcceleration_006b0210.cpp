// CTCPhysicsBase::ApplyAcceleration(const C3DVector& acceleration) -- Velocity += acceleration, flag the parent thing as frame-updated and mark the body Moving
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B0210, 49 bytes.
// Callees: CThing::SetAsFrameUpdated @ 0x004C7C40 (on the parent thing at +0x04).
// Layout: engine/CTCPhysicsBase.h (Velocity +0x28, the parent thing +0x04); the PDB bool:1 Moving (bit 0 of +0x3c, the header's
//   opaque OldMoving[4] bytes) through a bit-field view.
// Shape: the inline C3DVector += (X member-first, Y/Z argument-first: the compiler's operand choice); `or byte ptr [esi+3Ch],1`.
// Leaf: ?ApplyAcceleration@CTCPhysicsBase@@QAEXABVC3DVector@@@Z
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?ApplyAcceleration@CTCPhysicsBase_Methods@@QAEXABVC3DVector@@@Z (the row-local
//   CTCPhysicsBase_Methods carrier on the flat default class, reinterpret_cast views of `sub` and the +0x3C flag byte); now defined
//   on the real class of engine/CTCPhysicsBase.h (FABLE_RETAIL_CTCPHYSICSBASE + its _SETASMOVING / _APPLYACCELERATION declaration opt-in, the preamble of the landed 0x006AFCA0 siblings):
//   GetParentThing() (CTCBase ParentThing +0x04), the PDB bool:1 Moving. Velocity is the header's C3DVector.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_APPLYACCELERATION
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"

void CTCPhysicsBase::ApplyAcceleration(const C3DVector& acceleration)
{
    Velocity += acceleration;
    GetParentThing().SetAsFrameUpdated();
    Moving = true;
}
