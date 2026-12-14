#ifndef FABLE_TEST_OPINION_SELECTION_MODEL
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
// COpinionReactionManager::GetAttitudeOrReactionType chooses the strongest eligible reaction or attitude.
// Leaf: ?GetAttitudeOrReactionType@COpinionReactionManager@@ABE?AW4EOpinionReactionType@@ABVCThing@@_NPB_NPBVCTCOpinionSource@@@Z
#define FABLE_RETAIL_OPINION_SELECTION_PASS30
#define FABLE_RETAIL_OPINION_SET_EXTERNAL_CTOR_PASS30
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_OPINION_SELECTION_INLINE_ATTITUDE_PASS30
#define FABLE_RETAIL_CTCOPINIONSOURCE_AWARENESS_PEEKS
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CWORLD_GETFACTIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/EOpinionAttitudeType.h"
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_GREET
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/EOpinionReactionType.h"
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_THING_TYPE_IDS
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CTCOpinionSource.h"
#include "engine/CTCWife.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#include "engine/COpinionReactionManagerDef.h"
#include "engine/CReactionMatch.h"
#include "engine/COpinionReactionManager.h"

#include "engine/CTCEnemy.h"
#include "engine/CFactionManager.h"
#include "engine/CDefString.h"
#include "engine/CThingManager.h"
#include "fable_assert.h"

#endif

EOpinionReactionType COpinionReactionManager::GetAttitudeOrReactionType(const CThing& thing, bool getting_an_attitude,
        const bool* reaction_flags, const CTCOpinionSource* ptc_source) const
{
    if (reaction_flags) {
        for (long react_type = 0; react_type < OPINION_REACTION_TYPE_LAST; ++react_type) {
            if (react_type < OPINION_ATTITUDE_TYPE_LAST) {
                if (!getting_an_attitude && reaction_flags[react_type]) FABLE_RETAIL_ASSERT(false);
            } else if (getting_an_attitude && reaction_flags[react_type]) {
                FABLE_RETAIL_ASSERT(false);
            }
        }
    }
    const CThingAICreature* pcreature = 0;
    if (thing.GetType() == THING_TYPE_AI_CREATURE)
        pcreature = GFDebugPDynamicCast(&thing, (const CThingAICreature*)0);
    if (ptc_source && ptc_source->PeekRestrictToFactionAndAllies().Get()) {
        const CTCEnemy* ptc_enemy;
        if (!thing.PeekTC(&ptc_enemy)) return OPINION_REACTION_TYPE_NONE;
        const CFaction* pfaction = CMainGameComponent::Get()->GetWorld().GetFactionManager()
            .GetPFaction(ptc_source->PeekRestrictToFactionAndAllies()->GetInstantiationName());
        if (ptc_source->PeekRestrictToFactionIsReversed()) {
            if (ptc_enemy->IsAlliedWithFaction(pfaction)) return OPINION_REACTION_TYPE_NONE;
        } else if (!ptc_enemy->IsAlliedWithFaction(pfaction)) return OPINION_REACTION_TYPE_NONE;
    }
    EOpinionReactionType ret = OPINION_REACTION_TYPE_NONE;
    const CTCCreatureOpinionOfHero* ptc_opinion;
    if (thing.PeekTC(&ptc_opinion) &&
        (getting_an_attitude || !(FurtherReactionsBlocked || CWorld::GetFrame() < ReactionReenableFrame))) {
        if (getting_an_attitude && !ptc_source && ptc_opinion->GetForcedAttitude() != OPINION_ATTITUDE_TYPE_LAST)
            return (EOpinionReactionType)ptc_opinion->GetForcedAttitude();
        COpinionSet creature_opinions;
        bool react_nonstop = false;
        EOpinionAttitudeType attitude = !getting_an_attitude ? GetAttitudeType(thing, ptc_source) : OPINION_ATTITUDE_TYPE_NONE;
        GetOpinions(ptc_opinion, creature_opinions, ptc_source);
        for (unsigned long c1 = 0; c1 < OPINION_REACTION_TYPE_LAST; ++c1) {
            if (c1 < OPINION_ATTITUDE_TYPE_LAST)
                ReactionFlagsTemp[c1] = getting_an_attitude ? ptc_opinion->IsAttitudeEnabled((EOpinionAttitudeType)c1) : false;
            else
                ReactionFlagsTemp[c1] = !getting_an_attitude ? ptc_opinion->IsReactionEnabled((EOpinionReactionType)c1) : false;
            if (reaction_flags)
                ReactionFlagsTemp[c1] = ReactionFlagsTemp[c1] && reaction_flags[c1];
        }
        long frames_since_reacted = CWorld::GetFrame() - ptc_opinion->GetLastOpinionReactionFrame();
        for (unsigned long c1 = 0; c1 < OPINION_REACTION_TYPE_LAST; ++c1)
            if (frames_since_reacted < PreReactionDelaySeconds[c1]) ReactionFlagsTemp[c1] = false;
        if (ptc_source && !getting_an_attitude) {
            react_nonstop = ptc_source->IsReactNonstop();
            const bool* source_reaction_flags = ptc_source->PeekReactionFlags();
            for (unsigned long c1 = 0; c1 < OPINION_REACTION_TYPE_LAST; ++c1)
                ReactionFlagsTemp[c1] = ReactionFlagsTemp[c1] && source_reaction_flags[c1];
        }
        float values[OPINION_REACTION_TYPE_LAST];
        for (unsigned long c1 = 0; c1 < OPINION_REACTION_TYPE_LAST; ++c1) values[c1] = 0.0f;
        const CThing* pthing_reacting_to = ptc_source ? &ptc_source->GetParentThing()
            : CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
        for (std::list<CReactionMatch*>::const_iterator it = PDef->Matches.begin(), end_it = PDef->Matches.end(); it != end_it; ++it) {
            if (ReactionFlagsTemp[(*it)->ReactionType]) {
                CReactionMatch* reaction_match = *it;
                float t_val = 0.0f;
                const CTCWife* ptc_wife;
                if (!(reaction_match->ReactionType == OPINION_REACTION_TYPE_ATTITUDE_ATTRACTED ||
                      reaction_match->ReactionType == OPINION_REACTION_TYPE_ATTITUDE_LOVE) ||
                    (thing.PeekTC(&ptc_wife) && ptc_wife->IsCourtableAndNotBlockingIt()))
                    t_val = reaction_match->Match(creature_opinions);
                if (values[reaction_match->ReactionType] < t_val || (values[reaction_match->ReactionType] == 0.0f && getting_an_attitude))
                    values[reaction_match->ReactionType] = t_val;
            }
        }
        for (unsigned long c2 = 0; c2 < OPINION_REACTION_TYPE_LAST; ++c2) {
            if (ReactionFlagsTemp[c2]) {
                CReactionFrequencyTraits* pfreq_trait = react_nonstop ? PDef->FrequencyTraitsHigh[c2] : PDef->FrequencyTraits[c2];
                if (pfreq_trait) values[c2] *= pfreq_trait->CalculateWeight(pcreature);
            }
        }
        const float THRESHOLD = 0.01f;
        float best_val = 0.0f;
        bool first_best = true;
        for (unsigned long c3 = 0; c3 < OPINION_REACTION_TYPE_LAST; ++c3) {
            if (ReactionFlagsTemp[c3] &&
                (c3 < OPINION_ATTITUDE_TYPE_LAST || AttitudeCondition[c3] == OPINION_ATTITUDE_TYPE_LAST || AttitudeCondition[c3] == attitude) &&
                (first_best || values[c3] > best_val) && (getting_an_attitude || values[c3] > THRESHOLD)) {
                const CTCWife* ptc_wife;
                if (!(c3 == OPINION_REACTION_TYPE_ATTITUDE_ATTRACTED || c3 == OPINION_REACTION_TYPE_ATTITUDE_LOVE) ||
                    (thing.PeekTC(&ptc_wife) && ptc_wife->IsCourtableAndNotBlockingIt())) {
                    first_best = false;
                    best_val = values[c3];
                    ret = (EOpinionReactionType)c3;
                }
            }
        }
        const CTCWife* ptc_wife;
        FABLE_RETAIL_ASSERT(!getting_an_attitude || !thing.PeekTC(&ptc_wife) || !ptc_wife->IsMarriedToThePlayer() || ret >= OPINION_ATTITUDE_TYPE_WIFE_FIRST);
    }
    return ret;
}
