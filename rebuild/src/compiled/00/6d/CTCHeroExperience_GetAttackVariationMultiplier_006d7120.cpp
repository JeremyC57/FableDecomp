// Leaf: ?GetAttackVariationMultiplier@CTCHeroExperience@@ABEMXZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_CATTACKHISTORYCOMBO_ISCOMBOSUCCESS
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES
#define FABLE_RETAIL_CTCHEROEXPERIENCE_GETATTACKVARIATIONMULTIPLIER
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"

enum EAttackHistoryType { ATTACK_HISTORY_SAME_AS_PREVIOUS = 0, ATTACK_HISTORY_DIFFERENT_FROM_PREVIOUS = 1, ATTACK_HISTORY_SPECIFIC = 2 };
#define DAMAGE_ATTRIBUTE_NONE ((EDamageAttribute)-1)

#pragma auto_inline(off)
bool CAttackHistoryCombo::IsComboSuccess(const std::list<std::pair<EDamageAttribute,long> >& history) const    // 0x006D7080
{
    typedef std::list<std::pair<EDamageAttribute,long> > THistory;
    typedef std::vector<std::pair<EAttackHistoryType,EDamageAttribute> > TCombo;
    if (history.empty())
        return false;
    THistory::const_reverse_iterator attackIt = history.rbegin();
    EDamageAttribute attack = (*attackIt++).first;
    for (TCombo::const_iterator step = AttackCombo.end(); step != AttackCombo.begin(); --step) {
        if (attack == DAMAGE_ATTRIBUTE_NONE)
            return false;
        EAttackHistoryType type = step[-1].first;
        if (type == ATTACK_HISTORY_SPECIFIC && attack != step[-1].second)
            return false;
        if (attackIt != history.rend()) {
            EDamageAttribute previous = (*attackIt).first;
            if (previous != DAMAGE_ATTRIBUTE_NONE) {
                if (type == ATTACK_HISTORY_DIFFERENT_FROM_PREVIOUS) {
                    if (attack == previous)
                        return false;
                }
                else if (type == ATTACK_HISTORY_SAME_AS_PREVIOUS) {
                    if (attack != previous)
                        return false;
                }
                attack = (*attackIt++).first;
                continue;
            }
        }
        attack = DAMAGE_ATTRIBUTE_NONE;
    }
    return true;
}
#pragma auto_inline(on)

float CTCHeroExperience::GetAttackVariationMultiplier() const          // 0x006D7120
{
    float multiplier = 1.0f;
    for (std::vector<CAttackHistoryCombo>::const_iterator it = PDef->AttackHistoryCombos.begin(), end = PDef->AttackHistoryCombos.end(); it != end; ++it)
        if (multiplier < it->Multiplier && it->IsComboSuccess(AttackHistory))
            multiplier = it->Multiplier;
    return multiplier;
}
