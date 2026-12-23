// CItemDispatcher::RunAllItems() -- collects the items of the second list into a local list, then takes them out one by one and runs an action on each
// Leaf: ?RunAllItems@CItemDispatcher@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10400, 228 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. The dispatcher's list at +0x10 (table 0x012B1B78), a local list of the same class and the visitor of table 0x012B2624 over 0x012B260C. The manifest's "Combat_InitializeStrafeDef" is propagated. No code reference.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item, the list, its container, the dispatcher and the action were models of this row; the item was CListItem.
// Shape: the action whose address is taken inside the loop gives the `and esp,-8` frame.
#define FABLE_RETAIL_PKCTRLIST_INLINE_CALLS      // the calls on the local list are inline in retail
#include "libpk/CItemList.h"
#include "engine/CItemVisitor.h"

void CItemDispatcher::RunAllItems()
{
    CItemList list(1);
    CCollectAllItems visitor(&list);
    m_names.ForEach(&visitor);
    CItem* item = list.GetFirst();
    while (item) {
        list.Remove(item);
        CItemAction action(this, item);
        action.Run();
        item = list.GetFirst();
    }
}
