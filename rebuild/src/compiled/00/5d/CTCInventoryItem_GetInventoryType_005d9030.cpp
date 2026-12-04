#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
// Leaf: ?GetInventoryType@CTCInventoryItem@@QBE?AW4ETCInterfaceType@@XZ
// Ego_r 00559F80 and FableWin 01E00BE0.
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINVENTORYITEMDEF_INVENTORY_TYPE
#define FABLE_RETAIL_CLOTHING_DEFS
#include "engine/CInventoryItemDef.h"
#include "engine/CTCInventoryItem.h"

ETCInterfaceType CTCInventoryItem::GetInventoryType() const
{
    CDefPointer<const CInventoryItemDef> definition(PDef);
    return definition->InventoryType;
}