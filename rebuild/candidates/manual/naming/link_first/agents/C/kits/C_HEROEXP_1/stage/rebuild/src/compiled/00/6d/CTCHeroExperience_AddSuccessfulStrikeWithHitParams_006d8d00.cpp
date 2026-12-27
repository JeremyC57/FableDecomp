// CTCHeroExperience::AddSuccessfulStrikeWithHitParams(const CHitParameters& params) -- counts a strike for every kind of damage
// Leaf: ?AddSuccessfulStrikeWithHitParams@CTCHeroExperience@@QAEXABVCHitParameters@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D8D00, 131 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: AddSuccessfulStrikeOfType 0x006D8790.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MULTISTRIKE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKEOFTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKEWITHHITPARAMS
#define FABLE_RETAIL_CHITPARAMETERS_DAMAGEMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CThing.h"
#include "engine/CHitParameters.h"

void CTCHeroExperience::AddSuccessfulStrikeWithHitParams(const CHitParameters& params)
{
    for (std::map<EDamageAttribute, float>::const_iterator it = params.GetDamageMap().begin(); it != params.GetDamageMap().end(); ++it)
        AddSuccessfulStrikeOfType(it->first, it->second, params.IsBlockCounter() || params.IsKnockDown() || params.IsFlourish());
}
