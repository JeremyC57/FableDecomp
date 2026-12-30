// NInventory::CTCInventoryBase::DeselectAll() -- clears the selection of every category (no selected item, highlight on the first slot)
// Leaf: ?DeselectAll@CTCInventoryBase@NInventory@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCCF1, 60 bytes; size-optimised TU. No callee: the reset of a category is expanded. Caller: 0x005B49B9.
// Shape: the stores may alias the vector, so its start and size() are read again in every turn and `this` stays in ecx.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CCATEGORY_DESELECTSELECTEDITEM
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::DeselectAll()
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].DeselectSelectedItem();
}
}
