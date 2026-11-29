// CVolume::CopyFromMemoryAutoSwizzle(void* data, long rowPitch, long slicePitch) -- locks the volume and copies a linear source image into it row by row (width * bytes-per-pixel per row, the source and destination pitches stepped separately); no swizzle on PC
// Leaf: ?CopyFromMemoryAutoSwizzle@CVolume@@QAEXPAXJJ@Z
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A67860, 237 bytes (padded to 240), `ret 0Ch`.
//   PDB name ?CopyFromMemoryAutoSwizzle@CVolume@@QAEXPAXJJ@Z.
// Callees: CVolume::Lock(unsigned long) 0x00A677D0 (CVolumeLockedBox by value), IDirect3DVolume9 GetDesc (slot 8) and
//   UnlockBox (slot 10, the inline CVolume::Unlock), CPixelFormat::Initialise(D3DFORMAT) 0x009E3830,
//   CPixelFormat::GetByteColourDepth 0x009E3800; the row copy is the memcpy intrinsic (`rep movsd ; rep movsb`).
// Shape: two slice pointers stepped by the two slice pitches, two row pointers by the row pitches; the loop counts
//   are strength-reduced into count-down frame words (the row count homed in the dead `data` argument slot).
// Layout: CVolume (Ego_r.pdb, 8 bytes) vptr +0, PD3DVolume +4 (landed CVolume siblings 0x00A674E0 / 0x00A67480).
// Re-port (2026-11-19): the row's local CRGBColour / CPixelFormat / C3DExtentsI models (and its local _D3DFORMAT enum) are replaced by the
//   shared engine/CRGBColour.h, engine/CPixelFormat.h and engine/C3DExtentsI.h (Ego_d.pdb: a C2DExtentsI base plus long Z). CPixelFormat
//   opt-ins: FABLE_RETAIL_CPIXELFORMAT, _BYTECOLOURDEPTH_OUTOFLINE: GetByteColourDepth out of line, as retail calls it here.
//   The format is built by the header's inline CPixelFormat(_D3DFORMAT) constructor (FableWin.pdb ??0CPixelFormat@@QAE@W4_D3DFORMAT@@@Z: Initialise only, no -1 store).
// Same-TU copy: CVolume::Lock is the retail TU-mate 0x00A677D0, written verbatim as the landed owner row over the owner's own D3D /
//   CVolume declarations (the earlier noinline stand-in body is gone); it stays a call here, as in retail (`call 0A677D0h`), with no
//   inline control.
// Header port (HP4, 2026-11-29; the whole-set LNK2005 on ?Lock@CVolume@@QAE?AVCVolumeLockedBox@@K@Z, HP2 landing): the local D3D /
//   CVolumeLockedBox / CVolume models are replaced by the new engine/CVolume.h (FABLE_RETAIL_CVOLUME). The same-TU strong copy of
//   CVolume::Lock 0x00A677D0 becomes the header's noinline inline body (FABLE_RETAIL_CVOLUME_LOCK_BODY): still visible to this TU, as
//   retail's TU-mate was, but a pick-any COMDAT, so the five TU-mates no longer define it strongly. Leaf raw-equal HEAD v new.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LOCK_BODY
#include "engine/Direct3D9Types.h"
#include "engine/CRGBColour.h"
#include "engine/CPixelFormat.h"
#include <string.h>
#include "engine/CVolume.h"
void CVolume::CopyFromMemoryAutoSwizzle(void* data, long rowPitch, long slicePitch)
{
    CVolumeLockedBox box = Lock(0);
    _D3DVOLUME_DESC desc;
    PD3DVolume->GetDesc(&desc);
    unsigned long bytesPerPixel;
    {
        CPixelFormat format(desc.Format);
        bytesPerPixel = format.GetByteColourDepth();
    }
    for (long z = 0; z < box.Dimensions.Z; ++z)
        for (long y = 0; y < box.Dimensions.Y; ++y)
            memcpy(box.PMem + z * box.SlicePitch + y * box.RowPitch, (unsigned char*)data + z * slicePitch + y * rowPitch,
                   box.Dimensions.X * bytesPerPixel);
    Unlock();
}
