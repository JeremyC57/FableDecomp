// CTCInventoryItem::OnCreate() -- takes the inventory item part of the thing's definition into PDef
// Leaf: ?OnCreate@CTCInventoryItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D9380, 44 bytes, thiscall; slot 4 of the class table 0x01240004.
// Name: Ego_r.pdb and FableWin.pdb. The row had a derived class of its own.
// Callee: CDefClassBase::GetSubDef<CInventoryItemDef> @ 0x005BADE1 (the result ignored); the thing's definition is copied and released in place.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_CTCINVENTORYITEM_VTABLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCInventoryItem.h"

void CTCInventoryItem::OnCreate()
{
    ParentThing->GetPBaseDef()->GetSubDef(&PDef);
}
