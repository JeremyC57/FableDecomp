// CBasePin::QueryPinInfo(PIN_INFO*) -- DirectShow BaseClasses (amfilter.cpp, DX9-era lstrcpynW body): E_POINTER for a null pInfo; hand out the owning filter's IBaseFilter (AddRef'd), copy the pin name (at most 128 WCHARs) or an empty name, and the pin direction
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?QueryPinInfo@CBasePin@@UAGJPAU_PinInfo@@@Z -- 111 bytes verified against Fable.exe 0x00CA8420
// Leaf: ?QueryPinInfo@CBasePin@@UAGJPAU_PinInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA8420, 111 bytes (+1 int3), STDMETHODIMP: `this` on the stack is the IPin subobject (+0x0C),
// so m_pName +0x14 / m_dir +0x1C / m_pFilter +0x28 read at +8 / +0x10 / +0x1C.
// Callees: lstrcpynW (IAT 0x0143FF08); CBaseFilter::AddRef through its IBaseFilter vtable (+0x0C, slot 1).
// Shape: `pInfo->pFilter = m_pFilter` converts CBaseFilter* to IBaseFilter* with a null test (+0x0C); the AddRef re-reads m_pFilter.
// Later SDKs use StringCchCopyW here. Manifest label "GetWideStringData_CopyToOutput" is descriptive.
// Layout: engine/CBasePin.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the SDK signatures of the interface slots).
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"
extern "C" __declspec(dllimport) unsigned short* __stdcall lstrcpynW(unsigned short* destination, const unsigned short* source, int length);   // IAT 0x0143FF08

long __stdcall CBasePin::QueryPinInfo(_PinInfo* pInfo)
{
    if (pInfo == 0) return E_POINTER;   // CheckPointer(pInfo, E_POINTER)

    pInfo->pFilter = m_pFilter;
    if (m_pFilter) {
        m_pFilter->AddRef();
    }

    if (m_pName) {
        lstrcpynW(pInfo->achName, m_pName, sizeof(pInfo->achName) / sizeof(pInfo->achName[0]));
    } else {
        pInfo->achName[0] = 0;
    }

    pInfo->dir = m_dir;

    return 0;
}
