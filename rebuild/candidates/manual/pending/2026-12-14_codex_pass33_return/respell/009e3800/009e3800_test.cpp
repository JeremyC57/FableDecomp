#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#include "engine/CPixelFormat.h"
#include <stdio.h>

extern const CD3DFormatInfo GD3DFormats[] = {
    {(_D3DFORMAT)1,PF_TYPE_UNKNOWN,0}, {(_D3DFORMAT)2,PF_TYPE_RGBA,32},
    {(_D3DFORMAT)3,PF_TYPE_RGBA,24}, {(_D3DFORMAT)4,PF_TYPE_COMPRESSED_BOOLEAN_ALPHA,4},
    {(_D3DFORMAT)5,PF_TYPE_DEPTH,15}, {(_D3DFORMAT)6,PF_TYPE_UNKNOWN,-7},
    {(_D3DFORMAT)7,PF_TYPE_UNKNOWN,-9}, {(_D3DFORMAT)8,PF_TYPE_UNKNOWN,0x7fffffff},
    {(_D3DFORMAT)9,PF_TYPE_UNKNOWN,(-2147483647L-1)}
};
struct TestFormat : CPixelFormat {
    explicit TestFormat(long index) { FormatIndex = index; }
};
int main()
{
    const unsigned long expected[] = {0,4,3,0,1,0,~0UL,268435455UL,4026531840UL};
    for (int i=0; i<9; ++i) {
        const TestFormat format(i);
        if (format.GetByteColourDepth() != expected[i])
            return 1;
    }
    puts("009e3800_TEST PASS (9 descriptors)");
    return 0;
}
