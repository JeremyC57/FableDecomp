// COpinionReactionManager::GetThingOpinionOfPlayer, Fable.exe 0x00701750.
// Leaf: ?GetThingOpinionOfPlayer@COpinionReactionManager@@QBEMABVCThing@@W4EOpinion@@@Z
// Flags: /Gr
// Shared engine headers. GetOpinions is the body of its home row 0x00700AE0, written out here as a strong definition, as this row had one. It and vector<float>::operator=
//   0x0045EF2D must be visible: the compiler then knows that the set's address is not kept, and holds `opinions` in registers as retail does
//   (both only declared: 254 bytes for retail's 227).
// /Gr: __uninitialized_copy<const float*, float*> 0x0045EFE5, called by vector<float>::operator=, is __fastcall.
// Inline-budget: inline_depth(0) at the two local sets of GetOpinions -- retail calls COpinionSet() 0x004538EB there and expands it in
//   GetThingOpinionOfPlayer (0x0070178D); without the pragmas the GetOpinions copy is 1386 bytes, not retail's.
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_HEROSTATS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_FORCEINLINE
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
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
#define FABLE_RETAIL_COPINIONSET_CTOR_EXPANDED   // GetThingOpinionOfPlayer expands the constructor
#define FABLE_RETAIL_COPINIONSET_SUBSCRIPT_CONST
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_BASE_FLOAT_SIZE_BODY
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_CAMERA_ROOT_ASSIGN_PASS33
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22   // _M_allocate_and_copy is protected, as in STLport and in the names of its homes
#include "stlport/fable_containers.h"
// vector<float>(n, value, a) 0x004516E7 is a size body with a call of fill_n 0x0043E060.
// The two dispatch helpers are specialized here, in the size mode: with the templates of the header (speed code) the constructor is 40 bytes, not its home's.
namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline float* __uninitialized_fill_n(float* first, unsigned int n, const float& x, const __true_type&)
{
    return std::fill_n(first, n, x);
}
template<> inline float* uninitialized_fill_n(float* first, unsigned int n, const float& x)
{
    return __uninitialized_fill_n(first, n, x, __true_type());
}
template<> inline vector<float>::vector(size_type n, const float& value, const allocator<float>& a)   // 0x004516E7
    : _Vector_base<float, allocator<float> >(n, a)
{
    this->_M_finish = uninitialized_fill_n(this->_M_start, n, value);
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
#define FABLE_RETAIL_GET_OPINIONS_PASS30
#include "fable_string.h"
#include "engine/EOpinion.h"
#include "engine/GFLimit.h"
#include "engine/CThing.h"
#include "engine/COpinionPersonalityDef.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CTCOpinionSource.h"
enum EOpinionAttitudeType;
class CThingPlayerCreature;
#include "engine/COpinionReactionManager.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"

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
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        COpinionSet village_opinions;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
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
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                COpinionSet actual_opinions;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                GetOpinions(ptc_opinion_of_hero, actual_opinions, 0);
                for (unsigned long c1 = 0; c1 < OPINION_LAST; ++c1) {
                    ret[c1] = GFLimitReturn(actual_opinions[c1] + ret[c1], -1.0f, 1.0f);
                }
            }
        }
    }
}

float COpinionReactionManager::GetThingOpinionOfPlayer(const CThing& thing, EOpinion opinion) const
{
    const CTCCreatureOpinionOfHero* ptc_opinion_of_hero = 0;
    thing.PeekTC(&ptc_opinion_of_hero);
    COpinionSet opinions;
    const CThingPlayerCreature* hero = World->PeekMyPlayer()->PeekPControlledCreature();
    const CTCOpinionSource* ptc_source = 0;
    if (hero)
        hero->PeekTC(&ptc_source);
    GetOpinions(ptc_opinion_of_hero, opinions, ptc_source);
    return opinions[opinion];
}
