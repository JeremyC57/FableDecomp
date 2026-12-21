// CTCPhysicsBase::GetMapwhoPosition() -- the map-who (spatial index) position: Position shifted in X/Y by the virtual 2D offset (slot 28), Z unchanged
// Leaf: ?GetMapwhoPosition@CTCPhysicsBase@@QBE?AVC3DVector@@XZ
// Name fix (PB1, kit PB1_HDRHOME_1): self respelt from the row-local stand-in
//   ?GetMapwhoPosition@CTCPhysicsBase_Methods@@QAE?AVC3DVector@@XZ (also defined by 0x004CB6E0, the group-1 collision; that row keeps it) to
//   the Ego_r.pdb / FableWin.pdb spelling ?GetMapwhoPosition@CTCPhysicsBase@@QBE?AVC3DVector@@XZ that nine landed callers (0x004C8C00,
//   0x0063EF50, 0x0063F2C0, 0x0063FD40, 0x00669040, 0x0066A1E0, 0x00724630, 0x007512E0, 0x0075A530) already bind. The body is
//   engine/CTCPhysicsBase.h's inline GetMapwhoPosition (FABLE_RETAIL_CTCPHYSICSBASE_MAPWHOPOSITION), emitted as the pick-any COMDAT through
//   the address-of helper (rule-3 inline + address-of home); the copy in the landed 0x006B0B30 object is comdat_cmp IDENTICAL. The vtable-
//   shaped view and local vector models are gone. Divergence: Ego_r C13 line records put the body in tc_physics_base.cpp (lines 535-538);
//   this tree's shared header defines it inline, so the home is pick-any (identical copies).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AFCB0, 53 bytes (non-virtual; nine callers).
// Callees: CTCPhysicsBase virtual slot 28 (+0x70) = the 2D offset (C2DVector by hidden pointer; base 0x006B13D0 returns (0,0),
//   CTCPhysicsStandard 0x00724D30 returns OffsetVector3D.X/Y).
// Layout: engine/CTCPhysicsBase.h (Position +0x0c); the virtual is reached through a vtable-shaped view of `this`.
// Shape: the result built field by field in a NAMED local and returned through the memberwise copy (X, Y, Z order, `fxch st(2)` then three fstp).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_MAPWHOPOSITION
#define FABLE_RETAIL_C3DVECTOR_ADD2D
#include "engine/CTCPhysicsBase.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CTCPhysicsBase::GetMapwhoPosition so this object emits it out of
// line as a pick-any COMDAT (retail 0x006AFCB0 is that out-of-line copy). Internal to this TU; never called.
C3DVector (CTCPhysicsBase::* ReferenceGetMapwhoPosition())() const
{
    return &CTCPhysicsBase::GetMapwhoPosition;
}
}