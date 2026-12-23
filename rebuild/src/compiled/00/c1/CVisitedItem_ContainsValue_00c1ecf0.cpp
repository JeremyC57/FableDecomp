// CItem::Contains(CTableEntry* entry) -- 1 when the item's table holds the entry, else 0
// Leaf: ?Contains@CItem@@QAEJPAUCTableEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1ECF0, 133 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the item (GetTable) is fetched for every call; slots 5, 4 and 6 of the table are GetRowCount, GetColumnCount and GetAt (libpk/CItem.h). No code reference.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the self was ?ContainsValue@CListItem@@QAEJJ@Z; the item was CListItem and its table CClaimSource.
#include "libpk/CItemList.h"

long CItem::Contains(CTableEntry* entry)
{
    for (unsigned long row = 0; row < GetTable()->GetRowCount(); ++row)
        for (unsigned long column = 0; column < GetTable()->GetColumnCount(row); ++column)
            if (entry == GetTable()->GetAt(row, column))
                return 1;
    return 0;
}
