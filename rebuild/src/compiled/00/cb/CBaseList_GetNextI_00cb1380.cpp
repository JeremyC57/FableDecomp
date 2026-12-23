// CBaseList::GetNextI(POSITION&) -- DirectShow BaseClasses wxlist.cpp: return the object at the position and step the position to the next node (NULL, position unchanged, at the end)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?GetNextI@CBaseList@@IBEPAXAAPAU__POSITION@@@Z -- 24 bytes verified against Fable.exe 0x00CB1380
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB1380, 24 bytes (+ int3 padding), thiscall `ret 4` (`this` unused).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 450 "0xCB1380 CCharString_GetLength = CBaseList::GetNextI"): rp -> CNode, rp =
//   node->m_pNext (+4), result node->m_pObject (+8); callers are CGenericList<T>::GetNext users in the strmbase TUs: the
//   landed CCmdQueue::~CCmdQueue 0x00CAF580 (0x00CAF5BE / 0x00CAF5F7, its comment names CB1380 GetNextI), 0x00CAFF11,
//   0x00CAFFD4, 0x00CB0F6A and the jump thunks 0x00CAEEF0 / 0x00CB0CB0. The landed `long __stdcall GetLength(CCharString*)`
//   is the same bytes as a free function on the position reference.
// Leaf: ?GetNextI@CBaseList@@IBEPAXAAPAU__POSITION@@@Z
#include "../src/compiled/00/cb/CBaseList_AddTail_00cb1540.cpp"
