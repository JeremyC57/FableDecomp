// CBaseRenderer::CBaseRenderer(REFCLSID, LPCTSTR, LPUNKNOWN, HRESULT*) -- DirectShow strmbase renderer constructor: CBaseFilter on the interface lock, CBaseRenderer's three vtables, the init list, the three critical sections, then Ready()
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ??0CBaseRenderer@@QAE@ABU_GUID@@PAGPAUIUnknown@@PAJ@Z -- 248 bytes verified against Fable.exe 0x00CA61D0
// Leaf: ??0CBaseRenderer@@QAE@ABU_GUID@@PBGPAUIUnknown@@PAJ@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA61D0, 248 bytes, thiscall, `ret 10h`; built under /EHsc (states 0-2 for the three CAMEvent members).
// Identity (proven, chunk 704 suggestion): the DX9 SDK strmbase renbase.cpp constructor. (1) The proven CBaseVideoRenderer ctor 0x00CA7360
//   calls it as its base (CBaseVideoRenderer : CBaseRenderer). (2) It stores 0x012BF498 (+0x00) / 0x012BF458 (+0x0C) / 0x012BF444 (+0x10):
//   0x012BF458 is CBaseRenderer's IBaseFilter vtable (the landed CBaseFilter::QueryInterface 0x00CA62D0: slots CBaseRenderer::Stop /
//   Pause / Run / GetState / FindPin) and 0x012BF498 slot 0 is CBaseRenderer::NonDelegatingQueryInterface 0x00CA4780; the destructor
//   storing them is ~CBaseRenderer 0x00CA6370 (chunk 704). (3) The body is the SDK's: CBaseFilter(pName, pUnk, &m_InterfaceLock (+0x7C),
//   RenderClass), m_RenderEvent / m_ThreadSignal(TRUE) / m_evComplete(TRUE), the zeroed state, m_bRepaintStatus(TRUE) +0xB0, the three
//   CCritSec members (InitializeCriticalSection, the import cached in a register) and Ready() (SetEvent on m_evComplete +0x5C).
// Callees: CBaseFilter::CBaseFilter 0x00CAC830, CAMEvent::CAMEvent 0x00CB0190, InitializeCriticalSection / SetEvent (imports).
// Layout: engine/CBaseVideoRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the overrides that fill the three class tables); _CTORS declares CCritSec's constructor.
// History: landed as CVolume_00ca61d0 (classes named by address, Leaf ??0CHeroExperienceDef@); re-authored on the strmbase hierarchy in
//   naming wave 32 (family dshow).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
#define FABLE_RETAIL_CBASEFILTER_QUERYINTERFACE_INLINE   // the class tables below refer to it: the thin row 0x00CA62D0 reads its copy from this file
#include "engine/CBaseVideoRenderer.h"

CBaseRenderer::CBaseRenderer(const GUID& RenderClass, const unsigned short* pName, IUnknown* pUnk, long* phr)
    : CBaseFilter(pName, pUnk, &m_InterfaceLock, RenderClass),
      m_evComplete(1),
      m_bAbort(0),
      m_pPosition(0),
      m_ThreadSignal(1),
      m_bStreaming(0),
      m_bEOS(0),
      m_bEOSDelivered(0),
      m_pMediaSample(0),
      m_dwAdvise(0),
      m_pQSink(0),
      m_pInputPin(0),
      m_bRepaintStatus(1),
      m_SignalTime(0),
      m_bInReceive(0),
      m_EndOfStreamTimer(0)
{
    Ready();
}
