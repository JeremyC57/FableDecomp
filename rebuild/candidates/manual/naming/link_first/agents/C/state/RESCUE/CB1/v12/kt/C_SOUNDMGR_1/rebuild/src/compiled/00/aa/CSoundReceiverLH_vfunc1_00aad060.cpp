// CSoundReceiverLH::vfunc_1(const C3DVector& position) -- store the listener position at +0x04, then push the new orientation to the sound system (0x00AACFB0)
// Leaf: ?SetPos@CSoundReceiverLH@@UAEXABVC3DVector@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAD060, length 33 bytes (48 with padding).
// Vtable 0x0129E76C (CSoundReceiverLH, rtti-vtables.tsv) slot 1; slot 3 (0x00AAD090) sets up/forward the
// same way. Callees: 0x00AACFB0 (a thiscall on `this`, no arguments; its manifest label
// CShaderRenderManager::UpdateFogColour is propagated garbage).
// Layout: the landed constructor 0x00AAD020 leaves +0x04..+0x0c alone, stores (0, 0, 1.0) at +0x10 and
// (0, 1.0, 0) at +0x1c: position, forward and up vectors, then the owner at +0x28.
// Shape: the source read once into edx, the destination formed with `lea eax,[ecx+4]` (ecx stays `this`
// for the call), three dword moves through esi/edx: the implicit bitwise assignment of a three-float
// vector; the call cannot be a tail jump because esi is restored after it.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129E76C (engine/CSoundReceiverLH.h). The self was ?vfunc_1@CSoundReceiverLH@@UAEXABVC3DVector@@@Z.
#include "engine/CSoundReceiverLH.h"

void CSoundReceiverLH::SetPos(const C3DVector& position)
{
    Position = position;
    Commit();
}
