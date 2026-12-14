// Leaf: ?GetItemDescription@CTCInventoryBase@NInventory@@UBEXAAVCWideString@@J_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_DETAILS
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryItem.h"

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::GetItemDescription(CWideString& text, long itemDefIndex, bool) const
{
    text = CTCInventoryItem::GetDetails(itemDefIndex);
}
