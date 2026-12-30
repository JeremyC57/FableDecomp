// Leaf: ?ProcessExperienceActionRemove@CTCInventoryExperience@@QAEXXZ
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSACTIONS_ONE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
#include "engine/CTCInventoryExperience.h"
void CTCInventoryExperience::ProcessExperienceActionRemove()
{
    ExperienceSpendMagnitude = -1;
    ProcessExperienceAction();
}
