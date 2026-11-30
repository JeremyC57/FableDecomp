// CSurface::GetPixelFormat() -- ask Direct3D for the surface description (IDirect3DSurface9::GetDesc, COM slot 12) and convert its D3DFORMAT into a CPixelFormat built in the caller's hidden result slot
// Leaf: ?GetPixelFormat@CSurface@@QBE?AVCPixelFormat@@XZ
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2F60, length 43 bytes.
// Callees: IDirect3DSurface9::GetDesc (`call [ecx+30h]`, `this` pushed), CPixelFormat::CPixelFormat(D3DFORMAT) @ 0x009E3830.
// Shape: the surface and its vtable fetched before the 0x20-byte D3DSURFACE_DESC frame, the hidden result
// pointer read into esi after the call and constructed in place, `mov eax,esi`, `ret 4` (the CTexture twin
// 0x009F9D80 has the same shape). Model: engine/CSurface.h (+4 PD3DSurface) with a methods struct.
// NF549 (2026-11-30; item 3, class move R522-7): was ?GetPixelFormat@CSurface_Methods@@QBE?AVCPixelFormat@@XZ (a row-local `_Methods`
//   carrier with row-local D3D surface / CPixelFormat models); now the member engine/CSurface.h declares out of line
//   (FABLE_RETAIL_CSURFACE_PIXELFORMAT, as the landed 0x009F2FC0 / 0x009BEE40), defined strong as retail's out-of-line copy, on
//   engine/Direct3DSurface9.h and engine/CPixelFormat.h (FABLE_RETAIL_CPIXELFORMAT: CPixelFormat(_D3DFORMAT) = Initialise 0x009E3830).
//   Ego_r.pdb ?GetPixelFormat@CSurface@@QBE?AVCPixelFormat@@XZ.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#include <stddef.h>
#include "engine/Direct3DSurface9.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurface.h"

CPixelFormat CSurface::GetPixelFormat() const
{
    _D3DSURFACE_DESC desc;
    PD3DSurface->GetDesc(&desc);
    return CPixelFormat(desc.Format);
}
