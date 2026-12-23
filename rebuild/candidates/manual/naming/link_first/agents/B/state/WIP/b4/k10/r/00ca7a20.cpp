// CEnumPins::~CEnumPins() -- strmbase amfilter.cpp: release the filter, then the implicit destructor of the pin cache (~CBaseList 0x00CB1890)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??1CEnumPins@@UAE@XZ -- 88 bytes verified against Fable.exe 0x00CA7A20
// Leaf: ??1CEnumPins@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA7A20, 88 bytes; vftable 0x012BF69C (seven IEnumPins slots, then the deleting destructor 0x00CAAF90).
//   m_pFilter->Release() is a virtual call through CBaseFilter's IBaseFilter subobject at +0x0C (`add eax,0Ch ; push eax ; call [ecx+8]`).
//   EH state 0 covers the body; its funclet 0x01216C00 calls ~CGenericList<CBasePin> 0x00CA7A10.
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"
#include "engine/CBaseList.h"
struct IEnumPins : IUnknown {                   // strmif.h
    virtual long __stdcall Next(unsigned long, IPin**, unsigned long*) = 0;
    virtual long __stdcall Skip(unsigned long) = 0;
    virtual long __stdcall Reset() = 0;
    virtual long __stdcall Clone(IEnumPins**) = 0;
};
class CEnumPins : public IEnumPins {            // amfilter.h, 0x30 bytes (the model of the landed 0x00CABED0)
    int                    m_Position;          // +0x04
    int                    m_PinCount;          // +0x08
    CBaseFilter*           m_pFilter;           // +0x0C
    long                   m_Version;           // +0x10
    long                   m_cRef;              // +0x14
    CGenericList<CBasePin> m_PinCache;          // +0x18
public:
    CEnumPins(CBaseFilter*, CEnumPins*);                                    // 0x00CABE00
    virtual ~CEnumPins();
    long __stdcall QueryInterface(const GUID&, void**);                     // 0x00CA7A80
    unsigned long __stdcall AddRef();                                       // 0x00CA7AE0
    unsigned long __stdcall Release();                                      // 0x00CA7B00
    long __stdcall Next(unsigned long, IPin**, unsigned long*);             // 0x00CAAFC0
    long __stdcall Skip(unsigned long);                                     // 0x00CAB0E0
    long __stdcall Reset();                                                 // 0x00CA7B30
    long __stdcall Clone(IEnumPins**);                                      // 0x00CABED0
};
FABLE_STATIC_ASSERT(sizeof(CEnumPins) == 0x30);

CEnumPins::~CEnumPins()
{
    m_pFilter->Release();
}
