// CSurface::Unlock() const -- unlocks the Direct3D surface (IDirect3DSurface9::UnlockRect, COM slot 14, `this` pushed)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2DC0, oracle length 10 bytes.
// Leaf: ?Unlock@CSurface@@QBEXXZ
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [eax] ; push eax ; call dword ptr [ecx + 0x38] ; ret
// Name (NF494 R493-1, PROVEN; header port HP2, 2026-11-29): Ego_r.pdb + FableWin.pdb ?Unlock@CSurface@@QBEXXZ (Ego_r order GetRefCount
//   0x00B46A60 / Unlock 0x00B46A90 = retail 0x009F2DA0 / 0x009F2DC0; extent + bracket IN; 3 / 3 loose callers; slot 14 is
//   IDirect3DSurface9::UnlockRect). Was the generated stand-in ?DoUnlock@CVertexBufferWin32@@QAEXXZ (a different class's name).
// Model: the shared engine/CSurface.h (FABLE_RETAIL_CSURFACE, opt-in _LOCK: the inline `Unlock() const` body; PD3DSurface +4).
//   The retail function is the out-of-line copy of that inline body; every other includer (0x009F3B00, 0x009F4330, 0x009F40A0,
//   0x009F4360) emits it as a pick-any COMDAT, so this row does too (GOTCHAS nf86 / nf88; one definition, no LNK2005).
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_LOCK
#include <stddef.h>
#include "engine/Direct3DSurface9.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared inline CSurface::Unlock so this object emits it out of line as a
// pick-any COMDAT (retail 0x009F2DC0 is that out-of-line copy). Internal to this TU; never called.
void (CSurface::* ReferenceUnlock())() const
{
    return &CSurface::Unlock;
}
}
