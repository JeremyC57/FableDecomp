// CVolume::operator=(const CVolume& other) -- release the held volume interface, take the other's and AddRef it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A67730, length 49 bytes (+ int3 padding).
// Leaf: ??4CVolume
// Callees: COM Release (slot 2, +0x08) and AddRef (slot 1, +0x04), __stdcall with the interface pushed.
// Shape: `if (p) { p->Release(); p = 0; }` keeps the clear inside the test; the new pointer is stored between its
// `test` and the `je` (the plain member assignment before the null-tested AddRef). Returns *this.
// Header port (HP5, 2026-11-29; RHP4-4): the local IUnknownLike / D3DVOLUME_DESC / IDirect3DVolume9 / CBase / CVolume models are replaced
//   by engine/CVolume.h (FABLE_RETAIL_CVOLUME, _CTORS). Name: Ego_r.pdb + FableWin.pdb spell it ??4CVolume@@QAEABV0@ABV0@@Z (returns
//   const CVolume&); the landed self was ??4CVolume@@QAEAAV0@ABV0@@Z (non-const return, no PDB set). The member is the PDB PD3DVolume.
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_CTORS
#include "engine/CVolume.h"
const CVolume& CVolume::operator=(const CVolume& other)
{
    if (PD3DVolume) {
        PD3DVolume->Release();
        PD3DVolume = 0;
    }
    PD3DVolume = other.PD3DVolume;
    if (PD3DVolume)
        PD3DVolume->AddRef();
    return *this;
}
