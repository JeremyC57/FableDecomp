#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
// CPixelFormat::GetColourDepth, retail PC 0x009E3820: the bit depth of the format's entry in GD3DFormats.
// Leaf: ?GetColourDepth@CPixelFormat@@QBEKXZ
// Name and const: Ego_r.pdb and FableWin.pdb, lib_pixel_format.obj; CD3DFormatInfo::BitDepth is at +0x08.
#include "engine/CPixelFormat.h"

unsigned long CPixelFormat::GetColourDepth() const
{
    return GD3DFormats[FormatIndex].BitDepth;
}
