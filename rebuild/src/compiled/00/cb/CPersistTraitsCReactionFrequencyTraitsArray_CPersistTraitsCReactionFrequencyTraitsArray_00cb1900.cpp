// CBaseList::RemoveHeadI() -- DirectShow BaseClasses wxlist.cpp: remove the first node and return its object
//   (`return RemoveI((POSITION)m_pFirst);`)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?RemoveHeadI@CBaseList@@IAEPAXXZ -- 9 bytes verified against Fable.exe 0x00CB1900
// Leaf: ?RemoveHeadI@CBaseList@@IAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB1900, 9 bytes: `mov eax,[ecx] ; push eax ; call 0x00CB13F0 ; ret` (thiscall; `this`
//   stays in ecx for CBaseList::RemoveI).
// Names (CX1 CX1_BLIST_1, link-first group 1): the vendor-proof line (strmbase wxlist.obj, high). Was the made-up
//   CPersistTraits<CReactionFrequencyTraitsArray> destructor stand-in (a propagated manifest label), which 0x00C2D9A0 also defines;
//   its callee was a made-up __stdcall helper for CBaseList::RemoveI 0x00CB13F0.
// Model: the shared engine/CBaseList.h (the vendor wxlist.h model).
#include "engine/CBaseList.h"

void* CBaseList::RemoveHeadI()
{
    return RemoveI((POSITION)m_pFirst);
}
