// CBaseList::AddBeforeI(POSITION pos, void* pObj) -- DirectShow wxlist.cpp: insert an object before pos (AddTailI for NULL, AddHeadI before the first node), splicing a cached/new node in
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?AddBeforeI@CBaseList@@IAEPAU__POSITION@@PAU2@PAX@Z -- 122 bytes verified against Fable.exe 0x00CB16A0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB16A0, 122 bytes. __fastcall, `ret 8`.
// Library: DirectShow base classes (strmbase wxlist.cpp). The manifest label "List_InsertBefore" is descriptive.
// Callees: CBaseList::AddTailI @ 0x00CB1460, CBaseList::AddHeadI @ 0x00CB14D0 (both declared only, kept out of
// line), operator new @ 0x00BFEA1A.
// Shape: the SDK order -- SetData first, then pBefore = pAfter->Prev(), pNode->SetPrev(pBefore),
// pNode->SetNext(pAfter), pAfter->SetPrev(pNode), pBefore->SetNext(pNode), ++m_Count.
// Leaf: ?AddBeforeI@CBaseList@@IAEPAU__POSITION@@PAU2@PAX@Z
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

POSITION CBaseList::AddBeforeI(POSITION pos, void* pObj)
{
    if (pos == 0)
        return AddTailI(pObj);

    CNode* pAfter = (CNode*)pos;
    if (pAfter == m_pFirst)
        return AddHeadI(pObj);

    CNode* pNode = (CNode*)m_Cache.RemoveFromCache();
    if (pNode == 0) {
        pNode = new CNode;
    }

    if (pNode == 0) {
        return 0;
    }

    pNode->SetData(pObj);

    CNode* pBefore = pAfter->Prev();

    pNode->SetPrev(pBefore);
    pNode->SetNext(pAfter);
    pAfter->SetPrev(pNode);
    pBefore->SetNext(pNode);

    ++m_Count;

    return (POSITION)pNode;
}
