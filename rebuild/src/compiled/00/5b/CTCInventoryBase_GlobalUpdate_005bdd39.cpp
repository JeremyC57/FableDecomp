// CTCInventoryBase::GlobalUpdate(float deltaTime) -- while the inventory is open: refreshes the UI background capture, finishes a category slide that reached 1.0 by selecting the category, then updates the item animation
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BDD39, length 83 bytes; size TU; NInventory::CTCInventoryBase vtable 0x01253DBC slot 26.
// Callees: CTBaseSingleton<CUserProfileManager>::Get @ 0x0040D2A0 (`__fastcall`, no arguments),
// CUserProfileManager::CaptureBackBufferForUIBackgroundIfNonExistant @ 0x004075B0, CCategory::SetAsSelected(bool) @ 0x005BC934,
// CTCInventoryBase::UpdateInventoryAnim @ 0x005BD699. Constant 1.0f @ 0x0122DED8.
// Retail CTCInventoryBase: no engine header; PDB layout minus 4 bytes per preceding std::vector: Categories +0x20,
// InventoryOpen +0x58, SelectedCategoryIndex +0x70, Dying +0x88, CategoryMoving +0x89, CategoryMovement +0x8C.
// Shape: `fld 1.0 ; fld member ; fucompp ; test ah,44h ; jp` is `member == 1.0f`; CategoryMoving is addressed
// twice (test + clear), hence `lea ecx,[esi+89h]`. The float argument is unused.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bdd39 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
