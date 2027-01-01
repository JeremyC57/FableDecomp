// CBasePin::CBasePin(CHAR* pObjectName, ...) -- amfilter.cpp, the CHAR overload (it calls CUnknown(LPCSTR, LPUNKNOWN) 0x00CACB80).
// Leaf: ??0CBasePin@@QAE@PADPAVCBaseFilter@@PAVCCritSec@@PAJPBGW4_PinDirection@@@Z
// Flags: /O2 /Oy /W3 /GX
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CBasePin@@QAE@PADPAVCBaseFilter@@PAVCCritSec@@PAJPBGW4_PinDirection@@@Z -- 250 bytes verified against Fable.exe 0x00CAB370
// SDK abstract novtable interfaces preserved; no production vtable emitted.
// The SDK CBaseObject is CMyBaseObject in Fable (~CMyBaseObject 0x00CACAF0 in the unwind path), distinct from the engine CBaseObject.
// Layout: engine/CBasePin.h and engine/CBaseVideoRenderer.h, the SDK classes of amfilter.h and combase.h; the CHAR constructor of CUnknown is combase.h line 218.
// B_SH_DSHOW_CTORS (2026-12-22): the object-name parameter is CHAR*: this is the overload that calls CUnknown(LPCSTR, IUnknown*) 0x00CACB80. Bytes unchanged.
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
#define FABLE_RETAIL_CUNKNOWN_CHAR_CTOR
#include "engine/CBasePin.h"
#include <string.h>
#include <new>
extern "C" __declspec(dllimport) int __stdcall lstrlenW(const unsigned short*);                    // IAT 0x0143FE48
#ifdef _MSC_VER
static const REFERENCE_TIME MAX_TIME = 0x7FFFFFFFFFFFFFFFI64;                                       // refclock.h: maximum LONGLONG value
#else
static const REFERENCE_TIME MAX_TIME = 0x7FFFFFFFFFFFFFFFLL;
#endif

CBasePin::CBasePin(char* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, long* phr, const unsigned short* pName, PIN_DIRECTION dir)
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
