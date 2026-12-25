// CSoundReceiverLH::vfunc_2(const C3DVector& position) -- forward vtable slot 2 to slot 1 (0x00AAD060, the position setter)
// Leaf: ?MovePos@CSoundReceiverLH@@UAEXABVC3DVector@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AACF90, length 5 bytes (16 with padding; slot 4 follows at 0x00AACFA0).
// Vtable 0x0129E76C (CSoundReceiverLH, rtti-vtables.tsv) slot 2; the catalogue row 00aacf90 held this body and
// slot 4 (skipped ledger, chunk 901). Slot 1 is the landed CSoundReceiverLH::vfunc_1(const C3DVector&) (stores the
// listener position at +0x04 and commits it), so the same reference argument is passed straight through.
// Shape: `mov eax,[ecx] ; jmp [eax+4]`.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129E76C (engine/CSoundReceiverLH.h). The self was ?vfunc_2@CSoundReceiverLH@@UAEXABVC3DVector@@@Z.
#include "engine/CSoundReceiverLH.h"

void CSoundReceiverLH::MovePos(const C3DVector& position)
{
    SetPos(position);
}
