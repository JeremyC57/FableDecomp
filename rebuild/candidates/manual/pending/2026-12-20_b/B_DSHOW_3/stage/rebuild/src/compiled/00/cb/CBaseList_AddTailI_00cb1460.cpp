// CBaseList::AddTailI(void* pObject) -- DirectShow wxlist.cpp: take a node from the cache (or new CNode), fill it and link it after m_pLast; returns its POSITION or NULL
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?AddTailI@CBaseList@@IAEPAU__POSITION@@PAX@Z -- 104 bytes verified against Fable.exe 0x00CB1460
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB1460, 104 bytes (+ int3 padding). __fastcall, `ret 4`.
// Library: DirectShow base classes (strmbase wxlist.cpp). The manifest label "List_PushNode" is descriptive.
// Callee: operator new @ 0x00BFEA1A (scalar, `add esp,4`).
// Shape: the inline CNodeCache::RemoveFromCache, then the SDK's two NULL tests (`if (pNode == NULL) pNode = new
// CNode;` and `if (pNode == NULL) return NULL;`); SetData / SetNext(NULL) / SetPrev(m_pLast), the empty-list arm
// sets m_pFirst, then m_pLast = pNode; ++m_Count.
// Leaf: ?AddTailI@CBaseList@@IAEPAU__POSITION@@PAX@Z
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

POSITION CBaseList::AddTailI(void* pObject)
{
    CNode* pNode = (CNode*)m_Cache.RemoveFromCache();
    if (pNode == 0) {
        pNode = new CNode;
    }

    if (pNode == 0) {
        return 0;
    }

    pNode->SetData(pObject);
    pNode->SetNext(0);
    pNode->SetPrev(m_pLast);

    if (m_pLast == 0) {
        m_pFirst = pNode;
    } else {
        m_pLast->SetNext(pNode);
    }

    m_pLast = pNode;
    ++m_Count;

    return (POSITION)pNode;
}
