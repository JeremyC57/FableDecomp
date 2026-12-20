// Behaviour test for 0x009E3800 CPixelFormat::GetByteColourDepth (the header inline under FABLE_RETAIL_CPIXELFORMAT_CONVERT): the
// format's GD3DFormats BitDepth divided by 8. FormatIndex (+0x00) is protected, so the test sets it through the object's bytes.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_CONVERT
#include "engine/CPixelFormat.h"
#include <cstdio>
#include <cstring>

const CD3DFormatInfo GD3DFormats[4] = {
    { (_D3DFORMAT)0, PF_TYPE_RGBA, 8 }, { (_D3DFORMAT)0, PF_TYPE_RGBA, 16 },
    { (_D3DFORMAT)0, PF_TYPE_RGBA, 24 }, { (_D3DFORMAT)0, PF_TYPE_RGBA, 32 } };

int main()
{
    for (long i = 0; i < 4; ++i) {
        CPixelFormat format; std::memcpy(&format, &i, 4);
        if (format.GetByteColourDepth() != (unsigned long)(i + 1)) { std::printf("FAIL %ld\n", i); return 1; }
    }
    std::printf("OK_009e3800\n");
    return 0;
}
