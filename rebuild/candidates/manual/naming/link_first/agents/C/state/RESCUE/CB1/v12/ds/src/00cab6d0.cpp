// CMediaSample::`scalar deleting destructor'(unsigned int flags) -- delete the media type when one is held, restore the class table, optional delete
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??_GCMediaSample@@UAEPAXI@Z -- 44 bytes verified against Fable.exe 0x00CAB6D0
// Leaf: ??_GCMediaSample@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CAB6D0, length 41 bytes; slot 21 of the class table 0x012BF6E0 (no RTTI).
// Callees: DeleteMediaType(_AMMediaType*) 0x00CB1F20, operator delete 0x00BFE9BC when bit 0 of the flag is set.
// Naming (kit C_DSHOWTAB_1): the self was ??_GCBufferedReader_00cab6d0@@UAEPAXI@Z; the class is engine/CMediaSample.h's.
#include "engine/CMediaSample.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC

inline CMediaSample::~CMediaSample()               // amfilter.cpp; its own copy stands at 0x00CA8FE0
{
    if (m_pMediaType) {
        DeleteMediaType(m_pMediaType);
    }
}

// VC7.1 emits the class table (and the deleting destructor in it) with a constructor call; this helper is that call, nothing more.
namespace {
void* MakeOne(CMediaSample* from)
{
    return new CMediaSample(*from);
}
}
