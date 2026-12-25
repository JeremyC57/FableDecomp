// CSoundReceiverLH::vfunc_3(const C3DVector& up, const C3DVector& forward) -- store the listener's up (+0x1c) and forward (+0x10) vectors, then push the new orientation to the sound system (0x00AACFB0)
// Leaf: ?SetOrientation@CSoundReceiverLH@@UAEXABVC3DVector@@0@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAD090, length 56 bytes (64 with padding).
// Vtable 0x0129E76C (CSoundReceiverLH, rtti-vtables.tsv) slot 3; slot 1 (0x00AAD060) sets the position.
// Callees: 0x00AACFB0 (a thiscall on `this`, no arguments; manifest label UpdateFogColour is garbage).
// Layout as 0x00AAD060: position +0x04, forward +0x10 (constructed (0, 0, 1)), up +0x1c (constructed (0, 1, 0)).
// Shape: the first argument copied into +0x1c, then the second into +0x10, each through `lea eax,[ecx+N]`
// and three dword moves (implicit bitwise vector assignment), `this` kept in ecx for the call, `ret 8`.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129E76C (engine/CSoundReceiverLH.h). The self was ?vfunc_3@CSoundReceiverLH@@UAEXABVC3DVector@@0@Z.
#include "engine/CSoundReceiverLH.h"

void CSoundReceiverLH::SetOrientation(const C3DVector& forward, const C3DVector& up)
{
    Forward = forward;
    Up = up;
    Commit();
}
