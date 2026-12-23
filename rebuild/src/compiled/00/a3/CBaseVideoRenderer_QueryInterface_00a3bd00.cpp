// CBaseVideoRenderer::QueryInterface(REFIID riid, void** ppv) -- DirectShow BaseClasses DECLARE_IUNKNOWN: forward the request to the owning (outer) IUnknown, GetOwner()->QueryInterface(riid, ppv)
// Leaf: ?QueryInterface@CBaseVideoRenderer@@UAGJABU_GUID@@PAPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3BD00, 15 bytes, __stdcall: `this` is the IBaseFilter part (+0x0C), the owner (CUnknown::m_pUnknown) is read at [this-8] and its
//   slot 0 is tail-called with the caller's riid / ppv left in place.
// Identity: slot 0 of the IBaseFilter table 0x0129D04C of CTextureRenderer (RTTI .?AVCTextureRenderer@@) and of CBaseVideoRenderer's own table 0x012BF598; its neighbours
//   0x00A3BD10 / 0x00A3BD20 are the same forwarders for AddRef and Release, and the adjustor thunks 0x00A3BD30 (-4), 0x00A3BD60 (-0xD4) and 0x00A3BD90 (-0xD8) jump to it from
//   the IAMovieSetup, IQualProp and IQualityControl tables. One body for the four branches is the overrider that DECLARE_IUNKNOWN declares in CBaseVideoRenderer (renbase.h).
// TU: inline in renbase.h, so VC7.1 emits it with the vftables that hold it. The copy the linker kept stands in the CTextureRenderer unit, which precedes strmbase's renbase.obj:
//   ~CTextureRenderer 0x00A3B970, included below with no code of its own (Option S).
#include "../src/compiled/00/a3/CTextureRenderer_CTextureRenderer_00a3b970.cpp"
