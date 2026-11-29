// CVolume::Clear(const CRGBColour& colour) -- locks the volume and writes the colour, converted to the volume's pixel format, into every texel (pixel by pixel, rows by the locked row pitch, slices by the slice pitch on top)
// Leaf: ?Clear@CVolume@@QAEXABVCRGBColour@@@Z
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A67950, 194 bytes (padded to 208), `ret 4`.
//   PDB name ?Clear@CVolume@@QAEXABVCRGBColour@@@Z.
// Callees: CVolume::Lock(unsigned long) 0x00A677D0, IDirect3DVolume9 GetDesc (slot 8) / UnlockBox (slot 10, inline
//   CVolume::Unlock), CPixelFormat::Initialise(D3DFORMAT) 0x009E3830, CPixelFormat::ConvertRGBToPFDData(const
//   CRGBColour&, unsigned char*) 0x009E3F60 (catalog "Graphics_CopyPixelsToBuffer"), GetByteColourDepth 0x009E3800
//   (called again for every texel). CVolume::Lock has its same-TU copy below: with only a declaration VC7.1 hoisted the
//   box's dimension loads out of the row/slice loops.
// Shape: one running destination pointer (read from the box before GetDesc) advanced by the row pitch after each row
//   and by the slice pitch after each slice; the three loop counts are strength-reduced count-downs.
// Layout: CVolume (Ego_r.pdb, 8 bytes) vptr +0, PD3DVolume +4.
// Re-port (2026-11-19): the row's local CRGBColour / CPixelFormat / C3DExtentsI models (and its local _D3DFORMAT enum) are replaced by the
//   shared engine/CRGBColour.h, engine/CPixelFormat.h and engine/C3DExtentsI.h (Ego_d.pdb: a C2DExtentsI base plus long Z). CPixelFormat
//   opt-ins: FABLE_RETAIL_CPIXELFORMAT, _BYTECOLOURDEPTH_OUTOFLINE, _CONVERTRGBTOPFDDATA_OUTOFLINE: both callees out of line, as retail calls them here.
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
#define FABLE_RETAIL_CPIXELFORMAT_CONVERTRGBTOPFDDATA_OUTOFLINE
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LOCK_BODY
#include "engine/Direct3D9Types.h"
#include "engine/CRGBColour.h"
#include "engine/CPixelFormat.h"
#include "engine/CVolume.h"
void CVolume::Clear(const CRGBColour& colour)
{
    CVolumeLockedBox box = Lock(0);
    unsigned char* dst = box.PMem;
    _D3DVOLUME_DESC desc;
    PD3DVolume->GetDesc(&desc);
    CPixelFormat format(desc.Format);
    for (long z = box.Dimensions.Z; z > 0; --z) {
        for (long y = box.Dimensions.Y; y > 0; --y) {
            unsigned char* texel = dst;
            for (long x = box.Dimensions.X; x > 0; --x) {
                format.ConvertRGBToPFDData(colour, texel);
                texel += format.GetByteColourDepth();
            }
            dst += box.RowPitch;
        }
        dst += box.SlicePitch;
    }
    Unlock();
}
