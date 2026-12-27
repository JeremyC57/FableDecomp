// CEnumMediaTypes::CEnumMediaTypes(CBasePin*, CEnumMediaTypes*) -- DirectShow BaseClasses (amfilter.cpp): position 0, owning pin, count 1; AddRef the pin; a fresh enumerator takes the pin's media-type version, a clone copies the source enumerator's position and version
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CEnumMediaTypes@@QAE@PAVCBasePin@@PAV0@@Z -- 82 bytes verified against Fable.exe 0x00CABF70
// Leaf: ??0CEnumMediaTypes@@QAE@PAVCBasePin@@PAV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CABF70, 82 bytes (+14 int3), __fastcall `ret 8`, returns this; stores vtable 0x012BF6BC.
// Callees: CBasePin::AddRef through its IPin subobject (+0x0C, slot 1, no null test: a member call); CBasePin::GetMediaTypeVersion
// primary slot 4 (+0x10). Manifest label "CAudioIterator_Initialize" is descriptive.
// Shape: the argument-valued initialiser (m_pPin) stores before the vtable store, the immediates after it.
// Layout: engine/CEnumMediaTypes.h (kit C_DSHOWTAB_1), the class with its eight slots.
#include "engine/CEnumMediaTypes.h"

inline CEnumMediaTypes::~CEnumMediaTypes()       // 0x00CAB120 expands it; its own copy stands at 0x00CA7B90
{
    m_pPin->Release();
}

CEnumMediaTypes::CEnumMediaTypes(CBasePin* pPin, CEnumMediaTypes* pEnumMediaTypes)
    : m_Position(0), m_pPin(pPin), m_cRef(1)
{
    m_pPin->AddRef();
    if (pEnumMediaTypes == 0) {
        m_Version = m_pPin->GetMediaTypeVersion();
        return;
    }
    m_Position = pEnumMediaTypes->m_Position;
    m_Version = pEnumMediaTypes->m_Version;
}
