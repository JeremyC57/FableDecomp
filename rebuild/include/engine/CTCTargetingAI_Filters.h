#ifndef FABLE_ENGINE_CTCTARGETINGAI_FILTERS_H
#define FABLE_ENGINE_CTCTARGETINGAI_FILTERS_H
// Original complete PDB records in both Ego_r and FableWin; native007f6200 layout/calls.
#include "engine/CThingFilter_IsAICreatureWillingToAttack.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_IsThingAbleToBeEngagedInCombat.h"
#include "engine/CThingFilter_EnemyCreature.h"
#include "engine/CThingFilter_IsNotList.h"
namespace {
class CThingFilter_IsAICreatureAwareOfMoreGenerous : public std::unary_function<CThingCreatureBase,bool> {
public:
 CThingFilter_IsAICreatureAwareOfMoreGenerous(CThingAICreature const * p0);
 bool operator()(CThingCreatureBase const & p0) const;
private:
 CThingAICreature const * PCreature;
};
class CThingFilter_IsValidAttackTargetForCreature {
public:
 CThingFilter_IsValidAttackTargetForCreature(CThingAICreature const & p0, std::vector<CThing const *,std::allocator<CThing const *> > const & p1, bool p2);
 bool operator()(CThingCreatureBase const & p0) const;
private:
 CThingFilter_IsAICreatureWillingToAttack FilterWilling;
 CThingFilter_IsAICreatureAwareOfMoreGenerous FilterAware;
 CThingFilter_IsNot FilterNot;
 CThingFilter_IsThingAbleToBeEngagedInCombat FilterAbleToBeEngaged;
 CThingFilter_EnemyCreature FilterEnemy;
 CThingFilter_IsNotList FilterNotInList;
 bool CheckAwareness;
 bool IAmAGhostExclaim;
};
}

#if defined(FABLE_RETAIL_TARGETINGAI_FILTER_CTOR_PASS32) || defined(FABLE_RETAIL_TARGETINGAI_FILTER_PREDICATE_PASS32)
// FableWin tc_targeting_ai.obj stream 260 supplies the filter locals and members.
// The retail constructor is 007F6D70 and the predicate is 007F6DF0.
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#endif
#ifdef FABLE_RETAIL_TARGETINGAI_FILTER_CTOR_PASS32
inline CThingFilter_IsAICreatureWillingToAttack::CThingFilter_IsAICreatureWillingToAttack(const CThingAICreature& creature)
    : SourceCreature(creature) {}
inline CThingFilter_IsAICreatureAwareOfMoreGenerous::CThingFilter_IsAICreatureAwareOfMoreGenerous(const CThingAICreature* creature)
    : PCreature(creature) {}
#ifdef FABLE_RETAIL_TARGETINGAI_FILTER_LINK_PASS33
inline
#endif
CThingFilter_IsValidAttackTargetForCreature::CThingFilter_IsValidAttackTargetForCreature(
    const CThingAICreature& creature, const std::vector<const CThing*>& exclusion_list, bool check_awareness)
    : FilterWilling(creature), FilterAware(&creature), FilterNot(creature), FilterEnemy(creature),
      FilterNotInList(exclusion_list), CheckAwareness(check_awareness), IAmAGhostExclaim(false) {
    CDefPointer<const CCreatureDef> pdef;
    creature.GetPBaseDef()->GetSubDef(&pdef);
    if (pdef->AGhostIsWhatIBe)
        IAmAGhostExclaim = true;
}
#endif
#ifdef FABLE_RETAIL_TARGETINGAI_FILTER_PREDICATE_PASS32
#include "engine/NCreatureAI.h"
inline bool CThingFilter_IsAICreatureAwareOfMoreGenerous::operator()(const CThingCreatureBase& test_thing) const {
    return NCreatureAI::IsAwareOfThingMoreGenerous(PCreature, &test_thing, false);
}
#ifdef FABLE_RETAIL_TARGETINGAI_FILTER_LINK_PASS33
inline
#endif
bool CThingFilter_IsValidAttackTargetForCreature::operator()(const CThingCreatureBase& test_thing) const {
    if ((!CheckAwareness || FilterAware(test_thing)) && FilterEnemy(test_thing) && FilterWilling(test_thing) &&
        FilterNot(test_thing) && FilterNotInList(test_thing) && FilterAbleToBeEngaged(test_thing)) {
        CDefPointer<const CCreatureDef> pdef;
        test_thing.GetPBaseDef()->GetSubDef(&pdef);
        if (IAmAGhostExclaim && !pdef->AGhostIsWhatIBe)
            return false;
        else if (!IAmAGhostExclaim && pdef->AGhostIsWhatIBe)
            return false;
        return true;
    }
    return false;
}
#endif
#endif
