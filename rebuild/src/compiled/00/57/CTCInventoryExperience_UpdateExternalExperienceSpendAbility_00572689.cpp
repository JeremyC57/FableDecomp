// Leaf: ?UpdateExternalExperienceSpendAbility@CTCInventoryExperience@@QAEXW4EHeroAbility@@J@Z

#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SETEXPERIENCESPENTONABILITY_ONE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_EXTERNALSPENDABILITY_ONE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCInventoryExperience.h"
void CTCInventoryExperience::UpdateExternalExperienceSpendAbility(EHeroAbility ability, long amount)
{
    GetTCInventoryAbilities()->SetExperienceSpentOnAbility(ability, amount);
}
