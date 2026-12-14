// Leaf: ?GlobalUpdate@CTCInventoryBase@NInventory@@UAEX_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_TARGETINGSTATUS
#define FABLE_RETAIL_UI_BACKGROUND_CAPTURE_PASS33
#include "engine/CUserProfileManager.h"
#define FABLE_RETAIL_NINVENTORY_CITEM_GETTERS
#define FABLE_RETAIL_CCATEGORY_SETASSELECTED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "engine/NInventory_CTCInventoryBase.h"

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::GlobalUpdate(bool)
{
    if (InventoryOpen) {
        CUserProfileManager::Get().CaptureBackBufferForUIBackgroundIfNonExistant();
        if (CategoryMoving && CategoryMovement == 1.0f) {
            CategoryMoving = false;
            Categories[SelectedCategoryIndex].SetAsSelected(true);
        }
        UpdateInventoryAnim();
    }
}
