// NInventory::CItem::UpdateNonQuestPersistentRefCount(bool increment) -- bumps (or clears) the per-item quest reference count unless the item is flagged quest-persistent
// Leaf: ?UpdateNonQuestPersistentRefCount@CItem@NInventory@@QAEX_N@Z
// Retail: Fable.exe @ 0x005BC70A, 31 bytes, `ret 4`. Body: with PPerItemData non-null and QuestPersistent (+0x18) clear,
// `++QuestPersistentRefCount` (+0x1c) when the argument is true, else set it to 0. Only caller 0x005BC817.
// Opt: size TU (one `xor ecx,ecx` zero shared by the byte compares and the store). Shape: the pointer read into a
// local frees ecx for the zero (reading the member twice allocates edx).
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CItem::UpdateNonQuestPersistentRefCount(bool increment)
{
    CPerItemData* data = PPerItemData.Get();
    if (data && !data->QuestPersistent) {
        if (increment)
            ++data->QuestPersistentRefCount;
        else
            data->QuestPersistentRefCount = 0;
    }
}
}
