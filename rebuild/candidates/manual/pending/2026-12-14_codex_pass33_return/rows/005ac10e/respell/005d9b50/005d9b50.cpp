// Flags: /O2 /Oy /W3
// Leaf: ?IsBuyable@CTCInventoryItem@@SI_NJ@Z
#define FABLE_RETAIL_INVENTORY_ITEM_CACHE_STORAGE_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#define FABLE_RETAIL_CLOTHING_DEFS
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
class CWideString;
#include "engine/CDefPointer.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CTCInventoryItem.h"

bool __fastcall CTCInventoryItem::IsBuyable(long defIndex)
{
    if (CacheDef(defIndex))
        return MostRecentInventoryItemDef->IsBuyable;
    return false;
}
