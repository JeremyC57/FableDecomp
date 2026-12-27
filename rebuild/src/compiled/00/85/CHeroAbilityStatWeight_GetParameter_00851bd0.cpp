// CHeroAbilityStatWeight::GetParameter(const CTCHeroExperience& experience) const -- the weighted mean of the levels of the stats, each as a fraction of its highest level
// Leaf: ?GetParameter@CHeroAbilityStatWeight@@QBEMABVCTCHeroExperience@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00851BD0, 237 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetTrainableStatLevel 0x006D6520, GetTrainableStatMaxLevel 0x006D6770.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroAbilityStatWeight.h"

extern const float DELTA_NOTIONAL_ZERO;                                  // 0x0129BA3C

float CHeroAbilityStatWeight::GetParameter(const CTCHeroExperience& experience) const
{
    float totalWeight = 0.0f;
    float total = 0.0f;
    for (std::map<EHeroTrainableStatType, float>::const_iterator it = StatWeights.begin(); it != StatWeights.end(); ++it) {
        EHeroTrainableStatType stat = it->first;
        float weight = it->second;
        float level = (float)experience.GetTrainableStatLevel(stat);
        total += level / experience.GetTrainableStatMaxLevel(stat) * weight;
        totalWeight += weight;
    }
    if (totalWeight < DELTA_NOTIONAL_ZERO)
        return 0.0f;
    return total / totalWeight;
}
