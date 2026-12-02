#pragma optimize("",off)
// COpinionReactionManager::GetOpinions, Fable.exe 00700AE0 through 00701009.
// Leaf: ?GetOpinions@COpinionReactionManager@@ABEXPBVCTCCreatureOpinionOfHero@@AAVCOpinionSet@@PBVCTCOpinionSource@@@Z
// Flags: none
// Pick-any copy (wfm4 OPIN): the two local opinion sets call the header's inline COpinionSet() out of line (retail `call 0x004538EB`).
//   FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY (engine/CTCCreatureOpinionOfHero.h) compiles that COMDAT as the owner row 0x004538EB's
//   size-optimised TU does, so this object's copy is the owner's 33-byte body; the row's own code is unchanged by it. No optimize
//   pragma in this row (nf189).
#define FABLE_RETAIL_GET_OPINIONS_PASS30
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_HEROSTATS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_FORCEINLINE
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_GREET
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONSET_CTOR_INDEX
#define FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY
#define FABLE_RETAIL_COPINIONSET_SUBSCRIPT_CONST
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#include "fable_string.h"
#include "engine/EOpinion.h"
#include "engine/GFLimit.h"
#include "engine/CThing.h"
#include "engine/COpinionPersonalityDef.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

void COpinionReactionManager::GetOpinions(const CTCCreatureOpinionOfHero* ptc_opinion_of_hero,
                                         COpinionSet& ret, const CTCOpinionSource* ptc_source) const
{
    if (!ptc_source) {
        if (ptc_opinion_of_hero) {
            for (EOpinion c1 = OPINION_MORALITY; c1 < OPINION_LAST; ++c1) {
                ret[c1] = GFLimitReturn(ptc_opinion_of_hero->TransformOpinionFromHeroStats(c1, GetHeroStatsInOpinionFormat(c1)) +
                                        ptc_opinion_of_hero->GetRelativeOpinion(c1, false), -1.0f, 1.0f);
            }
            const CTCVillage* ptc_village = 0;
            const CTCVillageMember* ptc_villager;
            if (ptc_opinion_of_hero->GetParentThing().PeekTC(&ptc_villager) && ptc_villager->GetPVillage()) {
                ptc_village = ptc_villager->GetPVillage();
            } else {
                ptc_opinion_of_hero->GetParentThing().PeekTC(&ptc_village);
            }
            if (ptc_village && ptc_village->IsHeroEnemyBecauseOfCrime()) {
                ret[OPINION_MORALITY] = GFLimitReturn<float>(ret[OPINION_MORALITY] - 1.5f, -1.0f, 1.0f);
            }
            if (ptc_opinion_of_hero->GetParentThing().PeekTC(&ptc_villager)) {
                if (ptc_village) {
                    const CTCCreatureOpinionOfHero* ptc_village_opinion;
                    if (ptc_village->GetParentThing().PeekTC(&ptc_village_opinion)) {
                        COpinionSet village_opinions;
                        for (EOpinion c1 = OPINION_MORALITY; c1 < OPINION_LAST; ++c1) {
                            village_opinions[c1] = GFLimitReturn(ptc_village_opinion->TransformOpinionFromHeroStats(c1, GetHeroStatsInOpinionFormat(c1)) +
                                                                ptc_village_opinion->GetRelativeOpinion(c1, false), -1.0f, 1.0f);
                        }
                        CDefPointer<const COpinionPersonalityDef> ppersonality = ptc_opinion_of_hero->PeekPPersonalityDef();
                        if (ppersonality.Get()) {
                            for (long c1 = 0; c1 < OPINION_LAST; ++c1) {
                                ret[c1] = GetCombinedOpinion(ret[c1], village_opinions[c1], ppersonality->PersonalityTraits[c1].VillageOpinionScaling);
                            }
                        } else {
                            for (long c1 = 0; c1 < OPINION_LAST; ++c1) {
                                ret[c1] = GetCombinedOpinion(ret[c1], village_opinions[c1], 1.0f);
                            }
                        }
                    }
                }
            }
        } else {
            for (EOpinion c1 = OPINION_MORALITY; c1 < OPINION_LAST; ++c1) {
                ret[c1] = GFLimitReturn(GetHeroStatsInOpinionFormat(c1), -1.0f, 1.0f);
            }
        }
    } else {
        ret = ptc_source->PeekOpinionProduced();
        if (ptc_opinion_of_hero) {
            if (!ptc_source->PeekBypassesPersonality()) {
                for (long c1 = 0; c1 < OPINION_LAST; ++c1) {
                    ret[c1] = GFLimitReturn(ptc_opinion_of_hero->TransformForcedOpinion((EOpinion)c1, ret[c1]), -1.0f, 1.0f);
                }
            }
            if (ptc_source->PeekRelativeEffect() && ptc_source->GetParentThing().HasTC(TCI_HERO_OPINION_DEED_LOG)) {
                COpinionSet actual_opinions;
                GetOpinions(ptc_opinion_of_hero, actual_opinions, 0);
                for (unsigned long c1 = 0; c1 < OPINION_LAST; ++c1) {
                    ret[c1] = GFLimitReturn(actual_opinions[c1] + ret[c1], -1.0f, 1.0f);
                }
            }
        }
    }
}