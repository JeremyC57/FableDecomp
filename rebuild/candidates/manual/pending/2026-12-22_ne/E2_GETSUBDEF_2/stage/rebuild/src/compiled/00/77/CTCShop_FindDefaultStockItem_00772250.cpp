// CTCShop::FindDefaultStockItem(long defIndex) -- the shop def's default stock entry for an item def: first by the item's own def index, then by its inventory item's category; 0 when the item has no stock/inventory sub-def or the shop lists neither
// Leaf: ?FindDefaultStockItem@CTCShop@@QBEPBVCShopItem@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00772250, 378 bytes (`ret 4`, returns const CShopItem*).
// Callees: CTCBase::GetDefinitionManager() const 0x006869D0; CDefinitionManager::GetPDefFromGlobalIndex(long) 0x009AD9E0
//          (CDefPointer by value, homed in the dead `defIndex` argument slot); CDefClassBase::GetSubDef<CStockItemDef>
//          0x0059350C (pushes "CStockItemDef") and GetSubDef<CInventoryItemDef> 0x005BADE1 (manifest "GetSubDef<CAbilityDef>"
//          labels are propagated byte twins); CDefClassBase::GetSubDef<CShopDef> 0x005130A0 (landed GetName 0x00772610); the
//          defs' virtual slot 1 on release.
// Layout: CTCShop ParentThing +0x04; CThing PDef +0x70; CShopDef DefaultStock +0x40 and StockCategoryDefaults +0x4c (STLport vectors of
//          0x48-byte CShopItemDef: Type +0x28, CShopItem +0x2c); CInventoryItemDef InventoryCategory +0x3c (Ego_r.pdb).
// Shape: the three sub-defs are null-tested CDefPointer locals; the by-value def is the DecRef-then-GetRefCount temporary form.
// Shared headers (ED2 2026-12-23): GetSubDef<T> is the shared body of engine/CDefClassBase_GetSubDef.h, called out of line.
#define FABLE_RETAIL_CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CINVENTORYITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CINVENTORYITEMDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CSTOCKITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CINVENTORYITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTCSHOP
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopDef.h"
#include "engine/CStockItemDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CTCShop.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
const CShopItem* CTCShop::FindDefaultStockItem(long defIndex) const
{
    CDefPointer<const CDefClassBase> def = GetDefinitionManager().GetPDefFromGlobalIndex(defIndex);
    CDefPointer<const CStockItemDef> stockDef;
    CDefPointer<const CInventoryItemDef> itemDef;
    CDefPointer<const CShopDef> shopDef;
    if (def->GetSubDef(&stockDef) && def->GetSubDef(&itemDef) && ParentThing->PeekBaseDef().GetSubDef(&shopDef)) {
        for (std::vector<CShopItemDef>::const_iterator it = shopDef->DefaultStock.begin(); it != shopDef->DefaultStock.end(); ++it)
            if (it->Type == defIndex)
                return &it->Item;
        for (std::vector<CShopItemDef>::const_iterator it2 = shopDef->StockCategoryDefaults.begin(); it2 != shopDef->StockCategoryDefaults.end(); ++it2)
            if (it2->Type == itemDef->InventoryCategory)
                return &it2->Item;
    }
    return 0;
}
