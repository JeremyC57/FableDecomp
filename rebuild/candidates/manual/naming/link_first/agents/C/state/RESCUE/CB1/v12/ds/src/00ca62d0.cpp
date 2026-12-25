// CBaseFilter::QueryInterface(const IID& riid, void** ppv) -- DirectShow amfilter.h DECLARE_IUNKNOWN: forward the request to the owning (outer) IUnknown, GetOwner()->QueryInterface(riid, ppv)
// Leaf: ?QueryInterface@CBaseFilter@@UAGJABU_GUID@@PAPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA62D0, 15 bytes, __stdcall (STDMETHODIMP, `this` on the stack): `mov eax,[esp+4] ;
//   mov eax,[eax-8] ; mov ecx,[eax] ; mov [esp+4],eax ; jmp [ecx]` -- `this` is the IBaseFilter subobject (+0x0C of the
//   filter), [this-8] is CUnknown::m_pUnknown (+0x04), and the outer unknown's slot 0 (QueryInterface) is tail-called with the
//   caller's riid / ppv left in place. Same shape as the landed CBaseVideoRenderer::QueryInterface 0x00A3BD00 (chunk 668).
// Identity: slot 0 of CBaseRenderer's IBaseFilter vtable 0x012BF458 (xref 0x012BF458; slots 3.. = CBaseFilter::GetClassID
//   0x00CA7620, CBaseRenderer::Stop 0x00CA66D0 / Pause 0x00CA67B0 / Run 0x00CA68F0 / GetState 0x00CA6620, CBaseFilter::
//   SetSyncSource / GetSyncSource, EnumPins, CBaseRenderer::FindPin 0x00CA4910, QueryFilterInfo, JoinFilterGraph, QueryVendorInfo;
//   CBaseRenderer's primary vtable 0x012BF498 follows with CBaseRenderer::NonDelegatingQueryInterface 0x00CA4780). Its only
//   other reference is the adjustor thunk 0x00CA6340 (`sub [esp+4],4 ; jmp 0x00CA62D0`) in the IAMovieSetup vtable 0x012BF444
//   (IAMovieSetup +0x10 = IBaseFilter - 4); neighbours 0x00CA62E0 / 0x00CA62F0 are the AddRef / Release forwarders (`jmp [ecx+4]`
//   / `jmp [ecx+8]`) with thunks 0x00CA6350 / 0x00CA6360. One body serving IBaseFilter and IAMovieSetup only (no IQualProp /
//   IQualityControl thunks, unlike 0x00A3BD00) is the DECLARE_IUNKNOWN of CBaseFilter (amfilter.h); renbase.h's CBaseRenderer
//   declares no DECLARE_IUNKNOWN, so CBaseFilter's inline member is the final overrider in CBaseRenderer's vtables. The COMDAT
//   sits in renbase.obj (0x00CA4780..0x00CA7340), the first TU that emits CBaseRenderer's vtable; the compiled TU emits retail's
//   thunk ?QueryInterface@CBaseFilter@@W3AGJABU_GUID@@PAPAX@Z (-4) next to it. The catalog row was a gap-scan placeholder.
// Shape: the member is written out here once, with the shared class; no class table is needed for it, so this object holds none.
// Layout: engine/CBaseVideoRenderer.h (vendor: DirectShow BaseClasses, DX9 SDK, UNICODE build).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CBaseVideoRenderer.h"

long __stdcall CBaseFilter::QueryInterface(const GUID& riid, void** ppv)
{
    return GetOwner()->QueryInterface(riid, ppv);
}
