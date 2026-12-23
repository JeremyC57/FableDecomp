// CBaseInputPin::Notify(IBaseFilter* pSender, Quality q) -- strmbase amfilter.cpp: a quality notification reaching an input pin is ignored; E_POINTER for a null sender, else NOERROR
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?Notify@CBaseInputPin@@UAGJPAUIBaseFilter@@UtagQuality@@@Z -- 20 bytes verified against Fable.exe 0x00CA8E70
// Leaf: ?Notify@CBaseInputPin@@UAGJPAUIBaseFilter@@UtagQuality@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA8E70, 20 bytes, STDMETHODIMP on the IQualityControl part, `ret 20h` (this, pSender, the 0x18-byte Quality).
// Name: slot 3 of CRendererInputPin's IQualityControl table 0x012BF3AC. Shape: CheckPointer's two-constant select is `setne ; dec ; and`.
// Layout: engine/CRendererInputPin.h.
#include "engine/CRendererInputPin.h"

long __stdcall CBaseInputPin::Notify(IBaseFilter* pSender, Quality)
{
    CheckPointer(pSender, E_POINTER);
    return NOERROR;
}
