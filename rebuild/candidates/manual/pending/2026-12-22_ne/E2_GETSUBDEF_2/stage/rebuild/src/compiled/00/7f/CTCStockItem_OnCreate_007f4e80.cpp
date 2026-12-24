// CTCStockItem::OnCreate() -- once: take the stock-item sub-def of the parent thing's definition and copy its default price and stealable flag
// Leaf: ?OnCreate@CTCStockItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F4E80, 68 bytes (plain `ret`). Vtable 0x01240C1C (CTCStockItem, rtti-vtables.tsv) slot 4.
// Callees: CDefClassBase::GetSubDef<CStockItemDef>(CDefPointer*) @ 0x0059350C (manifest "GetSubDef<CAbilityDef>", a byte-twin
// template; the result is ignored), the def's virtual slot 1 on the last release.
// Identity: CTCStockItem vtable 0x01240C1C slot 4 (rtti-vtables-full: this address in that one slot only), the CTCBase::OnCreate
// override; Ego_r.pdb / FableWin.pdb ?OnCreate@CTCStockItem@@UAEXXZ.
// Layout (HP31, 2026-11-30): the retail polymorphic class (FABLE_RETAIL_CTCSTOCKITEM, CTCBase base) with the HP31 override
// declarations: engine/CTCStockItem.h (Ego_r.pdb) Stealable +0x0d, Initialised +0x0e, Price +0x10; the parent thing through
// CTCBase::GetParentThing (FableWin.pdb inline, ParentThing +0x04). CThing's definition pointer at +0x70 (retail, as the landed
// CTCInventoryItem/CThing models); CStockItemDef (Ego_r.pdb): DefaultPrice +0x28, DefaultIsStealable +0x2c.
// Shape: the def pointer is zeroed after the argument push (declared, then the call); the object is read once and released
// by hand WITHOUT a null test (`dec [ecx+4] ; jne`), so retail trusts GetSubDef to fill it.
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
#define FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CStockItemDef.h"
#include "engine/CTCStockItem.h"
#include "engine/CDefClassBase_GetSubDef.h"

void CTCStockItem::OnCreate()
{
    if (!Initialised) {
        CDefPointer<const CStockItemDef> stock_def;
        GetParentThing().PeekBaseDef().GetSubDef(&stock_def);
        Price = stock_def->DefaultPrice;
        Stealable = stock_def->DefaultIsStealable;
        Initialised = true;
    }
}
