// CAIStateGroup_SetupWares::InitCreaturePosition() -- the shopkeeper arrives: in opening hours the shop is emptied and set out anew, outside them a shop that is not permanently stocked is emptied; the creature is never placed
// Leaf: ?InitCreaturePosition@CAIStateGroup_SetupWares@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00927EA0, 131 bytes (+ int3 padding), slot 3 of the class table 0x0128AD04.
// Callees: CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x90), CTCShopKeeper::GetShopTC 0x00798F50, CTCShop::IsOpeningHours 0x00773950, RemoveStockItemsFromShop 0x00773E10, StockDisplay 0x00774C60, SetStockState 0x00773C00 and
//   IsPermanentlyStocked 0x007721A0.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_STOCKSTATE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_SetupWares.h"
#include "engine/CTCShop.h"
#include "engine/CTCShopKeeper.h"

bool CAIStateGroup_SetupWares::InitCreaturePosition()
{
    CTCShopKeeper* keeper;
    if (GetCreature().GetTC(TCI_SHOP_KEEPER, &keeper)) {
        CTCShop* shop = keeper->GetShopTC();
        if (shop != 0) {
            if (shop->IsOpeningHours()) {
                shop->RemoveStockItemsFromShop();
                shop->StockDisplay();
                shop->SetStockState(CTCShop::STOCKED_YES);
            } else if (!shop->IsPermanentlyStocked()) {
                shop->RemoveStockItemsFromShop();
            }
        }
    }
    return false;
}
