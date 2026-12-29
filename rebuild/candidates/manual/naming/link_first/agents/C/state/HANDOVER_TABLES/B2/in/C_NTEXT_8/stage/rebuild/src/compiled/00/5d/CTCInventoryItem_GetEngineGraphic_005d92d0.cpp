// CTCInventoryItem::GetEngineGraphic() const -- the engine graphic of the item's def (+0x25 of the def object), read through a counted def pointer that is released again
// Leaf: ?GetEngineGraphic@CTCInventoryItem@@QBEABVCEngineGraphic@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D92D0. Name: Ego_r.pdb / FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#define FABLE_RETAIL_CTCINVENTORYITEM_ENGINEGRAPHIC
#include "fable_string.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CTCInventoryItem.h"

const CEngineGraphic& CTCInventoryItem::GetEngineGraphic() const
{
    CDefPointer<const CInventoryItemDef> def(PDef);
    return def->Graphic;
}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
