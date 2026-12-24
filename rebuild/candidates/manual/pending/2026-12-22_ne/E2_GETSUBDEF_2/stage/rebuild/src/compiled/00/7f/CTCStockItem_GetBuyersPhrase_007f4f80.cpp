// CTCStockItem::GetBuyersPhrase() -- fetch the parent thing's CStockItemDef through GetSubDef, read its BuyersPhrase (+0x34), release the def by hand and return the value
// Leaf: ?GetBuyersPhrase@CTCStockItem@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007f4f80, 52 bytes, thiscall, plain `ret`.
// Identity (proven): Ego_r.pdb ?GetBuyersPhrase@CTCStockItem@@QAEKXZ; GetSubDef<CStockItemDef> callee; CStockItemDef::BuyersPhrase +0x34 (Ego_r.pdb; the landed sibling CTCStockItem::GetSellersBanter 0x007F4F40 reads SellersBanter +0x30); caller CAIStateGroup_BuyFromSeller::Update 0x00919AE0.
// Callees: CDefClassBase::GetSubDef<CStockItemDef>(CDefPointer<const CStockItemDef>*) const 0x0059350C (Ego_r.pdb template member); the def's
//   Destroy() (vtable slot 1) on the last release.
// Layout: engine/CTCBase.h (ParentThing +0x04); retail CThing holds its definition pointer at +0x70 (as the landed
//   CTCStockItem::OnCreate 0x007F4E80; the Ego_r.pdb CThing layout differs there).
// Shape (family L018): the def pointer is zeroed after its address is pushed, the field is read before the hand-written
//   release (load / dec / store count, Destroy at zero, no null test) -- the landed 0x007F4F40 idiom.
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
#define FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CStockItemDef.h"
#include "engine/CTCStockItem.h"
#include "engine/CDefClassBase_GetSubDef.h"

unsigned long CTCStockItem::GetBuyersPhrase()
{
    CDefPointer<const CStockItemDef> stock_def;
    GetParentThing().PeekBaseDef().GetSubDef(&stock_def);
    return stock_def->BuyersPhrase;
}
