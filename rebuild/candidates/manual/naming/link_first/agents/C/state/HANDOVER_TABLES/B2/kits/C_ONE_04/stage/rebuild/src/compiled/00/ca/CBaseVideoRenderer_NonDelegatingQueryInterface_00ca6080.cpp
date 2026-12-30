// CBaseVideoRenderer::NonDelegatingQueryInterface(REFIID, void**) -- DirectShow base class: hand out IQualProp / IQualityControl, else defer to CBaseRenderer
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ?NonDelegatingQueryInterface@CBaseVideoRenderer@@UAGJABU_GUID@@PAPAX@Z -- 129 bytes verified against Fable.exe 0x00CA6080
// Leaf: ?NonDelegatingQueryInterface@CBaseVideoRenderer@@UAGJABU_GUID@@PAPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA6080, 129 bytes. __stdcall (STDMETHODIMP, `ret 0Ch`).
// Class: catalog "CTextureRenderer::vfunc_0" -- the body is the DirectShow strmbase (renbase.cpp)
//        CBaseVideoRenderer::NonDelegatingQueryInterface, inherited into slot 0 of CTextureRenderer's primary vtable
//        0x0129D08C (RTTI .?AVCTextureRenderer@@; Fable's movie-to-texture renderer, the DX SDK Texture3D9 pattern).
//        VIDEO/RENDER LAYER (DirectShow strmbase, a replacement candidate).
// Callees: GetInterface(LPUNKNOWN, void**) 0x00CACBE0 (strmbase); CBaseRenderer::NonDelegatingQueryInterface 0x00CA4780 (tail
//          jump). GUIDs: IID_IQualProp 0x012AAB04, IID_IQualityControl 0x012A99B4 (`riid == IID_x` is IsEqualGUID = memcmp
//          intrinsic, `mov ecx,4 ; repe cmpsd`).
// Shape: `(IQualProp*)this` / `(IQualityControl*)this` are null-tested casts to the subobjects at +0xE0 / +0xE4 (the null
//        arm of both shares one GetInterface(0, ppv) block).
// Layout: engine/CBaseVideoRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the SDK signatures of the interface slots).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CBaseVideoRenderer.h"

extern "C" long __stdcall GetInterface(IUnknown* unknown, void** ppv);                 // 0x00CACBE0 (combase.cpp)
extern "C" const GUID IID_IQualProp;                                         // 0x012AAB04
extern "C" const GUID IID_IQualityControl;                                   // 0x012A99B4

long __stdcall CBaseVideoRenderer::NonDelegatingQueryInterface(const GUID& riid, void** ppv)
{
    if (riid == IID_IQualProp) {
        return GetInterface((IQualProp*)this, ppv);
    } else if (riid == IID_IQualityControl) {
        return GetInterface((IQualityControl*)this, ppv);
    }
    return CBaseRenderer::NonDelegatingQueryInterface(riid, ppv);
}
