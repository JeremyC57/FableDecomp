// NUISystem::CHoverable::Initialise() -- the hoverable component initialises as its changing-state base (a one-jump body).
// Leaf: ?Initialise@CHoverable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055B880, 5 bytes: `jmp 0x0052C730` (the base call as a tail jump, `this` kept in ecx).
// Callee: NUISystem::CChangingStateComponent::Initialise @ 0x0052C730 (?Initialise@CChangingStateComponent@NUISystem@@UAEXXZ, its landed self).
// NF561 (2026-11-30, F559-8): identity settled by the vftables: 0x0055B880 sits only in slot 43 of CHoverable's vftable 0x0124BFB4
//   (RTTI .?AVCHoverable@NUISystem@@), while slot 43 of CChangingStateComponent 0x01245DE4 (and CYesNo / COk / CControllerDisconnect) holds
//   0x0052C730 itself: so it is CHoverable's own override, not a folded CChangingStateComponent::Initialise (evidence/identity/vtref_pool.txt).
//   Second check (NF542-2): FableWin 0x022BA880 ?Initialise@CHoverable@NUISystem@@UAEXXZ (reached from the CClickable twin 0x022B9990 through its
//   ILT thunk) calls ?Initialise@CChangingStateComponent@NUISystem@@UAEXXZ and returns, the retail body's one jump. FableWin.pdb only (one PDB,
//   used as proven, owner 2026-11-30); the table already binds this spelling here from 0x0055AC90 (NF559 B2).
//   Onto engine/NUISystem_CClickable.h (CHoverable::Initialise declared public virtual), as the landed 0x0055AC90. Was the extern "C"
//   forwarder `_Forward` (catalog NUISystem::CChangingStateComponent::Initialise, a propagated label).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CHoverable::Initialise()
{
    CChangingStateComponent::Initialise();
}
}
