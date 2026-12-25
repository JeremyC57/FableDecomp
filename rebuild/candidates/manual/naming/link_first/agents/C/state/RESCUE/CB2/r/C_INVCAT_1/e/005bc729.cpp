// NInventory::CItem::IsQuestPersistent() const -- true when the item has no per-item data, is flagged quest-persistent, or holds quest references
// Leaf: ?IsQuestPersistent@CItem@NInventory@@QBE_NXZ
// Retail: Fable.exe @ 0x005BC729, 29 bytes. Null PPerItemData -> `mov al,1`;
// otherwise QuestPersistent (+0x18) || QuestPersistentRefCount (+0x1c) > 0 (`xor eax,eax ; inc eax` true arm). Only caller
// CCategory::GetAllNonEmptyInventoryItemsInCategory 0x005BF995.
// Caveat: the CPerItemData ctor 0x005C14A6 sets +0x18 = true and +0x1c = -1, so the Ego_r.pdb names on these two fields
// may not be the retail ones.
// Opt: size TU (`xor eax,eax ; inc eax` for the `||` true arm). Shape: the non-null test first puts the null arm last.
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
bool CItem::IsQuestPersistent() const
{
    if (PPerItemData.Get())
        return PPerItemData.Get()->QuestPersistent || PPerItemData.Get()->QuestPersistentRefCount > 0;
    return true;
}
}
