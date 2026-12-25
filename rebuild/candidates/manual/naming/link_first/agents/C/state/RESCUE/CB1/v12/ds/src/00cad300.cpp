// CMediaPosition::Invoke(DISPID dispidMember, const IID& riid, LCID lcid, WORD wFlags, DISPPARAMS* pdispparams, VARIANT* pvarResult, EXCEPINFO* pexcepinfo, UINT* puArgErr) -- DirectShow ctlutil.cpp: IDispatch: DISP_E_UNKNOWNINTERFACE unless riid is IID_NULL; otherwise invoke through our type info and release it
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ?Invoke@CMediaPosition@@UAGJJABU_GUID@@KGPAUtagDISPPARAMS@@PAUtagVARIANT@@PAUtagEXCEPINFO@@PAI@Z -- 118 bytes verified against Fable.exe 0x00CAD300
// Leaf: ?Invoke@CMediaPosition@@UAGJJABU_GUID@@KGPAUtagDISPPARAMS@@PAUtagVARIANT@@PAUtagEXCEPINFO@@PAI@Z
// Naming (kit C_DSHOWTAB_1): the three automation structs carry their tags of oaidl.h, as in the vendor object.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAD300, 118 bytes, STDMETHODIMP (__stdcall) on IMediaPosition, `ret 24h`.
//   Callees: this->GetTypeInfo (IDispatch slot 4, +0x10), ITypeInfo::Invoke (slot 11, +0x2C), ITypeInfo::Release; GUID_NULL
//   0x012C0694.
// Identity: IDispatch slot 6 of the IMediaPosition table in both pass-through vtables (cells 0x012BF910 / 0x012BF9C0);
//   ctlutil.cpp's CMediaPosition body. Placeholder label.
// Shape: `IID_NULL != riid` puts GUID_NULL in esi and riid in edi for the memcmp intrinsic; pti is homed in the dead riid slot.
// ---- DirectShow BaseClasses model (strmbase, DX9 SDK era, UNICODE build; combase.h / wxutil.h) ----
#include "engine/CPosPassThru.h"
extern "C" const GUID GUID_NULL;                  // 0x012C0694

struct FABLE_AM_NOVTABLE ITypeInfo : IUnknown {                                             // oaidl.h
    virtual long __stdcall GetTypeAttr(void** ppTypeAttr) = 0;                               // 3
    virtual void GetTypeComp_() = 0;                                                            // 4  (not used here)
    virtual void GetFuncDesc_() = 0;                                                            // 5
    virtual void GetVarDesc_() = 0;                                                             // 6
    virtual void GetNames_() = 0;                                                               // 7
    virtual void GetRefTypeOfImplType_() = 0;                                                   // 8
    virtual void GetImplTypeFlags_() = 0;                                                       // 9
    virtual void GetIDsOfNames_() = 0;                                                          // 10
    virtual long __stdcall Invoke(void* pvInstance, long memid, unsigned short wFlags, tagDISPPARAMS* pDispParams,
                                     tagVARIANT* pVarResult, tagEXCEPINFO* pExcepInfo, unsigned int* puArgErr) = 0;   // 11 (+0x2C)
};

long __stdcall CMediaPosition::Invoke(long dispidMember, const GUID& riid, unsigned long lcid, unsigned short wFlags, tagDISPPARAMS* pdispparams,
                                      tagVARIANT* pvarResult, tagEXCEPINFO* pexcepinfo, unsigned int* puArgErr)
{
    if (!(GUID_NULL == riid)) {
        return (long)0x80020001L;   // DISP_E_UNKNOWNINTERFACE
    }

    ITypeInfo* pti;
    long hr = GetTypeInfo(0, lcid, &pti);

    if (hr < 0) {
        return hr;
    }

    hr = pti->Invoke(
            (IMediaPosition*)this,
            dispidMember,
            wFlags,
            pdispparams,
            pvarResult,
            pexcepinfo,
            puArgErr);

    pti->Release();
    return hr;
}
