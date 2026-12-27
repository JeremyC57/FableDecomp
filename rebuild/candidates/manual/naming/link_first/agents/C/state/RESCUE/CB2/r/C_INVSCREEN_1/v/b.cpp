// x
// Leaf: _$E2
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#include "engine/CTCInventoryItem.h"
#include "engine/CDefPointer.h"
class CInventoryItemDef;
CDefPointer<const CInventoryItemDef> CTCInventoryItem::MostRecentInventoryItemDef;
#pragma optimize("s", on)
