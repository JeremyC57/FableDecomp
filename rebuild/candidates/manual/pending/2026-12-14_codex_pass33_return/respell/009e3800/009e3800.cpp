// Leaf: ?GetByteColourDepth@CPixelFormat@@QBEKXZ
// Flags: /O2 /Oy /W3
// Ego_r 00B356B0 and FableWin 0308E900. The descriptor stores a signed bit count.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#include "engine/CPixelFormat.h"

unsigned long CPixelFormat::GetByteColourDepth() const
{
    return GD3DFormats[FormatIndex].BitDepth / 8;
}
