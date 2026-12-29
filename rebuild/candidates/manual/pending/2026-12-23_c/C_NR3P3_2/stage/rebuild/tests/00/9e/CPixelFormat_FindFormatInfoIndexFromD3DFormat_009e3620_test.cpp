// Behaviour test for 0x009E3620 CPixelFormat::FindFormatInfoIndexFromD3DFormat, linked with the row object: the format table GD3DFormats 0x0129BA40
// is a short one of the test.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_FINDFORMATINFOINDEX
#include "engine/Direct3D9Types.h"
#include "engine/CPixelFormat.h"
#include <stdio.h>

#define F(n) ((_D3DFORMAT)(n))
extern const CD3DFormatInfo GD3DFormats[] = {
    { F(100), PF_TYPE_NULL,  -1, 0, 0, 0, 0, 0, false },            // the end mark of the first record is not looked at
    { F(101), PF_TYPE_RGBA,  32, 0, 0, 0, 0, 0, false },
    { F(102), PF_TYPE_RGBA,  24, 0, 0, 0, 0, 0, false },
    { F(101), PF_TYPE_DEPTH, 16, 0, 0, 0, 0, 0, false },
    { F(103), PF_TYPE_RGBA,   0, 0, 0, 0, 0, 0, false },
    { F(104), PF_TYPE_RGBA,  -1, 0, 0, 0, 0, 0, false },            // the end: its format does not count
    { F(105), PF_TYPE_RGBA,  32, 0, 0, 0, 0, 0, false },
};

int main()
{
    int bad = 0;
    if (CPixelFormat::FindFormatInfoIndexFromD3DFormat(F(100)) != 0) bad |= 1;
    if (CPixelFormat::FindFormatInfoIndexFromD3DFormat(F(101)) != 1) bad |= 2;           // the first of two
    if (CPixelFormat::FindFormatInfoIndexFromD3DFormat(F(102)) != 2) bad |= 4;
    if (CPixelFormat::FindFormatInfoIndexFromD3DFormat(F(103)) != 4) bad |= 8;
    if (CPixelFormat::FindFormatInfoIndexFromD3DFormat(F(104)) != -1) bad |= 16;
    if (CPixelFormat::FindFormatInfoIndexFromD3DFormat(F(105)) != -1) bad |= 32;
    if (bad) { printf("BEHAVIOR_FAIL %d\n", bad); return 1; }
    printf("BEHAVIOR_PASS\n");
    return 0;
}
