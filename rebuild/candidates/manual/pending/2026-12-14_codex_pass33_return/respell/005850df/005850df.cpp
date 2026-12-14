// Leaf: ?SetHighlightedItemAsQuickAccessItem@CTCInventory@@QAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_HIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_ASSIGNTHINGPC
#define FABLE_RETAIL_INVENTORY_HIGHLIGHT_PASS33
#include "engine/CTCInventory.h"

#pragma optimize("s", on)
void CTCInventory::SetHighlightedItemAsQuickAccessItem(long slot)
{
    const long thingIndex = GetHighlightedItem();
    if (thingIndex)
        SetThingAsQuickAccessItem(thingIndex, slot, false);
}
