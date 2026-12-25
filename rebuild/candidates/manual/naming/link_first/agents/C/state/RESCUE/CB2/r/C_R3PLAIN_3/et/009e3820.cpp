// Behaviour test for 0x009E3820 CPixelFormat::GetColourDepth, linked with the row object: every index gives the BitDepth of its entry in
// GD3DFormats (the landed table 0x0129BA40).
// The landed table text defines the array by the name the row reads.
#include <stdio.h>

#include "fable_pixel_format_table.h"

class CD3DFormatInfo { public: long d3dFormat00, formatClass04, colourDepth08, alphaBits0C, redBits10, greenBits14, blueBits18, auxiliaryBits1C; bool linear20; };
extern const CD3DFormatInfo GD3DFormats[];
#define FablePixelFormatRecord const CD3DFormatInfo
#define g_FablePixelFormatTable GD3DFormats
#include "../src/compiled/01/29/CPixelFormat_Table_0129ba40.cpp"

class CPixelFormat { public: long FormatIndex; unsigned long GetColourDepth() const; };   // the row

int main()
{
    CPixelFormat format;
    for (long index = 0; index < FABLE_PIXEL_FORMAT_TABLE_COUNT; ++index)
    {
        format.FormatIndex = index;
        if (format.GetColourDepth() != static_cast<unsigned long>(g_FablePixelFormatTable[index].colourDepth08))
        {
            printf("FABLETLC_PIXEL_FORMAT_COLOUR_DEPTH FAIL index=%lu\n", static_cast<unsigned long>(index));
            return 1;
        }
    }

    if (
        g_FablePixelFormatTable[0].d3dFormat00 != 20 ||
        g_FablePixelFormatTable[1].colourDepth08 != 32 ||
        g_FablePixelFormatTable[18].colourDepth08 != 128 ||
        g_FablePixelFormatTable[31].d3dFormat00 != 0x31545844 ||
        g_FablePixelFormatTable[46].colourDepth08 != -1)
    {
        printf("FABLETLC_PIXEL_FORMAT_COLOUR_DEPTH FAIL table\n");
        return 2;
    }

    printf("FABLETLC_PIXEL_FORMAT_COLOUR_DEPTH PASS\n");
    return 0;
}
