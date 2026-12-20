// CBaseInputPin::~CBaseInputPin() -- DirectShow amfilter.cpp: release the pin's allocator (+0x9c) and null it, then the CBasePin
//   destructor (@ 0x00CA7C80)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??1CBaseInputPin@@UAE@XZ -- 94 bytes verified against Fable.exe 0x00CA8940
// Leaf: ??1CBaseInputPin@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CA8940, oracle length 94 bytes. Built under /EHsc. EH state 0 covers the CBasePin
//   subobject while the allocator is released; no vptr store (amfilter.h declares the pin classes AM_NOVTABLE).
// Names (CX1 CX1_RIPIN_1): the vendor-proof line above (strmbase amfilter.obj, high). Was the made-up ??1CVolume_00ca8940@@QAE@XZ over a
//   CVolumeData_00ca8940 base (propagated label), which bound CBasePin's destructor 0x00CA7C80 as ??1CVolumeData_00ca8940@@QAE@XZ; it now
//   binds the landed ??1CBasePin@@UAE@XZ. Its one caller is CRendererInputPin's implicit destructor 0x00CA7200 (`jmp`).
// Model: the shared engine/CBasePin.h (FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23, 0x98 bytes); CBaseInputPin has no shared header, so it is
//   declared here with only the member this body uses (amfilter.h: CBasePin, IMemInputPin; m_pAllocator +0x9c), AM_NOVTABLE as in the SDK.
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "rebuild_abi.h"
#include "engine/CBasePin.h"

struct IMemAllocator : IUnknown {};
struct IMemInputPin : IUnknown {};

class __declspec(novtable) CBaseInputPin : public CBasePin, public IMemInputPin {
protected:
    IMemAllocator* m_pAllocator;                    // +0x9c
public:
    virtual ~CBaseInputPin();
};

CBaseInputPin::~CBaseInputPin()
{
    if (m_pAllocator != 0) {
        m_pAllocator->Release();
        m_pAllocator = 0;
    }
}
