// CTCInventoryItem::OnCreate() -- take the inventory-item sub-def of the parent thing's definition into PDef
// Leaf: ?OnCreate@CTCInventoryItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D9380, 44 bytes (plain `ret`). Vtable 0x01240004 (CTCInventoryItem, rtti-vtables.tsv) slot 4
// Callees: CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer&) @ 0x005BADE1 (landed; the result ignored), the def's virtual
// slot 1 on the last release (a sibling-call `jmp`).
// Shape: `GetPBaseDef()` is an inline by-value copy of the thing's def pointer (null-tested add-ref into esi, null-tested release).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_VT_CTCINVENTORYITEM
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCInventoryItem.h"

void CTCInventoryItem::OnCreate()
{
    ParentThing->GetPBaseDef()->GetSubDef(&PDef);
}
