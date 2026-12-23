// CBaseInputPin::CBaseInputPin(TCHAR* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, HRESULT* phr, LPCWSTR pPinName) -- strmbase amfilter.cpp: an input pin without allocator, sample properties cleared
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CBaseInputPin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBG@Z -- 84 bytes verified against Fable.exe 0x00CAC260
// Leaf: ??0CBaseInputPin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBG@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAC260, 84 bytes, thiscall, `ret 14h`; no table is stored (AM_NOVTABLE).
// Callee: CBasePin::CBasePin 0x00CAC070 with the same five values and PINDIR_INPUT. Caller: CRendererInputPin::CRendererInputPin 0x00CA4F40.
// Layout: engine/CRendererInputPin.h.
#include "engine/CRendererInputPin.h"

extern "C" void* __cdecl memset(void* dst, int c, unsigned int n);
#pragma intrinsic(memset)
#define ZeroMemory(Destination, Length) memset((Destination), 0, (Length))

CBaseInputPin::CBaseInputPin(unsigned short* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, long* phr, const unsigned short* pPinName)
    : CBasePin(pObjectName, pFilter, pLock, phr, pPinName, PINDIR_INPUT),
      m_pAllocator(0),
      m_bReadOnly(false),
      m_bFlushing(false)
{
    ZeroMemory(&m_SampleProps, sizeof(m_SampleProps));
}
