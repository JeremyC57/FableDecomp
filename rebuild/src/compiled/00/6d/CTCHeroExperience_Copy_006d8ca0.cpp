// CTCHeroExperience::Copy(const CTCBase&) -- copy another hero-experience component's totals, both stat vectors and the able-to-gain flag,
//   then re-evaluate every trainable stat's abilities (silently) and announce the level change
// Leaf: ?Copy@CTCHeroExperience@@UAEXABVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D8CA0, 82 bytes (+14 int3 padding), `ret 4`. CTCHeroExperience vtable 0x0125F6C4 slot 12.
// Names: Ego_r.pdb / FableWin.pdb ?Copy@CTCHeroExperience@@UAEXABVCTCBase@@@Z (public virtual), the vftable's slot 12 spelling (vtgate2
//   of the ported ctor TU, run he).
// Callees: std::vector<long>::operator=(const vector<long>&) 0x00454886 (out of line twice: FABLE_RETAIL_STLP_VECTOR_ASSIGN; STLport
//   spelling bound by the landed 0x00AFE660), CTCHeroExperience::UpdateAbilitiesForStat(EHeroTrainableStatType, bool) 0x006D8170 and
//   CTCHeroExperience::OnStatLevelChange(bool) 0x006D83B0 (private, Ego_r.pdb / FableWin.pdb; engine/CTCHeroExperience.h UPGRADESTAT).
// Port (agent DEF33): was a row-local CTCHeroExperience_Retail model (CLongVector, `Copy(const CTCHeroExperience_Retail*)` QAEXPBU1, a
//   made-up class). Now engine/CTCHeroExperience.h FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES (the retail-layout members: vectors +0x18 /
//   +0x24, AbleToGainExperience +0x3C): `other` is the same component type (static_cast, no adjustment: CTCBase is the only base).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES
#define FABLE_RETAIL_CTCHEROEXPERIENCE_UPGRADESTAT
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::Copy(const CTCBase& other_base)
{
    const CTCHeroExperience& other = static_cast<const CTCHeroExperience&>(other_base);
    TotalExperiencePoints = other.TotalExperiencePoints;
    ExperiencePointsAvailableToSpend = other.ExperiencePointsAvailableToSpend;
    StatExperiencePoints = other.StatExperiencePoints;
    TrainableStatLevels = other.TrainableStatLevels;
    AbleToGainExperience = other.AbleToGainExperience;
    for (long stat = 0; stat < 10; ++stat)
        UpdateAbilitiesForStat((EHeroTrainableStatType)stat, true);
    OnStatLevelChange(false);
}
