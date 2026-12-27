// CRendererPosPassThru::CRendererPosPassThru(LPCTSTR name, IUnknown* outer, HRESULT* result, IPin* pin) -- the DirectShow base-class
// constructor: build the CPosPassThru seeking pass-through, then the position lock, zero the two media times, m_bReset = TRUE
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ??0CRendererPosPassThru@@QAE@PBGPAUIUnknown@@PAJPAUIPin@@@Z -- 124 bytes verified against Fable.exe 0x00CAFCE0
// Leaf: ??0CRendererPosPassThru@@QAE@PBGPAUIUnknown@@PAJPAUIPin@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAFCE0, 124 bytes (128 with padding).
// Identity: the vendor proof above; the vtables it stores last, 0x012BF9F0 / 0x012BF9A8 / 0x012BF994, are the ones
//   reloc_bindings.tsv already binds as ??_7CRendererPosPassThru@@6B@ / 6BIMediaPosition@@@ / 6BCUnknown@@@ (slot 3 of 0x012BF994 is
//   the landed CRendererPosPassThru `vector deleting destructor'`adjustor{8}' 0x00CAFD60), and the landed caller 0x00CA6450 binds
//   this same spelling. The catalog's "CVtable_012bf994" was a vtable placeholder. agentFAM08: parameter types respelled to the
//   vendor's (LPCTSTR = const unsigned short* in this UNICODE build, IUnknown) and CBaseObject to Fable's CMyBaseObject; codegen
//   unchanged.
// Callees: CUnknown::CUnknown(name, outer) 0x00CACC80 (InterlockedIncrement of the object count, then
//          m_pUnknown = outer ? outer : this, m_cRef = 0), InitializeCriticalSection through the import
//          slot 0x0143FEE4.
//
// Shape: the manifest's CCompressedMemoryDataInputStream label is wrong: the three vtables at +0/+4/+8
// (0x012BF940/F8F8/F8E4, then 0x012BF9F0/F9A8/F994; no RTTI) and E_POINTER (0x80004003) are the
// DirectShow strmbase classes. CPosPassThru : IMediaSeeking (+0), CMediaPosition (+4: IMediaPosition,
// then CUnknown at +8 whose INonDelegatingUnknown vptr it carries). CMediaPosition is AM_NOVTABLE, so its
// inline constructor only contributes CUnknown's out-of-line call and its CBaseDispatch member's
// `m_pti = NULL` (+0x14, stored BEFORE the CPosPassThru vtables); CPosPassThru stores its three vtables,
// then m_pPin (+0x18) and `*phr = E_POINTER` for a null pin. CRendererPosPassThru then stores its own
// three vtables, constructs its CCritSec (+0x1c, InitializeCriticalSection inline) and zeroes the two
// REFERENCE_TIMEs (+0x38/+0x40, 8-aligned after the 24-byte critical section) and sets m_bReset = TRUE
// (+0x48). MIDL interfaces are `__declspec(novtable)` (no interface vtable stores).
#include "engine/CPosPassThru.h"

inline CMediaPosition::CMediaPosition(const unsigned short* pName, IUnknown* pUnk)
    : CUnknown(pName, pUnk)
{
}

inline CPosPassThru::CPosPassThru(const unsigned short* pName, IUnknown* pUnk, long* phr, IPin* pPin)
    : CMediaPosition(pName, pUnk),
      m_pPin(pPin)
{
    if (pPin == 0) {
        *phr = E_POINTER;
        return;
    }
}

CRendererPosPassThru::CRendererPosPassThru(const unsigned short* pName, IUnknown* pUnk, long* phr, IPin* pPin)
    : CPosPassThru(pName, pUnk, phr, pPin),
      m_StartMedia(0),
      m_EndMedia(0),
      m_bReset(1)
{
}
