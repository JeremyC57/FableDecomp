// CVolume::DrawBox(const C3DBoxI& area, const CRGBColour& colour) -- locks the volume, clamps the box to the volume's
// width/height/depth and writes the colour, converted to the volume's pixel format, into every texel of the box
// Leaf: ?DrawBox@CVolume@@QAEXABVC3DBoxI@@ABVCRGBColour@@@Z
// Identity (audit h3c2b, 2026-11-20): Ego_r.pdb 0x00BE8FB0 / FableWin.pdb 0x033302A0 ?DrawBox@CVolume@@QAEXABVC3DBoxI@@ABVCRGBColour@@@Z, the
//   function directly after ?Clear@CVolume@@QAEXABVCRGBColour@@@Z in both PDBs (Ego_r: Lock, CopyFromMemoryAutoSwizzle, Clear, DrawBox = retail
//   0x00A677D0, 0x00A67860, 0x00A67950, 0x00A67A20) with this row's parameter list. No PDB has a CVolume::ClearArea (the earlier name was the
//   catalog's "CSurface ClearArea" label moved to CVolume).
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A67A20, 599 bytes, `ret 8`. Catalog row "CSurface ClearArea" is CVolume's (the
//   IDirect3DVolume9 GetDesc slot 8 / UnlockBox slot 10, the CVolume::Lock 0x00A677D0 call).
// Callees: CVolume::Lock(unsigned long) 0x00A677D0 (same-TU copy, below),
//   CPixelFormat::Initialise(D3DFORMAT) 0x009E3830, ConvertRGBToPFDData 0x009E3F60, GetByteColourDepth 0x009E3800.
// Shape: the landed CVolume::Clear 0x00A67950 and CSurface::ClearArea 0x009F4190 (member-by-member box copy -- a struct
//   copy loads the fields in another order; the format through the inline CVolume::GetPixelFormat (Ego_r.pdb / FableWin.pdb
//   ?GetPixelFormat@CVolume@@QBE?AVCPixelFormat@@XZ: GetDesc, then CPixelFormat(desc.Format)); inline GetWidth/GetHeight/GetDepth
//   each re-read the description; unsigned clamp compares).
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
#define FABLE_RETAIL_CVOLUME_DESC_ACCESSORS
#include "engine/Direct3D9Types.h"
#include "engine/CRGBColour.h"
#include "engine/CPixelFormat.h"
#include "engine/CVolume.h"
class C3DBoxI { public: long Left, Top, Right, Bottom, Front, Back; };
void CVolume::DrawBox(const C3DBoxI& area, const CRGBColour& colour)
{
    CVolumeLockedBox locked = Lock(0);
    CPixelFormat format = GetPixelFormat();
    C3DBoxI box;
    box.Left = area.Left;
    box.Top = area.Top;
    box.Right = area.Right;
    box.Bottom = area.Bottom;
    box.Front = area.Front;
    box.Back = area.Back;
    if (box.Left < 0)
        box.Left = 0;
    else if ((unsigned long)box.Left > GetWidth())
        box.Left = GetWidth();
    if (box.Top < 0)
        box.Top = 0;
    else if ((unsigned long)box.Top > GetHeight())
        box.Top = GetHeight();
    if (box.Front < 0)
        box.Front = 0;
    else if ((unsigned long)box.Front > GetDepth())
        box.Front = GetDepth();
    if (box.Right < 0)
        box.Right = 0;
    else if ((unsigned long)box.Right > GetWidth())
        box.Right = GetWidth();
    if (box.Bottom < 0)
        box.Bottom = 0;
    else if ((unsigned long)box.Bottom > GetHeight())
        box.Bottom = GetHeight();
    if (box.Back < 0)
        box.Back = 0;
    else if ((unsigned long)box.Back > GetDepth())
        box.Back = GetDepth();
    unsigned char* dst = locked.PMem + format.GetByteColourDepth() * box.Left + locked.SlicePitch * box.Front + locked.RowPitch * box.Top;
    for (long z = box.Front; z < box.Back; ++z) {
        for (long y = box.Top; y < box.Bottom; ++y) {
            unsigned char* texel = dst;
            for (long x = box.Left; x < box.Right; ++x) {
                format.ConvertRGBToPFDData(colour, texel);
                texel += format.GetByteColourDepth();
            }
            dst += locked.RowPitch;
        }
        dst += locked.SlicePitch;
    }
    Unlock();
}
