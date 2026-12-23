#define FABLE_RETAIL_PKCTRLIST_INLINE_CALLS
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
