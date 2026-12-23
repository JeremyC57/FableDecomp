// Leaf: ?ForEach@?$PKCTRList@UCItem@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0A0A0. Slot 10 at 012b1bc0 and 012b1b78 passes stack visitor 012b1c88 to slot 13 of the implementation at +4. RunAllItems 00c10400 creates the list with this typed prefix. Its first comparator at 00c09d20 compares CItem keys through the secondary getter.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem, a second model of CItem (libpk/CItem.h).
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CItem;

template<> void PKCTRList<CItem>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CItem> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
