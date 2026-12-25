R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_INVCAT_1/e/'
B=['DEF_CLASS_BASE','CINTELLIGENTPOINTER','CTCBASE','CTCINVENTORYBASE','CTCINVENTORYBASE_CONFISCATED','INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22']
def w(a,ex,body,inc=(),pre='#pragma optimize("s", on)\n'):
    t=pre+''.join('#define FABLE_RETAIL_%s\n'%x for x in B+ex)+'#include "engine/NInventory_CTCInventoryBase.h"\n'+''.join('#include "%s"\n'%i for i in inc)+body
    open(R+a+'.cpp','w').write(t)
N=lambda s:'namespace NInventory {\n'+s+'}\n'
w('005bc6f9',['CTCINVENTORYBASE_PERITEMDATA','NINVENTORY_CITEM_QUESTPERSISTENT'],N('''void CItem::SetQuestPersistentFlag(bool flag)
{
    if (PPerItemData.Get())
        PPerItemData.Get()->QuestPersistent = flag;
}
'''))
w('005bc70a',['CTCINVENTORYBASE_PERITEMDATA','NINVENTORY_CITEM_QUESTPERSISTENT'],N('''void CItem::UpdateNonQuestPersistentRefCount(bool increment)
{
    CPerItemData* data = PPerItemData.Get();
    if (data && !data->QuestPersistent) {
        if (increment)
            ++data->QuestPersistentRefCount;
        else
            data->QuestPersistentRefCount = 0;
    }
}
'''))
w('005bc729',['CTCINVENTORYBASE_PERITEMDATA','NINVENTORY_CITEM_QUESTPERSISTENT'],N('''bool CItem::IsQuestPersistent() const
{
    if (PPerItemData.Get())
        return PPerItemData.Get()->QuestPersistent || PPerItemData.Get()->QuestPersistentRefCount > 0;
    return true;
}
'''))
loop=lambda f,b:N('''void CCategory::%s
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i) {
        if (!ItemsInCategory[i].IsSlotEmpty())
            %s;
    }
}
'''%(f,b))
w('005bc7a6',['CCATEGORY_SETQUESTPERSISTENT','NINVENTORY_CITEM_QUESTPERSISTENT'],loop('SetQuestPersistentFlagForItems(bool flag)','ItemsInCategory[i].SetQuestPersistentFlag(flag)'))
w('005bc7ee',['CCATEGORY_NONQUESTPERSISTENT','NINVENTORY_CITEM_QUESTPERSISTENT'],loop('UpdateNonQuestPersistentRefCountForItems(bool increment)','ItemsInCategory[i].UpdateNonQuestPersistentRefCount(increment)'))
w('005bc836',['CTCINVENTORYBASE_VTABLE','CCATEGORY_NONQUESTPERSISTENT','NINVENTORY_CITEM_QUESTPERSISTENT'],N('''void CCategory::RemoveAllNonQuestPersistentItems()
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i) {
        std::vector<CItem>::iterator items = ItemsInCategory.begin();
        if (!items[i].IsSlotEmpty() && !items[i].IsQuestPersistentFlagSet())
            PInventory->RemoveItemFromInventory(ItemsInCategory[i].ItemType, ItemsInCategory[i].NumberOfItems);
    }
}
'''))
w('005bc8eb',['CCATEGORY_SLOTSBETWEENINDEXES'],N('''long CCategory::GetNumberOfSlotsBetweenIndexesInDirection(long fromIndex, long toIndex, long direction) const
{
    long count = 0;
    long index = fromIndex;
    while (index != toIndex) {
        index += direction;
        if (index >= (long)ItemsInCategory.size())
            index = 0;
        else if (index < 0)
            index = (long)ItemsInCategory.size() - 1;
        ++count;
    }
    return count;
}
'''))
P22='CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22'
w('005bc9c8',[P22,'CCATEGORY_ONKILL','NINVENTORY_CITEM_ONKILL'],N('''void CCategory::OnKill()
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i)
        ItemsInCategory[i].OnKill();
}
void CTCInventoryBase::OnKill()
{
    Dying = true;
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].OnKill();
}
'''))
w('005bca46',[P22,'CCATEGORY_NONQUESTPERSISTENT'],N('''void CTCInventoryBase::UpdateNonQuestPersistentRefCountForItems(bool increment)
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].UpdateNonQuestPersistentRefCountForItems(increment);
}
'''))
w('005bcf51',[P22],N('''void CTCInventoryBase::IncrementQuestPersistentRefCountForNonPersistentItems()
{
    UpdateNonQuestPersistentRefCountForItems(true);
}
'''),pre='')
w('005bccf1',['CTCINVENTORYBASE_SELECTION','CCATEGORY_DESELECTSELECTEDITEM'],N('''void CTCInventoryBase::DeselectAll()
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].DeselectSelectedItem();
}
'''))
D=['CDEFPOINTER_RELEASE_POINTEE','CTCINVENTORYBASE_VTABLE','CCATEGORY_GETNEXTOCCUPIEDSLOT','CCATEGORY_GETPDEF','CINVENTORYCATEGORYDEF_PARENTDEF']
w('005bcf61',D,N('''long CCategory::GetNextOccupiedSlot(long index) const
{
    for (unsigned long i = index + 1; i < ItemsInCategory.size(); ++i) {
        if (ItemsInCategory[i].NumberOfItems != 0)
            return i;
    }
    if (GetPDef()->WrapHighlightCursor) {
        for (long j = 0; j <= index; ++j) {
            if (ItemsInCategory[j].NumberOfItems != 0)
                return j;
        }
    }
    return index;
}
'''),['engine/_quarantine/CInventoryCategoryDef.h'])
w('005bf24a',D+['CCATEGORY_DESELECTSELECTEDITEM','CCATEGORY_REMOVESELECTEDITEM','NINVENTORY_CITEM_REMOVEITEM'],N('''void CCategory::RemoveSelectedItem()
{
    ItemsInCategory[SelectedItemIndex].RemoveItem(1);
    if (ItemsInCategory[SelectedItemIndex].IsSlotEmpty())
        DeselectSelectedItem();
    if (!GetPDef()->SelectEmptySlots && ItemsInCategory[HighlightedItemIndex].IsSlotEmpty())
        HighlightedItemIndex = GetNextOccupiedSlot(HighlightedItemIndex);
}
'''),['engine/_quarantine/CInventoryCategoryDef.h'])
w('005bf97d',['CCATEGORY_NONEMPTYITEMS','NINVENTORY_CITEM_QUESTPERSISTENT'],N('''void CCategory::GetAllNonEmptyInventoryItemsInCategory(std::vector<CItem>& items, bool includeNonQuestPersistent) const
{
    for (std::vector<CItem>::const_iterator item = ItemsInCategory.begin(); item < ItemsInCategory.end(); ++item) {
        if (!item->IsSlotEmpty()) {
            if (includeNonQuestPersistent || item->IsQuestPersistent())
                items.push_back(*item);
        }
    }
}
'''))

open(R+'005d8e20.cpp','w').write('''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ITEM_FRIEND
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryItem.h"
void CTCInventoryItem::RemoveFromInventory()
{
    if (PInventory) {
        PInventory->RemoveItemFromInventory(*ParentThing);
        PInventory = 0;
    }
}
''')
