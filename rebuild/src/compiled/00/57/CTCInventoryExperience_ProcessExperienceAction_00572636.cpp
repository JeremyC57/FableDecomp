// CTCInventoryExperience::ProcessExperienceAction() -- spends experience on the stat or the ability of the selected category
// Leaf: ?ProcessExperienceAction@CTCInventoryExperience@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00572636, 60 bytes; size-optimised TU.
// Shape: a switch on the category identifier: strength and skill always buy the stat; the three magic categories buy the ability unless the
//   indicator stands on the first row, which is the stat. Both calls are tail jumps.
// Callees: NInventory::CTCInventoryBase::GetSelectedCategory 0x005BCACE, NInventory::CCategory::GetCategoryIdentifier 0x005BD1B3,
//   UpdateExperienceSpendStat 0x0057229B, UpdateExperienceSpendAbility 0x0057238F.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_CATEGORYIDENTIFIER
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_UPDATESPEND
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryExperience.h"
void CTCInventoryExperience::ProcessExperienceAction()
{
    NInventory::CCategory* selected = GetSelectedCategory();
    if (selected) {
        switch (selected->GetCategoryIdentifier()) {
        case NInventory::INVENTORY_CATEGORY_IDENTIFIER_EXPERIENCE_STRENGTH:
        case NInventory::INVENTORY_CATEGORY_IDENTIFIER_EXPERIENCE_SKILL:
            UpdateExperienceSpendStat();
            break;
        case NInventory::INVENTORY_CATEGORY_IDENTIFIER_EXPERIENCE_WILL_WEAPON_MAGIC:
        case NInventory::INVENTORY_CATEGORY_IDENTIFIER_EXPERIENCE_WILL_ABILITY_MAGIC:
        case NInventory::INVENTORY_CATEGORY_IDENTIFIER_EXPERIENCE_WILL_PURE_MAGIC:
            if (statIndicatorPos)
                UpdateExperienceSpendAbility();
            else
                UpdateExperienceSpendStat();
            break;
        }
    }
}
