// CHeroAbilityStatPackage::IsValid(const CTCHeroExperience& experience) const -- every stat of the hero reaches its threshold
// Leaf: ?IsValid@CHeroAbilityStatPackage@@QBE_NABVCTCHeroExperience@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00851B50, 121 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetTrainableStatLevel 0x006D6520.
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
#include "engine/CHeroAbilityStatPackage.h"

bool CHeroAbilityStatPackage::IsValid(const CTCHeroExperience& experience) const
{
    for (std::map<EHeroTrainableStatType, long>::const_iterator it = StatThresholds.begin(); it != StatThresholds.end(); ++it) {
        long threshold = it->second;
        if (experience.GetTrainableStatLevel(it->first) < threshold)
            return false;
    }
    return true;
}
