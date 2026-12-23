#define FABLE_RETAIL_PKCTRLIST_INLINE_CALLS
#include "libpk/CItemList.h"
#include "engine/CItemVisitor.h"
struct CItemAction { CItemDispatcher* m_pDispatcher; CItem* m_pItem; CItemAction(CItemDispatcher*, CItem*); void Run(); };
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
