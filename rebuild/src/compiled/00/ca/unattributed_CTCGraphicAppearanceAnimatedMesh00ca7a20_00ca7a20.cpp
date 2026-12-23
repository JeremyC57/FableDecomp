// CEnumPins::~CEnumPins() -- strmbase amfilter.cpp: release the filter, then the implicit destructor of the pin cache (~CBaseList 0x00CB1890)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??1CEnumPins@@UAE@XZ -- 88 bytes verified against Fable.exe 0x00CA7A20
// Leaf: ??1CEnumPins@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA7A20, 88 bytes; vftable 0x012BF69C (seven IEnumPins slots, then the deleting destructor 0x00CAAF90).
//   m_pFilter->Release() is a virtual call through CBaseFilter's IBaseFilter subobject at +0x0C (`add eax,0Ch ; push eax ; call [ecx+8]`).
//   EH state 0 covers the body; its funclet 0x01216C00 calls ~CGenericList<CBasePin> 0x00CA7A10.
// Layout: engine/CEnumPins.h.
#include "engine/CEnumPins.h"

CEnumPins::~CEnumPins()
{
    m_pFilter->Release();
}
