// Leaf: ??4CLipSyncPhonemeSample@@QAEAAV0@ABV0@@Z
// CLipSyncPhonemeSample::operator=(const CLipSyncPhonemeSample& other) -- the name (+0, CCharString::operator= @ 0x0099EFB0) and the dword at +4 copied, then the counted pointer at +8/+0xc assigned: when the count blocks differ the old block is released (references decremented, object destroyed and block freed at zero), the new object and block stored and the new block's references incremented
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A49CE0, length 96 bytes.
// Callees: CCharString::operator= @ 0x0099EFB0, operator delete @ 0x00BFE9BC. Shape: the source in edi (its object loaded into edi between the block compare and its branch: both source fields are read into locals before the `if`), the new block in ebx, `ret 4`.
#define FABLE_RETAIL_CLIPSYNCPHONEMESAMPLE_ASSIGN
#include "engine/CLipSyncPhonemeSample.h"

CLipSyncPhonemeSample& CLipSyncPhonemeSample::operator=(const CLipSyncPhonemeSample& other)
{
    Symbol = other.Symbol;
    ID = other.ID;
    SampleFrame = other.SampleFrame;
    return *this;
}
