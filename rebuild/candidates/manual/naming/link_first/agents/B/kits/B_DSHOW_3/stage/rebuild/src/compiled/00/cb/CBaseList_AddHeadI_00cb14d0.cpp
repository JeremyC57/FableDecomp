// CBaseList::AddHeadI(void* pObject) -- DirectShow wxlist.cpp: take a node from the cache (or new CNode), fill it and link it before m_pFirst; returns its POSITION or NULL
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?AddHeadI@CBaseList@@IAEPAU__POSITION@@PAX@Z -- 100 bytes verified against Fable.exe 0x00CB14D0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB14D0, 100 bytes (+ int3 padding). __fastcall, `ret 4`.
// Library: DirectShow base classes (strmbase wxlist.cpp). The manifest label "List_PushNodeReusePool" is descriptive.
// Callee: operator new @ 0x00BFEA1A (scalar, `add esp,4`).
// Shape: the mirror of AddTailI 0x00CB1460: SetData / SetPrev(NULL) / SetNext(m_pFirst), the empty-list arm sets
// m_pLast, else m_pFirst->SetPrev(pNode); then m_pFirst = pNode; ++m_Count.
// Leaf: ?AddHeadI@CBaseList@@IAEPAU__POSITION@@PAX@Z
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

POSITION CBaseList::AddHeadI(void* pObject)
{
    CNode* pNode = (CNode*)m_Cache.RemoveFromCache();
    if (pNode == 0) {
        pNode = new CNode;
    }

    if (pNode == 0) {
        return 0;
    }

    pNode->SetData(pObject);
    pNode->SetPrev(0);
    pNode->SetNext(m_pFirst);

    if (m_pFirst == 0) {
        m_pLast = pNode;
    } else {
        m_pFirst->SetPrev(pNode);
    }

    m_pFirst = pNode;
    ++m_Count;

    return (POSITION)pNode;
}
