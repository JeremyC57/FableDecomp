// CCollectFreeMatchesA::Visit(CItem* item) -- takes the bank's entries out of the item and, when that leaves its table empty, puts the item on the list to delete
// Leaf: ?Visit@CCollectFreeMatchesA@@UAEXPAUCItem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10150, 55 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the table 0x012B2614; CItemDispatcher::ReleaseBank 0x00C104F0 builds the visitor on its stack.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem.
#include "libpk/CItemList.h"
#include "engine/CItemVisitor.h"

void CCollectFreeMatchesA::Visit(CItem* item)
{
    if (item->ReleaseBank(m_pBank)) {
        if (item->GetTable()->GetRowCount() == 0)
            m_pList->Add(item);
    }
}
