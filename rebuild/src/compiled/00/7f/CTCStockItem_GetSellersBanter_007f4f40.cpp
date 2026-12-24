// CTCStockItem::GetSellersBanter() -- the seller's banter text id of the stock item's CStockItemDef (fetched through the parent thing's def, released by hand)
// Leaf: ?GetSellersBanter@CTCStockItem@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F4F40, 52 bytes, `ret`. Catalogued FUN_007f4f40 (unreferenced); named from
//   Ego_r.pdb `?GetSellersBanter@CTCStockItem@@QAEKXZ` (unsigned long result) and CStockItemDef::SellersBanter +0x30
//   (its sibling GetBuyersPhrase would read +0x34). It sits among the CTCStockItem methods (OnSerialise 0x007F4ED0,
//   GetShopTC 0x007F4FC0).
// Callees: CDefClassBase::GetSubDef<CStockItemDef>(CDefPointer*) @ 0x0059350C (manifest "GetSubDef<CAbilityDef>", a
//   byte-twin template; the result is ignored), the def's virtual slot 1 on the last release.
// Layout: engine/CTCStockItem.h (Ego_r.pdb); the header pads the CTCBase prefix, so the parent thing (+0x04) is read
//   through an accessor. CThing's definition pointer at +0x70 (retail, as the landed CTCStockItem::OnCreate 0x007F4E80).
// Shape: the landed OnCreate idiom: the def pointer is zeroed after the argument push, the def is read once and released
//   by hand WITHOUT a null test (`dec [ecx+4] ; jne`), the banter loaded before the release.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CSTOCKITEMDEF
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCSTOCKITEM_GETSELLERSBANTER
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CStockItemDef.h"
#include "engine/CTCStockItem.h"
#include "engine/CDefClassBase_GetSubDef.h"

unsigned long CTCStockItem::GetSellersBanter()
{
    CDefPointer<const CStockItemDef> stock_def;
    GetParentThing().PeekBaseDef().GetSubDef(&stock_def);
    return stock_def->SellersBanter;
}
