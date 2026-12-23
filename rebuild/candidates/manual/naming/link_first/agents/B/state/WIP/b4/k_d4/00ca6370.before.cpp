// CBaseRenderer::~CBaseRenderer() -- DirectShow strmbase renderer destructor: CBaseRenderer's three vtables, StopStreaming, ClearPendingSample, delete the position pass-through and the input pin, then the members and ~CBaseFilter
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ??1CBaseRenderer@@UAE@XZ -- 216 bytes verified against Fable.exe 0x00CA6370
// Leaf: ??1CBaseRenderer@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA6370, 216 bytes, thiscall; built under /EHsc (state 6 for the body, 2-0 for the CAMEvent members);
//   seven unwind funclets 0x012169F0 .. 0x01216A32 (landed rows that include this source).
// Identity (proven, chunk 704 label): the DX9 SDK strmbase renbase.cpp destructor. It stores CBaseRenderer's vtables 0x012BF498 / 458 /
//   444 (see CBaseRenderer::CBaseRenderer 0x00CA61D0), ~CBaseVideoRenderer 0x00CA7310 tail-jumps here, and the body is the SDK's:
//   StopStreaming() 0x00CA4E30 and ClearPendingSample() 0x00CA4BF0 (slots 32 / 28 of 0x012BF498, called directly as in any destructor),
//   delete m_pPosition (+0x50; the CUnknown subobject of CRendererPosPassThru is at +8, so the scalar deleting destructor is called
//   through [m_pPosition+8]) and delete m_pInputPin (+0x78, CUnknown at +0), then the CCritSec members (DeleteCriticalSection inline;
//   the funclets call its out-of-line copy 0x00CA4870), the three CAMEvent members (~CAMEvent 0x00CB01B0) and ~CBaseFilter 0x00CAAAC0.
// Layout: engine/CBaseVideoRenderer.h and engine/CBasePin.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the overrides that fill the three class tables);
//   the ctlutil.h CPosPassThru (IMediaSeeking, CMediaPosition = IMediaPosition + CUnknown) and the renbase.h CRendererInputPin prefixes stand here for the two deletes.
// History: landed as CVolume_00ca6370 (classes named by address); re-authored on the strmbase hierarchy in naming wave 32 (family dshow).
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"
struct IMediaSeeking : public IUnknown { };                 // strmif.h (slots not used here)
struct IDispatch : public IUnknown { };                     // oaidl.h
struct IMediaPosition : public IDispatch { };               // control.h
class FABLE_AM_NOVTABLE CMediaPosition : public IMediaPosition, public CUnknown { };   // ctlutil.h
class CPosPassThru : public IMediaSeeking, public CMediaPosition { };                  // ctlutil.h: CUnknown at +8
class CRendererPosPassThru : public CPosPassThru { };                                  // ctlutil.h
struct IMemInputPin : public IUnknown { };                  // strmif.h
class FABLE_AM_NOVTABLE CBaseInputPin : public CBasePin, public IMemInputPin { };      // amfilter.h
class CRendererInputPin : public CBaseInputPin { };                                    // renbase.h

CBaseRenderer::~CBaseRenderer()
{
    StopStreaming();
    ClearPendingSample();

    // Delete any IMediaPosition implementation
    if (m_pPosition) {
        delete m_pPosition;
        m_pPosition = 0;
    }

    // Delete any input pin created
    if (m_pInputPin) {
        delete m_pInputPin;
        m_pInputPin = 0;
    }
}
