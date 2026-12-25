// CEnumMediaTypes::`scalar deleting destructor'(unsigned int flags) -- release the pin, restore the class table, optional delete
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??_GCEnumMediaTypes@@UAEPAXI@Z -- 43 bytes verified against Fable.exe 0x00CAB120
// Leaf: ??_GCEnumMediaTypes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CAB120, length 43 bytes; slot 7 of the class table 0x012BF6BC (no RTTI).
// Callees: CBasePin::Release (slot 2 of the pin's IPin table at +0x0C), operator delete 0x00BFE9BC when bit 0 of the flag is set.
// Naming (kit C_DSHOWTAB_1): the self was ??_GCVtable_012bf6bc@@UAEPAXI@Z; the class is engine/CEnumMediaTypes.h's.
#include "engine/CEnumMediaTypes.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC

inline CEnumMediaTypes::~CEnumMediaTypes()         // amfilter.cpp; its own copy stands at 0x00CA7B90
{
    m_pPin->Release();
}

// VC7.1 emits the class table (and the deleting destructor in it) with a constructor call; this helper is that call, nothing more.
namespace {
void* MakeOne(CEnumMediaTypes* from)
{
    return new CEnumMediaTypes(*from);
}
}
