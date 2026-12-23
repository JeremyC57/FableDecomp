// CBasePin::Notify(IBaseFilter*, Quality) -- strmbase amfilter.cpp: not implemented by the base pin
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?Notify@CBasePin@@UAGJPAUIBaseFilter@@UtagQuality@@@Z -- 8 bytes verified against Fable.exe 0x00CA8590
// Leaf: ?Notify@CBasePin@@UAGJPAUIBaseFilter@@UtagQuality@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA8590; slot 3 of the IQualityControl table 0x012BF748.
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"
long __stdcall CBasePin::Notify(IBaseFilter*, Quality) { return 0x80004001L; }   // E_NOTIMPL
