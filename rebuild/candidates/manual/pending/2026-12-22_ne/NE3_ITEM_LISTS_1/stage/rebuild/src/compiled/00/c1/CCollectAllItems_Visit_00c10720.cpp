// CCollectAllItems::Visit(CItem* item) -- the collect-all visitor's Visit: append every enumerated item to the local typed list it was built for (m_pList->Add(item))
// Leaf: ?Visit@CCollectAllItems@@UAEXPAUCItem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10720, 8 bytes, thiscall `ret 4` through the tail call: `mov ecx,[ecx+4] ; mov eax,[ecx] ;
//   jmp [eax+24h]` (the item argument stays on the stack for the list's own Add).
// Identity: slot 0 of the collect-all visitor vtable 0x012B2624 (the only reference, cell 0x012B2624), the visitor the landed
//   CItemDispatcher::RunAllItems 0x00C10400 builds on its stack (`CCollectAllItems visitor(&list)`; that row's notes name this
//   body "Visit 0x00C10720 = m_pList->Add(item)"); base vtable 0x012B260C (slot 0 _purecall, slot 1 the deleting destructor).
//   The list's slot 9 (+0x24) is CItemList::Add 0x00C09C20 (`m_pImpl->Add(this, item)`, `ret 4`) in vtable 0x012B1B78.
//   libpk has no PDB or RTTI: class names are the landed descriptive ones (0x00C10400 / 0x00C104F0), method names descriptive.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem.
#include "libpk/CItemList.h"
#include "engine/CItemVisitor.h"   // CItemVisitor and its three visitors (descriptive libpk model)

void CCollectAllItems::Visit(CItem* item)
{
    m_pList->Add(item);
}