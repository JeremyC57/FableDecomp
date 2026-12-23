// CItem::ReleaseBank(CStreamSoundBank* bank) -- takes the bank's entries out of the item's table and answers how many there were
// Leaf: ?ReleaseBank@CItem@@QAEJPAVCStreamSoundBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EC70, 113 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the item (GetTable) is fetched for every call; slots 10 and 8 of the table are Find and Remove (libpk/CItem.h). The callers are the visitors 0x00C10150 and 0x00C10190 of CItemDispatcher::ReleaseBank 0x00C104F0, which hand on its bank.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the self was ?MatchesKey@CListItem@@QAEJJ@Z; the item was CListItem and its table CClaimSource.
#include "libpk/CItemList.h"

long CItem::ReleaseBank(CStreamSoundBank* bank)
{
    long count = 0;
    unsigned long row, column;
    while (GetTable()->Find((long)bank, &row, &column)) {
        GetTable()->Remove(row, column);
        ++count;
    }
    return count;
}
