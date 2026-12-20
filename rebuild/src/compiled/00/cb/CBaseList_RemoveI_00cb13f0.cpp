// CBaseList::RemoveI(POSITION) -- DirectShow BaseClasses wxlist.cpp: unlink the node at a position from the doubly linked list, hand the node to the node cache (CNodeCache::AddToCache: kept while m_iUsed < m_iCacheSize, else deleted), decrement the count and return the node's object
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?RemoveI@CBaseList@@IAEPAXPAU__POSITION@@@Z -- 109 bytes verified against Fable.exe 0x00CB13F0
// Leaf: ?RemoveI@CBaseList@@IAEPAXPAU__POSITION@@@Z
// Names (CX1 CX1_BLIST_1): the vendor-proof line above spells the member protected (IAE), as DX9 wxlist.h declares it; the landed
//   row declared it public (QAE), a spelling retail never had.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB13F0, 107 bytes (+ int3 padding), thiscall `ret 4`; operator delete 0x00BFE9BC.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 450 "0xCB13F0 = CBaseList::RemoveI"): callers are RemoveHeadI 0x00CB1900 (`push
//   m_pFirst ; call`) and RemoveTailI 0x00CB1910 (`push m_pLast ; call`), 0x00CAFFFA and the jump thunk 0x00CAEF10; the cache
//   fields are m_iCacheSize +0x0c / m_iUsed +0x10 / m_pHead +0x14. The landed CPersistTraits::RemoveNodeAndRecycle (owner
//   "could not be confirmed") is the same body.
//   The CBaseList layout and CNode are the ones agent450's landed wxlist.cpp rows (RemoveAll 0x00CB1340, FindI 0x00CB13C0,
//   AddTailI 0x00CB1460, ...) matched with; chunk 450's batch README names this row.
// Label: the landed name is a propagated manifest label / by-address placeholder; the real name is the strmbase member.
// Model: the shared engine/CBaseList.h (the vendor wxlist.h model: CBaseList, CNode, CNodeCache, POSITION).
// Layout (as the landed CBaseList rows 0x00CB1340..0x00CB16A0): m_pFirst +0, m_pLast +4, m_Count +8, then the CNodeCache
// m_Cache {m_iCacheSize +0x0c, m_iUsed +0x10, m_pHead +0x14}; CNode {m_pPrev, m_pNext, m_pObject} is 0x0c bytes.
#include "engine/CBaseList.h"                      // the vendor wxlist.h model (CX1_BLIST_1)

void* CBaseList::RemoveI(POSITION pos)
{
    /* Lock the critical section before continuing */

    if (pos == 0) return 0;


    CNode* pCurrent = (CNode*)pos;

    /* Update the previous node */

    CNode* pNode = pCurrent->Prev();
    if (pNode == 0) {
        m_pFirst = pCurrent->Next();
    } else {
        pNode->SetNext(pCurrent->Next());
    }

    /* Update the following node */

    pNode = pCurrent->Next();
    if (pNode == 0) {
        m_pLast = pCurrent->Prev();
    } else {
        pNode->SetPrev(pCurrent->Prev());
    }

    /* Get the object this node was looking after */

    void* pObject = pCurrent->GetData();

    /* Try and add the node object to the cache -
       a NULL return code from the cache means we ran out of room.
       The cache size is fixed by a constructor argument when the
       list is created and defaults to DEFAULTCACHE.
    */

    m_Cache.AddToCache(pCurrent);

    /* If the list is empty then reset the list count */

    --m_Count;
    return pObject;
}
