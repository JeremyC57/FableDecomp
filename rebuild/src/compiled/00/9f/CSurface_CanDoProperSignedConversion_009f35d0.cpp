// CSurface::CanDoProperSignedConversion(const C2DBoxI* destinationBox, const C2DBoxI* sourceBox, const CPixelFormat& sourceFormat) -- the signed-surface fast copy applies only when one side is signed, both boxes (when given) cover the whole surface, the source is an unsigned 4-byte format and this surface a signed 2-byte one
// Leaf: ?CanDoProperSignedConversion@CSurface@@AAE_NPBVC2DBoxI@@0ABVCPixelFormat@@@Z
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F35D0, 271 bytes (+1 int3 padding), `ret 0Ch`. Called from CopyFromSurface
//   0x009F37E0 (landed; its extern declaration gives the argument order).
// Callees: IDirect3DSurface9::GetDesc (COM slot 12, `call [ecx+30h]`, `this` pushed), CPixelFormat::CPixelFormat
//   (D3DFORMAT) 0x009E3830, CPixelFormat::IsSigned() const 0x009E3970, CPixelFormat::GetByteColourDepth() const
//   0x009E3800, CSurface::GetWidth() const 0x00415BD0 / GetHeight() const 0x00415BF0 (both `GetDimensions().X/Y`),
//   CSurface::GetPixelFormat() const 0x009F2F60 (by value).
// Layout: engine/CSurface.h (+4 PD3DSurface); CPixelFormat is one FormatIndex word.
// Shape: VC7.1's inline-once band: this surface's format is the first GetPixelFormat() call (expanded inline: the
//   D3DSURFACE_DESC frame and the in-place constructor), the destination box's width check the first GetWidth() call
//   (expanded inline through GetDimensions, re-using the desc frame); every later call goes out of line, so the
//   expanded first calls are written through inline helpers (the landed 0x00535CD0-band rule of chunk 225). The two
//   late GetPixelFormat() temporaries are built in the dead `sourceFormat` slot. The success path is NESTED (`if (ok)
//   { ... return true; } return false;`): it keeps the callee-saved pushes at entry and puts the `mov al,1` epilogue
//   before the shared `xor al,al` one (flat early returns shrink-wrap the first test; a do/while(0) + break form puts
//   the false exit first).
// NF549 (2026-11-30; item 3, class move R522-7): was ?CanDoProperSignedConversion@CSurface_Methods@@QAE_NPBVC2DBoxI@@0ABVCPixelFormat@@@Z
//   (a row-local `_Methods` carrier with inline helper copies of GetPixelFormat / GetDimensions / GetWidth); now the private member
//   engine/CSurface.h declares (FABLE_RETAIL_CSURFACE_COPYFROMMEMORY_BODY: GetPixelFormat inline) on the landed 0x009F36E0 preamble.
//   GetWidth / GetHeight are the out-of-line 0x00415BD0 / 0x00415BF0 (FABLE_RETAIL_CSURFACE_SIZE_OUTOFLINE, declarations: with the
//   header's inline bodies the object emits pick-any copies that expand GetDimensions, NEQ there, measured); the one expanded first
//   GetWidth is written as its inline body, GetDimensions().X (GetDimensions inline, _DIMENSIONS_INLINE).
//   Ego_r.pdb ?CanDoProperSignedConversion@CSurface@@AAE_NPBVC2DBoxI@@0ABVCPixelFormat@@@Z.
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY_BODY
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_SIZE_OUTOFLINE
#include <stddef.h>
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/C2DBoxI.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"

bool CSurface::CanDoProperSignedConversion(const C2DBoxI* destRect, const C2DBoxI* sourceRect, const CPixelFormat& sourceFormat)
{
    CPixelFormat format = GetPixelFormat();
    if (format.IsSigned() || sourceFormat.IsSigned()) {
        if (!destRect || (destRect->TLX == 0 && destRect->TLY == 0
                          && destRect->BRX == GetDimensions().X && destRect->BRY == GetHeight())) {
            if (!sourceRect || (sourceRect->TLX == 0 && sourceRect->TLY == 0
                                && sourceRect->BRX == GetWidth() && sourceRect->BRY == GetHeight())) {
                if (!sourceFormat.IsSigned() && sourceFormat.GetByteColourDepth() == 4
                    && GetPixelFormat().IsSigned() && GetPixelFormat().GetByteColourDepth() == 2)
                    return true;
            }
        }
    }
    return false;
}
