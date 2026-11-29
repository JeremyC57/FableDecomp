// CSurface::CopyFromUnsignedDataToSignedSurface(const unsigned char* src, const CPixelFormat& srcFormat, unsigned long srcPitch) -- lock the surface and convert each 4-byte unsigned source pixel into a 2-byte signed one (bytes 1 and 2, biased by 0x80), row by row, then unlock
//   desc (and keeps the Pitch read after the entry test), ours keeps a separate 0x10-byte lock slot (0x58 frame), so ebx is
//   pushed late and the register allocation follows
// Leaf: ?CopyFromUnsignedDataToSignedSurface@CSurface@@AAEXPBXABVCPixelFormat@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F36E0, 253 bytes (+3 int3 padding), `ret 0Ch` (srcFormat is never read).
// Fix (retry 10): CSurface::Lock needs its body in the TU (with only the declaration VC7.1 treated the returned locked rect as
//   unaliased and hoisted its loads out of the loops); since HP6 that body is the header's LOCK_BODY copy, not a same-TU strong one.
// Callees: CSurface::Lock(unsigned long) 0x009F33E0 (16-byte CSurfaceLockedRect by hidden pointer, as in the landed
//   SetPixel 0x009F4120), IDirect3DSurface9::GetDesc (COM slot 12) for the inline GetWidth()/GetHeight(),
//   IDirect3DSurface9::UnlockRect (slot 14).
// Layout: CSurface (+4 PD3DSurface); the locked rect {Dimensions, Pitch +8, PMem +0xc}.
// Shape: both loop bounds re-query the surface description each pass (inline GetDimensions().Y / .X: two separate
//   desc frames, the inner one re-using the dead lock result); the source row pointer is a local homed in the `src`
//   slot (the entry self-copy); the row strides `srcPitch / 4 * 4` and `Pitch / 2 * 2` (unsigned: `shr ; shl`) are
//   loop invariants hoisted after the entry test.
// Tried: strides as locals at the top of the row loop (0x5c frame), the lock result in its own block with the strides
//   taken inside it, the lock through an inline LockRows(flags, stride) helper: the lock slot is never shared.
// Header port (HP6, 2026-11-29; RHP5-2, one header-lane unit with the self rename): the local CSurface / D3D / C2DExtentsI /
//   CSurfaceLockedRect models and the same-TU strong Lock copy are dropped for engine/CSurface.h, in the landed 0x009F3B00 form:
//   Lock is the header's FABLE_RETAIL_CSURFACE_LOCK_BODY (the owner 0x009F33E0's body, noinline inline: a pick-any copy, EQ at
//   0x009F33E0 under FABLE_RETAIL_C2DEXTENTSI_INITIALISE), GetDimensions / GetWidth / GetHeight / Unlock the header inlines. The self
//   is respelled to the private PDB member the header declares under _COPYFROMMEMORY_BODY (Ego_r.pdb + FableWin.pdb
//   ?CopyFromUnsignedDataToSignedSurface@CSurface@@AAEXPBXABVCPixelFormat@@J@Z; was the stand-in QAEXPBEABVCPixelFormat@@K@Z):
//   `const void*` source (read through a `const unsigned char*` copy) and a `long` pitch whose stride stays unsigned (`shr ; shl`).
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY_BODY
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_LOCK
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#include <stddef.h>
#include <string.h>
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/C2DBoxI.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"

void CSurface::CopyFromUnsignedDataToSignedSurface(const void* src, const CPixelFormat& srcFormat, long srcPitch)
{
    CSurfaceLockedRect locked = Lock(0);
    unsigned char* destRow = locked.PMem;
    const unsigned char* srcRow = (const unsigned char*)src;
    for (unsigned long y = 0; y < GetHeight(); ++y) {
        unsigned char* dest = destRow;
        const unsigned char* source = srcRow;
        for (unsigned long x = 0; x < GetWidth(); ++x) {
            dest[0] = source[1] + 0x80;
            dest[1] = source[2] + 0x80;
            dest += 2;
            source += 4;
        }
        srcRow += (unsigned long)srcPitch / 4 * 4;
        destRow += (unsigned long)locked.Pitch / 2 * 2;
    }
    Unlock();
}
