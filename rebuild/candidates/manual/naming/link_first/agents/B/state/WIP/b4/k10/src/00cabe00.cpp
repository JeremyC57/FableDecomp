// CEnumPins::CEnumPins(CBaseFilter* pFilter, CEnumPins* pEnumPins) -- strmbase amfilter.cpp: an enumerator over the filter's pins, fresh or continuing another one
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CEnumPins@@QAE@PAVCBaseFilter@@PAV0@@Z -- 198 bytes verified against Fable.exe 0x00CABE00
// Leaf: ??0CEnumPins@@QAE@PAVCBaseFilter@@PAV0@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CABE00, 198 bytes, EH-framed (the m_PinCache list 0x00CA7A10), thiscall, `ret 8`; stores the table 0x012BF69C.
// Callees: CBaseList::CBaseList 0x00CB12E0 and AddTail(list) 0x00CB1540 (wxlist.h), the filter's AddRef, GetPinVersion (slot 5) and GetPinCount (slot 6).
// Layout: engine/CEnumPins.h.
#define FABLE_RETAIL_CBASELIST_ADDTAIL_LIST
#include "engine/CEnumPins.h"

CEnumPins::CEnumPins(CBaseFilter* pFilter, CEnumPins* pEnumPins)
    : m_Position(0), m_PinCount(0), m_pFilter(pFilter), m_cRef(1), m_PinCache(0)
{
    m_pFilter->AddRef();
    if (!pEnumPins) {
        m_Version = m_pFilter->GetPinVersion();
        m_PinCount = m_pFilter->GetPinCount();
        return;
    }
    m_Position = pEnumPins->m_Position;
    m_PinCount = pEnumPins->m_PinCount;
    m_Version = pEnumPins->m_Version;
    m_PinCache.AddTail(&pEnumPins->m_PinCache);
}
