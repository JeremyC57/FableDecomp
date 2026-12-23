// CBaseList::AddAfterI(POSITION pos, void* pObj) -- DirectShow wxlist.cpp: insert an object after pos (AddHeadI for NULL, AddTailI after the last node), splicing a cached/new node in
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?AddAfterI@CBaseList@@IAEPAU__POSITION@@PAU2@PAX@Z -- 124 bytes verified against Fable.exe 0x00CB15D0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB15D0, 124 bytes, thiscall, `ret 8`.
// Identity (proven by source): DirectShow base classes (strmbase wxlist.cpp) CBaseList::AddAfterI -- NULL pos goes to AddHeadI
//   0x00CB14D0, pos == m_pLast (+4) to AddTailI 0x00CB1460, else a node from m_Cache.RemoveFromCache() or `new CNode` (0x0C bytes)
//   is chained between pAfter and pAfter->Next(). Its mirror AddBeforeI is the landed 0x00CB16A0 (model reused verbatim).
// Callees: CBaseList::AddHeadI 0x00CB14D0, CBaseList::AddTailI 0x00CB1460, scalar operator new 0x00BFEA1A.
// Shape: as the landed AddBeforeI, pBefore = pAfter->Next() is read after SetData (the DX9 SDK text reads it before the
//   allocation, which keeps it in ebx across the call: 3 bytes longer); then SetPrev(pAfter), SetNext(pBefore),
//   pBefore->SetPrev, pAfter->SetNext, ++m_Count.
// Leaf: ?AddAfterI@CBaseList@@IAEPAU__POSITION@@PAU2@PAX@Z
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

POSITION CBaseList::AddAfterI(POSITION pos, void* pObj)
{
    if (pos == 0)
        return AddHeadI(pObj);

    CNode* pAfter = (CNode*)pos;
    if (pAfter == m_pLast)
        return AddTailI(pObj);

    CNode* pNode = (CNode*)m_Cache.RemoveFromCache();
    if (pNode == 0) {
        pNode = new CNode;
    }

    if (pNode == 0) {
        return 0;
    }

    pNode->SetData(pObj);

    CNode* pBefore = pAfter->Next();

    pNode->SetPrev(pAfter);
    pNode->SetNext(pBefore);
    pBefore->SetPrev(pNode);
    pAfter->SetNext(pNode);

    ++m_Count;

    return (POSITION)pNode;
}
