// CSurface::Clear(const CRGBColour& colour) -- lock the whole surface and fill every pixel with the colour encoded in the surface's pixel format, then unlock
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F3FF0, 159 bytes (+ int3 padding), `ret 4`. Ego_r.pdb `?Clear@CSurface@@QAEXABVCRGBColour@@@Z`.
// Leaf: ?Clear@CSurface@@QAEXABVCRGBColour@@@Z
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Fix (retry 10): CSurface::Lock has its same-TU body (reconstructed from 0x009F33E0) above the function; with only the
//   declaration VC7.1 treated the returned locked rect as unaliased and hoisted its loads out of the loops.
// Callees: CSurface::Lock(unsigned long) @ 0x009F33E0, IDirect3DSurface9::GetDesc (slot 12) / UnlockRect (slot 14),
//   CPixelFormat::Initialise(D3DFORMAT) @ 0x009E3830, CPixelFormat::ConvertRGBToPFDData(const CRGBColour&, unsigned char*) const
//   @ 0x009E3F60, CPixelFormat::GetByteColourDepth() const @ 0x009E3800 (per pixel).
// NF549 (2026-11-30; item 3, class move R522-7): was ?Clear@CSurface_Methods@@QAEXABVCRGBColour@@@Z (a row-local `_Methods` carrier with
//   row-local D3D surface / CPixelFormat / CSurfaceLockedRect / CRGBColour models and a strong same-TU stand-in Lock); now the member
//   engine/CSurface.h declares (FABLE_RETAIL_CSURFACE_CLEARCOLOUR) on the landed 0x009F40A0 preamble (HP5 / HP6): the header's Lock body
//   (FABLE_RETAIL_CSURFACE_LOCK_BODY, the owner 0x009F33E0's body as a noinline inline, pick-any), the plain-inline TU-mate GetPixelFormat
//   (expanded: GetDesc, then CPixelFormat(_D3DFORMAT) = Initialise 0x009E3830), and CPixelFormat's out-of-line ConvertRGBToPFDData /
//   GetByteColourDepth (FABLE_RETAIL_CPIXELFORMAT_CONVERTRGBTOPFDDATA_OUTOFLINE + _BYTECOLOURDEPTH_OUTOFLINE, as the landed 0x00A67950).
//   Ego_r.pdb / FableWin.pdb ?Clear@CSurface@@QAEXABVCRGBColour@@@Z.
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CPIXELFORMAT_CONVERTRGBTOPFDDATA_OUTOFLINE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#define FABLE_RETAIL_CSURFACE_CLEAR
#define FABLE_RETAIL_CSURFACE_CLEARCOLOUR
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#include <stddef.h>
#include "engine/Direct3DSurface9.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CRGBColour.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurface.h"
inline CPixelFormat CSurface::GetPixelFormat()const{_D3DSURFACE_DESC desc;PD3DSurface->GetDesc(&desc);return CPixelFormat(desc.Format);}

void CSurface::Clear(const CRGBColour& colour)
{
    CSurfaceLockedRect locked = Lock(0);
    unsigned char* row = locked.PMem;
    CPixelFormat format = GetPixelFormat();
    for (long y = locked.Dimensions.Y; y > 0; --y) {
        unsigned char* pixel = row;
        for (long x = locked.Dimensions.X; x > 0; --x) {
            format.ConvertRGBToPFDData(colour, pixel);
            pixel += format.GetByteColourDepth();
        }
        row += locked.Pitch;
    }
    Unlock();
}
