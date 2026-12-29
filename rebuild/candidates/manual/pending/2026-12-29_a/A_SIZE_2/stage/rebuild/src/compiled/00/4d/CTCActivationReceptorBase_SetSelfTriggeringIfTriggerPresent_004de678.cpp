// CTCActivationReceptorBase::SetSelfTriggeringIfTriggerPresent() -- returns true
// Leaf: ?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorBase@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE678, thiscall, `ret`.
// Identity: slot 30 of CTCActivationReceptorBase's vtable 0x01271F7C (defined here: the slot holds this body in 3 vtable(s), all of CTCActivationReceptorBase or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 16 TLC-named slots of that vtable puts SetSelfTriggeringIfTriggerPresent(void) at this slot; Ego_r/FableWin name set: ?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorBase@@UAE_NXZ; `ret` matches the signature.
// Header: engine/CTCActivationReceptorBase.h (opt-ins as in the landed row (bare include)).
// Size mode: 0x004DE678 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_VSLOTS
#include "engine/CTCActivationReceptorBase.h"
bool CTCActivationReceptorBase::SetSelfTriggeringIfTriggerPresent()
{
    return true;
}
