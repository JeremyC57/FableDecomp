// CSoundReceiverLH::vfunc_4() -- return a reference to the listener position at +0x04
// Leaf: ?GetPos@CSoundReceiverLH@@UAEABVC3DVector@@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AACFA0, length 4 bytes (16 with padding).
// Vtable 0x0129E76C (CSoundReceiverLH, rtti-vtables.tsv) slot 4; the catalogue row 00aacf90 held slot 2 and this
// body (skipped ledger, chunk 901). Layout as the landed 0x00AAD060: position +0x04, forward +0x10, up +0x1c.
// Shape: `lea eax,[ecx+4] ; ret`.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129E76C (engine/CSoundReceiverLH.h). The self was ?vfunc_4@CSoundReceiverLH@@UAEABVC3DVector@@XZ.
#include "engine/CSoundReceiverLH.h"

const C3DVector& CSoundReceiverLH::GetPos()
{
    return Position;
}
