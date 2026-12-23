// CItemDispatcher::~CItemDispatcher() -- detaches and deletes every item of the second list, then of the first, then the two lists
// Leaf: ??1CItemDispatcher@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10320, 217 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Restores the tables 0x012B1B78 (+0x10) and 0x012B1C40 (+0) in the member destructors and stores no table at entry: the class has none. It hands its own address to slot 7 of the item, Detach(CItemDispatcher*), and then calls the deleting destructor in slot 8: `delete item`.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the class was CNavButton_00c10320, a novtable class derived from the first list, and four more names in the callers.
#include "libpk/CItemList.h"

CItemDispatcher::~CItemDispatcher()
{
    CItem* item;
    for (item = m_names.GetFirst(); item; item = m_names.GetFirst()) {
        item->Detach(this);
        delete item;
    }
    for (item = m_items.GetFirst(); item; item = m_items.GetFirst()) {
        item->Detach(this);
        delete item;
    }
}
