// CItemDispatcher::ReleaseBank(CStreamSoundBank* bank) -- takes the bank's entries out of the items and deletes the items this leaves empty
// Leaf: ?ReleaseBank@CItemDispatcher@@QAEXPAVCStreamSoundBank@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C104F0, 427 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Its only caller 0x00C08940 hands the same pointer to CSoundEventManager::ReleaseBank 0x00C12140. The two visitors (tables 0x012B2614 and 0x012B261C) call CItem::ReleaseBank 0x00C1EC70 and collect the items whose table is empty then; slot 7 of an item is Detach(CItemDispatcher*), slot 8 the deleting destructor.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the self was ?Handle@CMemberHandler_00c08940@@QAEXPAUCEvent_00c08940@@@Z; the item, the lists, the visitors and the handler were models of this row.
// Shape: both passes walk the list at +0x10; the second collects into a list by key. The results of the two GetCount calls are not used.
#define FABLE_RETAIL_PKCTRLIST_INLINE_CALLS      // the calls on the local list are inline in retail
#include "libpk/CItemList.h"
#include "engine/CItemVisitor.h"

void CItemDispatcher::ReleaseBank(CStreamSoundBank* bank)
{
    {
        CItemList list(1);
        CCollectFreeMatchesA visitor(&list, bank);
        m_names.ForEach(&visitor);
        list.GetCount();
        CItem* item = list.GetFirst();
        while (item) {
            list.Remove(item);
            item->Detach(this);
            delete item;
            item = list.GetFirst();
        }
    }
    {
        CItemKeyList list(1);
        CCollectFreeMatchesB visitor(&list, bank);
        m_names.ForEach(&visitor);
        list.GetCount();
        CItem* item = list.GetFirst();
        while (item) {
            list.Remove(item);
            item->Detach(this);
            delete item;
            item = list.GetFirst();
        }
    }
}
