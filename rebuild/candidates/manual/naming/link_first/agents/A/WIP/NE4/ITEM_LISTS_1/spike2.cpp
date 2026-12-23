#include "libpk/CItemList.h"
CItemDispatcher::~CItemDispatcher()
{
    CItem* item;
    for (item = m_names.GetFirst(); item; item = m_names.GetFirst()) { item->Detach(this); delete item; }
    for (item = m_items.GetFirst(); item; item = m_items.GetFirst()) { item->Detach(this); delete item; }
}
