// Leaf: ?FindFormatInfoIndexFromD3DFormat@CPixelFormat@@SIJW4_D3DFORMAT@@@Z
// Flags: /O2 /Oy /W3
// Ego_r 00B35470 and FableWin 0308CAB0 name this static member.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_FINDFORMATINFOINDEX
#include "engine/CPixelFormat.h"

long __fastcall CPixelFormat::FindFormatInfoIndexFromD3DFormat(_D3DFORMAT format)
{
    long index = 0;
    do {
        if (GD3DFormats[index].D3DFormat == format)
            return index;
        ++index;
    } while (GD3DFormats[index].BitDepth != -1);
    return -1;
}
