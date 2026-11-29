// CVolume::GetPixelFormat() -- ask Direct3D for the volume description (IDirect3DVolume9::GetDesc, COM slot 8) and convert its D3DFORMAT into a CPixelFormat built in the caller's hidden result slot
// Leaf: ?GetPixelFormat@CVolume@@QBE?AVCPixelFormat@@XZ
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A67480, length 43 bytes.
// Callees: IDirect3DVolume9::GetDesc (`call [ecx+20h]`, `this` pushed), CPixelFormat::CPixelFormat(D3DFORMAT) @ 0x009E3830.
// Shape: identical to CSurface::GetPixelFormat (0x009F2F60) with the 0x1c-byte D3DVOLUME_DESC frame and
// vtable slot 8. The manifest's "CSurface::GetPixelFormat" label is propagated: the neighbours 0x00A67420
// (ReleaseVolume), 0x00A674B0 (GetDimensions) and 0x00A674E0 (GetByteLength) are CVolume's.
// CPixelFormat with its D3DFORMAT constructor (engine/CPixelFormat.h holds only the layout).
// CVolume (PDB, 8 bytes): +0 the vptr, +4 the Direct3D volume. No engine header exists for it; the bodies
// below never touch the vptr, so it is kept as an opaque word.
// Header port (HP4, 2026-11-29; the whole-set LNK2005 on ?GetPixelFormat@CVolume@@QBE?AVCPixelFormat@@XZ v the DrawBox row 0x00A67A20,
//   which expands the same inline body and emits it pick-any): the local D3D / CPixelFormat / CVolume models are replaced by
//   engine/CVolume.h (FABLE_RETAIL_CVOLUME_DESC_ACCESSORS: the inline GetPixelFormat) and engine/CPixelFormat.h (its inline
//   CPixelFormat(_D3DFORMAT) ctor: Initialise only). This row emits the header body as a pick-any COMDAT instead of a strong copy.
// Fidelity: scaffolding, not retail: an anonymous-namespace helper takes GetPixelFormat's address so this object emits the out-of-line
//   COMDAT. Internal to this TU; never called.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_DESC_ACCESSORS
#include "engine/Direct3D9Types.h"
#include "engine/CPixelFormat.h"
#include "engine/CVolume.h"
namespace {
CPixelFormat (CVolume::* ReferenceGetPixelFormat())() const
{
    return &CVolume::GetPixelFormat;
}
}
