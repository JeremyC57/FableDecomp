// CTCInventoryExperience::GetHeroTrainableAbilityType(long button) -- the ability that a button trains in the selected category
// Leaf: ?GetHeroTrainableAbilityType@CTCInventoryExperience@@QAE?AW4EHeroAbility@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056E674, 66 bytes, `ret 4`; size-optimised TU. The twin of GetHeroTrainableStatType 0x0056E632.
//   Caller: UpdateExperienceSpendAbility 0x0057238F.
// Shape: a linear search of the 20 entries at 0x0137C960 for {category, button}; a search without a match reads the entry behind the table.
// Callees: NInventory::CTCInventoryBase::GetSelectedCategory 0x005BCACE, NInventory::CCategory::GetCategoryIdentifier 0x005BD1B3.
// The table's name is descriptive: no PDB names the file static.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_CATEGORYIDENTIFIER
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_TRAINABLEABILITYTYPE
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryExperience.h"
struct STrainableEntry {
    EHeroAbility Result;   // +0x0; the twin 0x0056E632 has a struct of the same name with a long here, because its table holds statistics
    long Category;         // +0x4 NInventory::EInventoryCategoryIdentifier
    long Button;           // +0x8
};
extern STrainableEntry g_TrainableAbilityTable[20];   // 0x0137C960
EHeroAbility CTCInventoryExperience::GetHeroTrainableAbilityType(long button)
{
    long category = 0;
    NInventory::CCategory* selected = GetSelectedCategory();
    if (selected)
        category = selected->GetCategoryIdentifier();
    long i;
    for (i = 0; i < 20; ++i) {
        if (g_TrainableAbilityTable[i].Category == category && g_TrainableAbilityTable[i].Button == button)
            break;
    }
    return g_TrainableAbilityTable[i].Result;
}
