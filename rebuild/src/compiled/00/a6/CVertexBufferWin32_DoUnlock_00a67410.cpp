// CVolume::Unlock() const -- unlocks the Direct3D volume (IDirect3DVolume9::UnlockBox, COM slot 10, `this` pushed)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A67410, oracle length 10 bytes.
// Leaf: ?Unlock@CVolume@@QBEXXZ
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [eax] ; push eax ; call dword ptr [ecx + 0x28] ; ret
// Name (NF494 R493-1, PROVEN; header port HP2, 2026-11-29): Ego_r.pdb + FableWin.pdb ?Unlock@CVolume@@QBEXXZ (extent + bracket IN;
//   1 / 1 loose caller; slot 10 is IDirect3DVolume9::UnlockBox). Was the generated stand-in ?DoUnlock@CVertexBufferWin32@@QAEXXZ.
// Model (HEAD): CVolume had no shared header; this was the same local model as the landed CVolume rows 0x00A67860 / 0x00A67950 / 0x00A67A20
//   (Ego_r.pdb CVolume, 8 bytes: CBaseClass vptr +0, PD3DVolume +4), whose inline `Unlock() const` each of them emits as a pick-any
//   COMDAT. The retail function is the out-of-line copy of that inline body, so this row emits it pick-any too (GOTCHAS nf86 / nf88).
// Header port (HP4, 2026-11-29): the local model is replaced by the new engine/CVolume.h (FABLE_RETAIL_CVOLUME), whose inline
//   Unlock() const is the same body; this row still emits it pick-any through the helper below.
#define FABLE_RETAIL_CVOLUME
#include "engine/CVolume.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CVolume::Unlock so this object emits it out of line as a pick-any
// COMDAT (retail 0x00A67410 is that out-of-line copy). Internal to this TU; never called.
void (CVolume::* ReferenceUnlock())() const
{
    return &CVolume::Unlock;
}
}
