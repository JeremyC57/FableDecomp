// CBasePin::CBasePin(TCHAR* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, HRESULT* phr, const wchar_t* pName, PIN_DIRECTION dir) -- DirectShow base-classes pin constructor (UNICODE build: wide object name): CUnknown base, no name/connection, the direction, lock and filter stored, run-time-error/reconnect/try-types flags clear, no quality sink, type version 1, an empty media type, tStart 0, tStop MAX_TIME, rate 1.0; the pin name is copied into a new wide-string buffer when given
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CBasePin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBGW4_PinDirection@@@Z -- 250 bytes verified against Fable.exe 0x00CAC070
// Leaf: ??0CBasePin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBGW4_PinDirection@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CAC070, length 248 bytes (`ret 18h`, EH frame: state 0 after the CUnknown base,
// state 1 after the media type).
// Label correction: the manifest calls this "CEnginePrimitiveTypeInfo::InitializeEntry" (propagated); the body is amfilter.cpp
// CBasePin::CBasePin with a TCHAR* object name -- its only callers construct CBaseInputPin / CBaseOutputPin (0x00CAC260
// landed as "CEntryRecord" stores m_pAllocator/m_bReadOnly/m_bFlushing/m_SampleProps of CBaseInputPin).
// Callees: CUnknown::CUnknown(const WCHAR*, IUnknown*) @ 0x00CACC80, CMediaType::CMediaType() @ 0x00CB1D00 (labelled "CEntry"),
// lstrlenW (import @ 0x0143FE48), operator new @ 0x00BFEA1A; the copy is the intrinsic memcpy (`rep movsd ; rep movsb`).
// Layout: engine/CBasePin.h, the SDK class (amfilter.h), shared with the CHAR twin 0x00CAB370 (m_pName +0x14, m_Connected +0x18, m_dir +0x1c,
// m_pLock +0x20, flags +0x24..+0x26, m_pFilter +0x28, m_pQSink +0x2c, m_TypeVersion +0x30, m_mt +0x34, m_tStart +0x80,
// m_tStop +0x88, m_dRate +0x90); the base CMyBaseObject (the SDK CBaseObject, renamed by Fable) comes with it.
// B_SH_DSHOW_CTORS (2026-12-22): the object-name parameter is WCHAR*: this is the overload that calls CUnknown(LPCWSTR, IUnknown*) 0x00CACC80. Bytes unchanged.
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
#include "engine/CBasePin.h"
#include <string.h>
#include <new>
extern "C" __declspec(dllimport) int __stdcall lstrlenW(const unsigned short*);                    // IAT 0x0143FE48
#ifdef _MSC_VER
static const REFERENCE_TIME MAX_TIME = 0x7FFFFFFFFFFFFFFFI64;                                       // refclock.h: maximum LONGLONG value
#else
static const REFERENCE_TIME MAX_TIME = 0x7FFFFFFFFFFFFFFFLL;
#endif

CBasePin::CBasePin(unsigned short* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, long* phr, const unsigned short* pName, PIN_DIRECTION dir)
    : CUnknown(pObjectName, 0), m_pName(0), m_Connected(0), m_dir(dir), m_pLock(pLock), m_bRunTimeError(false), m_bCanReconnectWhenActive(false),
      m_bTryMyTypesFirst(false), m_pFilter(pFilter), m_pQSink(0), m_TypeVersion(1), m_tStart(), m_tStop(MAX_TIME), m_dRate(1.0)
{
    if (pName) {
        unsigned long nameLen = lstrlenW(pName) + 1;
        m_pName = new unsigned short[nameLen];
        if (m_pName) {
            memcpy(m_pName, pName, nameLen * sizeof(unsigned short));
        }
    }
}
