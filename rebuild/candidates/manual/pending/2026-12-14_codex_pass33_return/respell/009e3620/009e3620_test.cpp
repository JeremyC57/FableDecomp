#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#ifdef FABLE_TEST_DEPTH
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#endif
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_FINDFORMATINFOINDEX
#include "engine/CPixelFormat.h"

extern const CD3DFormatInfo GD3DFormats[] = {
    { (_D3DFORMAT)11, PF_TYPE_RGBA, 32 },
    { (_D3DFORMAT)12, PF_TYPE_DEPTH, 16 },
    { (_D3DFORMAT)16, PF_TYPE_RGBA, 24 },
    { (_D3DFORMAT)12, PF_TYPE_RGBA, 8 },
    { (_D3DFORMAT)40, PF_TYPE_UNKNOWN, 0 },
    { (_D3DFORMAT)41, PF_TYPE_UNKNOWN, -1 },
    { (_D3DFORMAT)42, PF_TYPE_RGBA, 24 }
};

#ifdef FABLE_TEST_DEPTH
struct TestFormat : CPixelFormat {
    explicit TestFormat(long index) { FormatIndex = index; }
};
#endif

int main()
{
    for (int n = 0; n < 8192; ++n) {
        long expected = -1;
        switch (n) {
        case 11: expected = 0; break;
        case 12: expected = 1; break;
        case 16: expected = 2; break;
        case 40: expected = 4; break;
        }
        long found = CPixelFormat::FindFormatInfoIndexFromD3DFormat((_D3DFORMAT)n);
        if (found != expected)
            return 1;
#ifdef FABLE_TEST_DEPTH
        if (found >= 0) {
            const unsigned long bytes[] = {4, 2, 3, 1, 0};
            if (TestFormat(found).GetByteColourDepth() != bytes[found])
                return 2;
        }
#endif
    }
    puts("009e3620_TEST PASS 8192 lookups");
    return 0;
}
