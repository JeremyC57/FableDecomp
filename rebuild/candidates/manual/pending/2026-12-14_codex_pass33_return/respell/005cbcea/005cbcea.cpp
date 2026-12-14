// Leaf: ?OnItemSelected@CTCInventoryWeapons@@UAEXJAA_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_HIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_INVENTORY_SELECT_PASS33
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCInventoryItem.h"

#pragma optimize("s", on)
void CTCInventoryWeapons::OnItemSelected(long itemDefIndex, bool& handled)
{
    handled = false;
    if (CTCInventoryItem::IsWeapon(itemDefIndex))
        SetThingAsActiveWeapon(itemDefIndex, 0);
}
