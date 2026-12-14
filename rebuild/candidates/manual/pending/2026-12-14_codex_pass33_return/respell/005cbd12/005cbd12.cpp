// Leaf: ?SetHighlightedWeaponAsActiveWeapon@CTCInventoryWeapons@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_HIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_INVENTORY_HIGHLIGHT_PASS33
#include "engine/CTCInventoryWeapons.h"

#pragma optimize("s", on)
void CTCInventoryWeapons::SetHighlightedWeaponAsActiveWeapon()
{
    const long itemDefIndex = GetHighlightedItem();
    if (itemDefIndex > 0)
        SetThingAsActiveWeapon(itemDefIndex, 0);
}
