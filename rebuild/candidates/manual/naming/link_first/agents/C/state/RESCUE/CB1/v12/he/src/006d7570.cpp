// CTCHeroExperience::OnRegionLoad() -- lowers the multiplier for the new region and starts its timer again
// Leaf: ?OnRegionLoad@CTCHeroExperience@@QAEXXZ
// Calls: GetActiveComboMultiplierData 0x006D72D0, __ftol2.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_ONREGIONLOAD
#define FABLE_RETAIL_CTCHEROEXPERIENCE_GETPHEROCOMBATDEF
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MULTISTRIKE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CMainGameComponent.h"

void CTCHeroExperience::OnRegionLoad()
{
    if (!GetPHeroCombatDef().IsNull()) {
        ExperienceMultiplierParam *= PDef->ExperienceMultiplierRegionChangeMultiplier;
        ExperienceAttenuationTimer = (long)(CMainGameComponent::GetConstantFPS() * GetActiveComboMultiplierData().ExperienceMultiplierNumSecondsForAttenuation);
    }
}
