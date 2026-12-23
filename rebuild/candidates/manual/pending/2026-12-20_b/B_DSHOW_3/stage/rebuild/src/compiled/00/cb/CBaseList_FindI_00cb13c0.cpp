// CBaseList::FindI(void* pObj) -- DirectShow wxlist.cpp: walk the list with INTERNALTRAVERSELIST and return the POSITION whose object is pObj, else NULL
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?FindI@CBaseList@@IBEPAU__POSITION@@PAX@Z -- 41 bytes verified against Fable.exe 0x00CB13C0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB13C0, 41 bytes (+ int3 padding). __fastcall const, `ret 4`.
// Library: DirectShow base classes (strmbase wxlist.cpp). The manifest label "List_SearchByFieldValue" is descriptive.
// Shape: `for (pn = GetHeadPositionI(); pn != NULL; pn = Next(pn)) if (GetI(pn) == pObj) return pn;` -- the inline
// Next keeps its own NULL test (`test eax,eax ; jne` with m_pFirst hoisted into edx), GetI's NULL test folds away.
// Unit: GetI 0x00CB13A0 is defined here too, as in wxlist.cpp; FindI expands it. Its row includes this source.
// Leaf: ?FindI@CBaseList@@IBEPAU__POSITION@@PAX@Z
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"

void* CBaseList::GetI(POSITION p) const
{
    if (p == 0) {
        return 0;
    }

    CNode* pn = (CNode*)p;
    void* pObject = pn->GetData();
    return pObject;
}

// The step to the next node is written out in the loop: CBaseList::Next 0x00CB1280 is not a row yet.
POSITION CBaseList::FindI(void* pObj) const
{
    POSITION pn;
    for (pn = GetHeadPositionI(); pn != 0; pn = pn == 0 ? (POSITION)m_pFirst : (POSITION)((CNode*)pn)->Next()) {
        if (GetI(pn) == pObj) {
            return pn;
        }
    }
    return 0;
}
