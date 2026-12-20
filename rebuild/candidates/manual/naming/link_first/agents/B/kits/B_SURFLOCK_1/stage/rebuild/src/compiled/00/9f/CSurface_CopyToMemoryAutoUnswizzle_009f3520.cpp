// CSurface::CopyToMemoryAutoUnswizzle(void* data, long pitch) -- lock the whole surface and copy it row by row into a linear buffer with the given pitch (the PC build does no unswizzling), then unlock
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F3520, 163 bytes (+ int3 padding), `ret 8`. Ego_r.pdb `?CopyToMemoryAutoUnswizzle@CSurface@@QAEXPAXJ@Z`.
// Identity: the catalog label "CopyFromMemoryAutoSwizzle" is copied from the sibling 0x009F3470; this body copies the
//   locked surface INTO the buffer (source = PMem), which is the PDB's CopyToMemoryAutoUnswizzle.
// Leaf: ?CopyToMemoryAutoUnswizzle@CSurface@@QAEXPAXJ@Z
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Callees: CSurface::Lock(unsigned long) @ 0x009F33E0 (the 16-byte CSurfaceLockedRect by hidden pointer), IDirect3DSurface9::GetDesc
//   (COM slot 12, +0x30) and UnlockRect (slot 14, +0x38, through the inline Unlock), CPixelFormat::Initialise(D3DFORMAT) @ 0x009E3830,
//   CPixelFormat::GetByteColourDepth() const @ 0x009E3800.
// Shape: the frame is {format +0, `this` spill +4 (esi is taken by the block copy), locked rect +8, surface desc +0x18}; the byte
//   depth is fetched once, the row size (width * depth) is the loop-invariant memcpy length hoisted after the entry test, the
//   intrinsic memcpy is `rep movsd ; rep movsb`, the row counter lives in the dead `data` argument slot (the pointer itself
//   rides in eax), and both cursors step by their own pitch.
// B2 kit B_SURFLOCK_1 (2026-12-20; link-first group 2 for 0x009F33E0): was ?CopyToMemoryAutoUnswizzle@CSurface_Methods@@QAEXPAXJ@Z (a
//   row-local `_Methods` carrier with row-local D3D surface / CPixelFormat / CSurfaceLockedRect models and a strong same-TU stand-in
//   ?Lock@CSurface_Methods@@, so the Lock call bound that stand-in, not 0x009F33E0); now the member engine/CSurface.h declares
//   (FABLE_RETAIL_CSURFACE_AUTOUNSWIZZLE) on the sibling 0x009F3470's preamble: the header's Lock body (FABLE_RETAIL_CSURFACE_LOCK_BODY,
//   the owner 0x009F33E0's body as a noinline inline, pick-any), CPixelFormat's inline constructor from the description (no GetPixelFormat definition: its pick-any copy would meet
//   the strong home 0x009F2F60) and CPixelFormat's
//   out-of-line GetByteColourDepth (FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE). Ego_r.pdb ?CopyToMemoryAutoUnswizzle@CSurface@@QAEXPAXJ@Z.
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#define FABLE_RETAIL_CSURFACE_CLEAR
#define FABLE_RETAIL_CSURFACE_AUTOUNSWIZZLE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#include <stddef.h>
#include <string.h>
#include "engine/Direct3DSurface9.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurface.h"

void CSurface::CopyToMemoryAutoUnswizzle(void* data, long pitch)
{
    CSurfaceLockedRect locked = Lock(0);
    _D3DSURFACE_DESC desc;
    PD3DSurface->GetDesc(&desc);
    CPixelFormat format(desc.Format);
    unsigned long depth = format.GetByteColourDepth();
    for (long y = 0; y < locked.Dimensions.Y; ++y) {
        memcpy((unsigned char*)data + y * pitch, locked.PMem + y * locked.Pitch, locked.Dimensions.X * depth);
    }
    Unlock();
}
