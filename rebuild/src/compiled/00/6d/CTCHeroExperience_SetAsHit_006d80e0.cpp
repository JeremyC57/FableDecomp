// CTCHeroExperience::SetAsHit() -- the hero was hit: the flourish is lost, the "multiplier lost" sound plays, and the multiplier falls back
// Leaf: ?SetAsHit@CTCHeroExperience@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D80E0, 134 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: OnComboMultiplierDecrease 0x006D7E70, PlayCombatMultiplierSound 0x006D7640 (anonymous namespace), GetActiveComboMultiplierData 0x006D72D0,
//   GetExperienceFallbackMultiplierForMultiplier 0x006D73D0, __ftol2.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_PICKUP_MULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER_INLINE
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MULTISTRIKE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_COMBODECREASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CMainGameComponent.h"

namespace {
void FABLE_FASTCALL PlayCombatMultiplierSound(CThing& thing, const std::map<long, CDefString>& sounds, long multiplier);   // 0x006D7640
}

void CTCHeroExperience::SetAsHit()
{
    OnComboMultiplierDecrease();
    long multiplier = GetExperiencePickUpMultiplier();
    if (multiplier > 1)
        PlayCombatMultiplierSound(GetParentThing(), PDef->ComboMultiplierLost, multiplier);
    ExperienceAttenuationTimer = (long)(CMainGameComponent::GetConstantFPS() * GetActiveComboMultiplierData().ExperienceMultiplierNumSecondsForAttenuation);
    ExperienceMultiplierParam = GetExperienceMultiplierParamForMultiplier(GetExperienceFallbackMultiplier());
}
