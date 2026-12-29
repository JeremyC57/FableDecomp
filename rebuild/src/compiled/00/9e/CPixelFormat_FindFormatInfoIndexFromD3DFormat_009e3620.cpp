// CPixelFormat::FindFormatInfoIndexFromD3DFormat(_D3DFORMAT format) -- index of the format's record in GD3DFormats, -1 when the end marker comes first
// Leaf: ?FindFormatInfoIndexFromD3DFormat@CPixelFormat@@SIJW4_D3DFORMAT@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E3620, 30 bytes, `__fastcall` (format in ecx). GD3DFormats 0x0129BA40 has records of 0x24 bytes and
//   ends with the record whose BitDepth is -1; the first record is compared before any end test, as the bytes show.
// Name: Ego_r.pdb 0x00B35470 and FableWin.pdb 0x0308CAB0 (public static __fastcall).
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_FINDFORMATINFOINDEX
#include "engine/Direct3D9Types.h"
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
