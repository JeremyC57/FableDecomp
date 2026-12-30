// CTCInventoryExperience::SetInventorySelectionState(EInventorySelectionState state) -- stores the state, then updates the layout
// Leaf: ?SetInventorySelectionState@CTCInventoryExperience@@UAEXW4EInventorySelectionState@CTCInventoryBase@NInventory@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056E59B, 15 bytes, `ret 4`; size-optimised TU. Class table 0x0124F11C slot 46.
// Callee: NInventory::CTCInventoryBase::UpdateLayout 0x005BC58B, empty in this build.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#include "rebuild_abi.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryExperience.h"
void CTCInventoryExperience::SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState state)
{
    InventorySelectionState = state;
    UpdateLayout();
}
