// CBaseList::GetI(POSITION) -- DirectShow BaseClasses wxlist.cpp: the object at a position without stepping (NULL for a NULL position)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ?GetI@CBaseList@@IBEPAXPAU__POSITION@@@Z -- 17 bytes verified against Fable.exe 0x00CB13A0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB13A0, 16 bytes (+ int3 padding), thiscall `ret 4` (`this` unused).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 450 "0xCB13A0 = CBaseList::GetI"): p -> CNode, result m_pObject (+8); called
//   by this sweep's CCmdQueue::GetDueCommand 0x00CAF8F0 (`m_listPresentation.Get(pos)` / `m_listStream.Get(pos)` at
//   0x00CAF932 / 0x00CAF94E), 0x00CAF77C / 0x00CAF79D, 0x00CAFA52 / 0x00CAFA6B, 0x00CAFEF3, 0x00CAFFC4 and the jump thunk
//   0x00CAEF00. The landed `CEditControlCentre_PeekConnectedToTrackNode(const CTrackNodeArg*)` is the same bytes as a free
//   `__stdcall` function on the node.
// Leaf: ?GetI@CBaseList@@IBEPAXPAU__POSITION@@@Z
#include "../src/compiled/00/cb/CBaseList_FindI_00cb13c0.cpp"
