// CBaseList::AddTail(CBaseList* pList) -- DirectShow wxlist.cpp: append every object of another list with AddTailI; FALSE as soon as one add fails, else TRUE
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?AddTail@CBaseList@@QAEHPAV1@@Z -- 55 bytes verified against Fable.exe 0x00CB1540
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB1540, 53 bytes. __fastcall, `ret 4`.
// Library: DirectShow base classes (strmbase wxlist.cpp). The manifest label "List_CopyAllNodes" is descriptive.
// Callee: CBaseList::AddTailI @ 0x00CB1460 (__fastcall, kept out of line -- declared only here).
// Shape: `pos = pList->GetHeadPositionI(); while (pos) { if (NULL == AddTailI(pList->GetNextI(pos))) return FALSE; }`
// with GetNextI inlined: its NULL test merges into the loop test and pos lives in esi.
// Unit: GetNextI 0x00CB1380 is defined here too, as in wxlist.cpp; AddTail expands it. Its row includes this source.
// Leaf: ?AddTail@CBaseList@@QAEHPAV1@@Z
#define FABLE_RETAIL_CBASELIST_ADDTAIL_LIST
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"

void* CBaseList::GetNextI(POSITION& rp) const
{
    if (rp == 0) {
        return 0;
    }

    void* pObject;

    CNode* pn = (CNode*)rp;
    rp = (POSITION)pn->Next();

    pObject = pn->GetData();
    return pObject;
}

int CBaseList::AddTail(CBaseList* pList)
{
    POSITION pos = pList->GetHeadPositionI();

    while (pos) {
        if (0 == AddTailI(pList->GetNextI(pos))) {
            return 0;
        }
    }
    return 1;
}
