// Grade: RELOCATION_MATCH with cl 13.10.3077 (RTM); the DDK 13.10.4035 build emits a different /GS prologue for this body.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?ChangeOutputFormat@CDynamicOutputPin@@QAEJPBU_AMMediaType@@_J1N@Z -- 194 bytes verified against Fable.exe 0x00CAC4A0
// CDynamicOutputPin::ChangeOutputFormat(const AM_MEDIA_TYPE*, REFERENCE_TIME, REFERENCE_TIME, double) -- DirectShow amfilter.cpp: copy the media type into a CMediaType temporary, apply it through ChangeMediaType and, when that succeeds, DeliverNewSegment (virtual slot 22) with the segment start, stop and rate; returns the first failing HRESULT, else S_OK
// Leaf: ?ChangeOutputFormat@CDynamicOutputPin@@QAEJPBU_AMMediaType@@_J1N@Z
// Flags: /EHsc /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAC4A0, 194 bytes (+ int3 padding), `ret 1Ch`; EH frame (handler 0x012170E8) and a /GS
//   cookie (0x0139C8A8, __security_check_cookie 0x00BFE9F9).
// Names (CX1 CX1_MTYPE_1): the vendor-proof line above (strmbase amfilter.cpp, high confidence; DX9 SDK amfilter.h declares
//   `HRESULT ChangeOutputFormat(const AM_MEDIA_TYPE *pmt, REFERENCE_TIME tSegmentStart, REFERENCE_TIME tSegmentStop, double dSegmentRate)`
//   on CDynamicOutputPin). The landed name CEngineScreenEffectRenderer::OnRenderEffect was a propagated manifest label (no PDB
//   set has it at this address); its four `long` arguments are the two 64-bit REFERENCE_TIMEs (same stack words). The type setter
//   0x00CAB990 is CDynamicOutputPin::ChangeMediaType (its landed self ?ChangeMediaType@CDynamicOutputPin@@QAEJPBVCMediaType@@@Z,
//   which this row now binds; it bound a made-up SetMediaType spelling). The struct tag is strmif.h's _AMMediaType, which VC7.1 mangles.
// Model: the shared engine/CDynamicOutputPin.h (FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23, as the landed CDynamicOutputPin::Disconnect 0x00CA97A0)
//   with the opt-in FABLE_RETAIL_CDYNAMICOUTPUTPIN_CHANGEOUTPUTFORMAT (the two amfilter.h members); CMediaType from engine/CMediaType.h.
// Callees: CMediaType::CMediaType(const AM_MEDIA_TYPE&, HRESULT*) 0x00CB1D60 (CopyMediaType 0x00CB1BD0, the HRESULT stored through
//   phr on failure) and CMediaType::~CMediaType 0x00CB1CC0 (FreeMediaType); DeliverNewSegment is a virtual call (slot 22, +0x58).
// Shape: the 0x48-byte CMediaType temporary (EH state 0) is destroyed on each return path; `if (FAILED(hr)) return hr;` twice,
//   then `return S_OK` (`xor eax,eax`).
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CHANGEOUTPUTFORMAT
#include "rebuild_abi.h"
#include "engine/CDynamicOutputPin.h"

long CDynamicOutputPin::ChangeOutputFormat(const _AMMediaType* pmt, REFERENCE_TIME tSegmentStart, REFERENCE_TIME tSegmentStop, double dSegmentRate)
{
    CMediaType mediaType(*pmt, 0);
    long hr = ChangeMediaType(&mediaType);
    if (hr < 0)
        return hr;
    hr = DeliverNewSegment(tSegmentStart, tSegmentStop, dSegmentRate);
    if (hr < 0)
        return hr;
    return 0;
}
