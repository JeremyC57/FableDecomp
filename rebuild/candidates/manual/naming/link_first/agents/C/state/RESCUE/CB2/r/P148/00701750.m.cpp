// 00701750 COpinionReactionManager::GetThingOpinionOfPlayer
// Leaf: ?GetThingOpinionOfPlayer@COpinionReactionManager@@QBEMABVCThing@@W4EOpinion@@@Z
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Flags:
#include "fable_compiler.h"
#include <stddef.h>
extern "C" void*__cdecl malloc(size_t);extern "C" void __cdecl free(void*);
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
#define CThing CThingFields
#include "engine/_quarantine/CThing.h"
#undef CThing
#define CWorld CWorldFields
#include "engine/CWorld.h"
#undef CWorld
#define CPlayer CPlayerFields
#include "engine/CPlayer.h"
#undef CPlayer
#include "engine/CArray.h"
class COpinionSet{protected:CArray<float>OpinionValues;public:float&operator[](long n){return const_cast<float&>(OpinionValues[n]);}COpinionSet():OpinionValues(5){}float operator[](long n)const{return OpinionValues[n];}};
enum EOpinion{};enum ETCInterfaceType{};class CTCBase;
#include "engine/CVectorMap.h"
// Layout: shared flattened CThing fields; the original const PeekTC template reads native bitset20 and map44.
class CThing:public CThingFields{public:template<class T>FABLE_FORCEINLINE bool PeekTC(T**out)const{ETCInterfaceType type=T::StatGetInterfaceType();if(reinterpret_cast<const unsigned long*>(UsingComponents)[type>>5]&(1UL<<(type&31))){ETCInterfaceType key=type;const CVectorMap<ETCInterfaceType,CTCBase*>&map=reinterpret_cast<const CVectorMap<ETCInterfaceType,CTCBase*>&>(Components);const std::pair<ETCInterfaceType,CTCBase*>*i=map.LowerBound(key);if(i==map.end()||type<i->first)i=map.end();*out=reinterpret_cast<T*>(i->second);return true;}return false;}};
class CThingPlayerCreature;
class CPlayer:public CPlayerFields{public:const CThingPlayerCreature*PeekPControlledCreature()const;};
class CWorld:public CWorldFields{public:const CPlayer*PeekMyPlayer()const;};
#define CTCCreatureOpinionOfHero CTCCreatureOpinionOfHeroFields
#include "engine/CTCCreatureOpinionOfHero.h"
#undef CTCCreatureOpinionOfHero
class CTCCreatureOpinionOfHero:public CTCCreatureOpinionOfHeroFields{public:static ETCInterfaceType __fastcall StatGetInterfaceType(){return (ETCInterfaceType)0x4f;}};
class CTCOpinionSource{public:static ETCInterfaceType __fastcall StatGetInterfaceType(){return (ETCInterfaceType)0x50;}const COpinionSet&PeekOpinionProduced()const;};class COpinionReactionManagerDef;
// Layout: original nonpolymorphic manager PDef0 World4; no dedicated header supplied.
class COpinionReactionManager{private:CDefPointer<const COpinionReactionManagerDef>PDef;const CWorld&World;public:float GetThingOpinionOfPlayer(const CThing&,EOpinion)const;private:void GetOpinions(const CTCCreatureOpinionOfHero*,COpinionSet&,const CTCOpinionSource*)const;};
// Visibility-only stand-in: read both pointee inputs and the entire five-element IN/OUT set; never retain its address.
#pragma auto_inline(off)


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
#pragma auto_inline(on)
float COpinionReactionManager::GetThingOpinionOfPlayer(const CThing&thing,EOpinion opinion)const{
 const CTCCreatureOpinionOfHero*opinionOfHero=0;thing.PeekTC(&opinionOfHero);
 COpinionSet opinions;
 const CThingPlayerCreature*hero=World.PeekMyPlayer()->PeekPControlledCreature();const CTCOpinionSource*source=0;
 if(hero)reinterpret_cast<const CThing*>(hero)->PeekTC(&source);
 GetOpinions(opinionOfHero,opinions,source);return opinions[opinion];
}