// CTCParamsPhysicsBase::CTCParamsPhysicsBase(const C3DVector&, const CRightHandedSet&) -- keeps the position and the two axes
// Leaf: ??0CTCParamsPhysicsBase@@QAE@ABVC3DVector@@ABVCRightHandedSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A06E0, length 80 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Inline member: FableWin.pdb has its line in tc_physics_base.hpp (line 27); the body is the one of engine/CTCParamsPhysicsBase.h.
// Callees: the root base constructor CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Layout: the shared engine/CTCParamsPhysicsBase.h: Position +0x04, Rhs (Up, Forward) +0x10.
// Shape: both members are copied word by word through ecx/edx/eax: C3DVector has a memberwise copy constructor.
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#include "engine/CTCParamsPhysicsBase.h"

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(const C3DVector& position, const CRightHandedSet& rhs) { return new CTCParamsPhysicsBase(position, rhs); }
#pragma inline_depth()
}
