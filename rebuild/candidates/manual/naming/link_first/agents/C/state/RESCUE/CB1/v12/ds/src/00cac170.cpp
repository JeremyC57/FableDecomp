// CBasePin::EnumMediaTypes(IEnumMediaTypes** ppEnum) -- DirectShow BaseClasses (amfilter.cpp): E_POINTER for a null out pointer, else *ppEnum = new CEnumMediaTypes(this, NULL) (position 0, the pin AddRef'd, ref count 1, the pin's media-type version) and E_OUTOFMEMORY when the allocation failed
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?EnumMediaTypes@CBasePin@@UAGJPAPAUIEnumMediaTypes@@@Z -- 171 bytes verified against Fable.exe 0x00CAC170
// Leaf: ?EnumMediaTypes@CBasePin@@UAGJPAPAUIEnumMediaTypes@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CAC170, 171 bytes, STDMETHODIMP `ret 8`, EH frame (new + inlined constructor);
//   `this` is the IPin subobject (+0x0C), so the CBasePin* handed to the enumerator is `this - 0x0C` and AddRef goes back
//   through the IPin table.
// Identity (proven): IPin slot 12 (EnumMediaTypes, reference 0x012BF790) of the pin table 0x012BF760 that the CBasePin-derived
//   constructor 0x00CAB770 stores; the body is amfilter.cpp's EnumMediaTypes with the CEnumMediaTypes(pPin, NULL)
//   constructor inlined (vtable 0x012BF6BC, 0x14 bytes: m_Position +4, m_pPin +8, m_Version +0x0C, m_cRef +0x10;
//   m_Version = m_pPin->GetMediaTypeVersion(), CBasePin primary slot 4). The `dec ; and 8007000Eh` tail is the
//   `*ppEnum == NULL ? E_OUTOFMEMORY : NOERROR` select.
// Label: the manifest's "sub_00cac170" is a gap-scan placeholder.
// Callees: scalar operator new (0x00BFEA1A).
// Layout: engine/CEnumMediaTypes.h (kit C_DSHOWTAB_1), the class with its eight slots.
#include "engine/CEnumMediaTypes.h"
void* __cdecl operator new(unsigned int size);   // 0x00BFEA1A
void __cdecl operator delete(void* block);

inline CEnumMediaTypes::~CEnumMediaTypes()       // 0x00CAB120 expands it; its own copy stands at 0x00CA7B90
{
    m_pPin->Release();
}

inline CEnumMediaTypes::CEnumMediaTypes(CBasePin* pPin, CEnumMediaTypes* pEnumMediaTypes)   // expanded below; its own copy is 0x00CABF70
    : m_Position(0), m_pPin(pPin), m_cRef(1)
{
    m_pPin->AddRef();
    if (pEnumMediaTypes == 0) {
        m_Version = m_pPin->GetMediaTypeVersion();
        return;
    }
    m_Position = pEnumMediaTypes->m_Position;
    m_Version = pEnumMediaTypes->m_Version;
}

long __stdcall CBasePin::EnumMediaTypes(IEnumMediaTypes** ppEnum)
{
    if (ppEnum == 0) {
        return 0x80004003L;                      // E_POINTER
    }
    *ppEnum = new CEnumMediaTypes(this, 0);
    if (*ppEnum == 0) {
        return 0x8007000EL;                      // E_OUTOFMEMORY
    }
    return 0;
}
