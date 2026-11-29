// CVolume::GetDimensions() const -- width, height and depth of the Direct3D volume (GetDesc) returned by value as integer 3D extents
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A674B0, length 46 bytes (+ int3 padding). Callers: CFrameData-side code @ 0x009FDA3D..0x009FDAF2.
// Leaf: ?GetDimensions@CVolume@@QBE?AVC3DExtentsI@@XZ
// Callee: IDirect3DVolume9::GetDesc (COM slot 8, +0x20, __stdcall with the interface pushed) into a 0x1c-byte D3DVOLUME_DESC frame.
// CVolume (vtable 0x0129C840) = {vptr, IDirect3DVolume9* +0x04}.
// Shape: the hidden result pointer is loaded after the call and the three dwords move through ecx/edx/ecx: the result is
// built by a value constructor (w, h, d) straight into the return slot.
// Name (HP5, 2026-11-29; HP4 NAME_FIXES): ?GetDimensions@CVolume@@QBE?AVC3DExtentsI@@XZ in Ego_r.pdb and FableWin.pdb; the landed binder
//   0x009FD9B0 already binds it at 0x00A674B0 (reloc_bindings.tsv). Was ?GetDimensions@CVolume@@QBE?AUC3DVectorI@@XZ (a local C3DVectorI).
// Header port (HP5, RHP4-4): the local models are replaced by engine/CVolume.h (FABLE_RETAIL_CVOLUME), whose GetDimensions is the inline
//   body this row used to define out of line (C3DExtentsI, engine/C3DExtentsI.h). Retail 0x00A674B0 is its out-of-line copy (the
//   header's Lock body calls it, as retail 0x00A677D0 does), so this row emits it pick-any through the helper below (GOTCHAS nf86 / nf88).
#define FABLE_RETAIL_CVOLUME
#include "engine/CVolume.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CVolume::GetDimensions so this object emits it out of line as a
// pick-any COMDAT (retail 0x00A674B0 is that out-of-line copy). Internal to this TU; never called.
C3DExtentsI (CVolume::* ReferenceGetDimensions())() const
{
    return &CVolume::GetDimensions;
}
}
