// Leaf: ?ProcessExperienceActionAdd@CTCInventoryExperience@@QAEXXZ
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSACTIONS_ONE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
#include "engine/CTCInventoryExperience.h"
void CTCInventoryExperience::ProcessExperienceActionAdd()
{
    ExperienceSpendMagnitude = 1;
    ProcessExperienceAction();
}
