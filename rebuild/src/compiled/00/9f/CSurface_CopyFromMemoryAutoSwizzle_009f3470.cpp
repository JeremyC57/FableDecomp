// CSurface::CopyFromMemoryAutoSwizzle(void* data, long pitch) -- lock the whole surface and copy it row by row from a linear buffer with the given pitch (the PC build does no swizzling), then unlock
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F3470, 163 bytes (+ int3 padding), `ret 8`. Ego_r.pdb `?CopyFromMemoryAutoSwizzle@CSurface@@QAEXPAXJ@Z`.
// Leaf: ?CopyFromMemoryAutoSwizzle@CSurface@@QAEXPAXJ@Z
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Callees: CSurface::Lock(unsigned long) @ 0x009F33E0 (the 16-byte CSurfaceLockedRect by hidden pointer), IDirect3DSurface9::GetDesc
//   (COM slot 12, +0x30) and UnlockRect (slot 14, +0x38, through the inline Unlock), CPixelFormat::Initialise(D3DFORMAT) @ 0x009E3830,
//   CPixelFormat::GetByteColourDepth() const @ 0x009E3800.
// Shape: the frame is {format +0, `this` spill +4 (esi is taken by the block copy), locked rect +8, surface desc +0x18}; the byte
//   depth is fetched once, the row size (width * depth) is the loop-invariant memcpy length hoisted after the entry test, the
//   intrinsic memcpy is `rep movsd ; rep movsb`, the row counter lives in the dead `data` argument slot (the pointer itself
//   rides in eax), and both cursors step by their own pitch.
// NF549 (2026-11-30; item 3, class move R522-7): was ?CopyFromMemoryAutoSwizzle@CSurface_Methods@@QAEXPAXJ@Z (a row-local `_Methods`
//   carrier with row-local D3D surface / CPixelFormat / CSurfaceLockedRect models and a strong same-TU stand-in Lock); now the member
//   engine/CSurface.h declares (FABLE_RETAIL_CSURFACE_AUTOSWIZZLE) on the landed 0x009F40A0 preamble (HP5 / HP6): the header's Lock body
//   (FABLE_RETAIL_CSURFACE_LOCK_BODY, the owner 0x009F33E0's body as a noinline inline, pick-any), the plain-inline TU-mate GetPixelFormat
//   (expanded), and CPixelFormat's out-of-line GetByteColourDepth (FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE).
//   Ego_r.pdb ?CopyFromMemoryAutoSwizzle@CSurface@@QAEXPAXJ@Z.
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#define FABLE_RETAIL_CSURFACE_CLEAR
#define FABLE_RETAIL_CSURFACE_AUTOSWIZZLE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#include <stddef.h>
#include <string.h>
#include "engine/Direct3DSurface9.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurface.h"
inline CPixelFormat CSurface::GetPixelFormat()const{_D3DSURFACE_DESC desc;PD3DSurface->GetDesc(&desc);return CPixelFormat(desc.Format);}

void CSurface::CopyFromMemoryAutoSwizzle(void* data, long pitch)
{
    CSurfaceLockedRect locked = Lock(0);
    CPixelFormat format = GetPixelFormat();
    unsigned long depth = format.GetByteColourDepth();
    for (long y = 0; y < locked.Dimensions.Y; ++y) {
        memcpy(locked.PMem + y * locked.Pitch, (const unsigned char*)data + y * pitch, locked.Dimensions.X * depth);
    }
    Unlock();
}
