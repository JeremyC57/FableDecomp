// CAIStateGroup_SetupWares::IsRunnable() -- runnable when the shop's stock state is out of step with its opening hours (open but packed away, closed but still set out, or not known) and the wares are not permanently stocked; a permanently stocked shop is put into the right state at once instead
// Leaf: ?IsRunnable@CAIStateGroup_SetupWares@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00927DF0, 173 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x90; without the component the out word is read as it stands), CTCShopKeeper::GetShopTC 0x00798F50, CTCShop::IsOpeningHours 0x00773950 (up to three times), IsPermanentlyStocked 0x007721A0 and
//   SetStockState 0x00773C00.
// Shape: IsOpeningHours is asked again for each part of the condition; the arms of the permanently stocked shop share one `return false`.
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
#define FABLE_RETAIL_CTCSHOP_STALL_STOCK_ACCESSORS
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

bool CAIStateGroup_SetupWares::IsRunnable()
{
    CTCShopKeeper* keeper;
    GetCreature().GetTC(TCI_SHOP_KEEPER, &keeper);
    CTCShop* shop = keeper->GetShopTC();
    if (shop != 0) {
        if ((shop->IsOpeningHours() && shop->GetStockState() == CTCShop::STOCKED_NO) || (!shop->IsOpeningHours() && shop->GetStockState() == CTCShop::STOCKED_YES) ||
            shop->GetStockState() == CTCShop::STOCKED_DONTKNOW) {
            if (shop->IsPermanentlyStocked()) {
                if (shop->IsOpeningHours())
                    shop->SetStockState(CTCShop::STOCKED_YES);
                else
                    shop->SetStockState(CTCShop::STOCKED_NO);
                return false;
            }
            return true;
        }
    }
    return false;
}
