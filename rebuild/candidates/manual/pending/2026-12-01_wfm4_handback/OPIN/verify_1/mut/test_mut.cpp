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
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_REACTIONMATCHSTRENGTH
#include "engine/EOpinionReactionType.h"
#include "engine/COpinionReactionManager.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

namespace std {
template<> vector<float>& vector<float>::operator=(const vector<float>& src)
{
    if (this != &src) {
        const size_type count = src.size();
        if (count > size_type(_M_end_of_storage._M_data - _M_start)) {
            float* replacement = static_cast<float*>(malloc(sizeof(float)*count));
            free(_M_start);
            _M_start = replacement;
            _M_end_of_storage._M_data = replacement + count;
        }
        for (size_type i = 0; i < count; ++i) _M_start[i] = src[i];
        _M_finish = _M_start + count;
    }
    return *this;
}
}

namespace {
union Storage { double alignment; unsigned char bytes[0x810]; };
Storage hero, villageHero, villager, village, person, villageThing, sourceThing, source, personality, manager;
struct ComponentEntry { ETCInterfaceType kind; CTCBase* component; };
ComponentEntry personEntries[3], villageEntries[2];
float values[5], villageValues[5], heroStats[5];
COpinionPersonalityTraits traits[5];
COpinionSet* returnSet;
const CTCCreatureOpinionOfHero* heroArg;
const CTCOpinionSource* sourceArg;
bool villageFromMember;
int cases, issues, heroCalls, transformCalls, forcedCalls, villageCalls, deletes;
template<class T> T& field(Storage& s,unsigned long off) { return *reinterpret_cast<T*>(s.bytes+off); }
void check(bool success,int line) { if (!success && ++issues < 10) printf("case %d line %d\n",cases,line); }
#define CHECK(test) check((test),__LINE__)
void add(Storage& thing,ComponentEntry* entries,int n,ETCInterfaceType k,Storage& component)
{
    entries[n].kind=k;
    entries[n].component=reinterpret_cast<CTCBase*>(component.bytes);
    field<unsigned long>(thing,0x20+4*(unsigned(k)/32))|=1ul<<(unsigned(k)%32);
    field<ComponentEntry*>(thing,0x44)=entries;
    field<ComponentEntry*>(thing,0x48)=entries+n+1;
    field<ComponentEntry*>(thing,0x4c)=entries+n+2;
}
float limit(float x,float cap) { return x < -cap ? -cap : x > cap ? cap : x; }
float transformed(const CTCCreatureOpinionOfHero* tc,int i,float x)
{
    return x + (tc==reinterpret_cast<const CTCCreatureOpinionOfHero*>(hero.bytes) ? 0.125f : -0.25f) * (i+1);
}
struct DeleteObserver { virtual ~DeleteObserver(){} virtual void Delete()const { ++deletes; } };
}
float COpinionReactionManager::GetHeroStatsInOpinionFormat(EOpinion op) const
{
    CHECK(reinterpret_cast<const void*>(this)==manager.bytes); ++heroCalls; return heroStats[op];
}
float CTCCreatureOpinionOfHero::TransformOpinionFromHeroStats(EOpinion op,float x) const
{
    CHECK(x==heroStats[op]); ++transformCalls; return transformed(this,op,x);
}
float CTCCreatureOpinionOfHero::TransformForcedOpinion(EOpinion op,float x) const
{
    CHECK(this==heroArg); ++forcedCalls; return x*0.5f + (op-2)*0.125f;
}
CTCVillage* CTCVillageMember::GetPVillage() const
{
    CHECK(reinterpret_cast<const void*>(this)==villager.bytes); ++villageCalls;
    return villageFromMember ? reinterpret_cast<CTCVillage*>(village.bytes) : 0;
}
float COpinionReactionManager::GetReactionMatchStrength(EOpinionReactionType,const CThingAICreature&) const
{
    GetOpinions(heroArg,*returnSet,sourceArg);
    return 0;
}
#ifndef FABLE_OPINIONS_LINK_PRODUCTION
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
                            for (long c1 = 0; c1 < OPINION_LAST - 1; ++c1) {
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

#endif

int __cdecl main()
{
    DeleteObserver observer;
    for (int flags=0; flags<2048; ++flags) {
        const bool haveHero=!!(flags&1), haveSource=!!(flags&2), member=!!(flags&4);
        const bool ownVillage=!!(flags&8), haveVillageOpinion=!!(flags&16), crime=!!(flags&32);
        const bool hasPersonality=!!(flags&64), bypass=!!(flags&128), relative=!!(flags&256);
        const bool hasDeedLog=!!(flags&512);
        villageFromMember=!!(flags&1024);
        memset(&person,0,sizeof(person)); memset(&villageThing,0,sizeof(villageThing)); memset(&sourceThing,0,sizeof(sourceThing));
        field<void*>(hero,4)=person.bytes; field<void*>(village,4)=villageThing.bytes; field<void*>(source,4)=sourceThing.bytes;
        field<void*>(hero,0x20)=hasPersonality ? personality.bytes : 0;
        field<float*>(hero,0x48)=values; field<float*>(villageHero,0x48)=villageValues;
        field<void**>(personality,0)=*reinterpret_cast<void***>(&observer);
        field<int>(personality,4)=flags&32 ? 0 : 3;
        field<COpinionPersonalityTraits*>(personality,0x3c)=traits;
        field<bool>(village,0x7c)=crime;
        field<bool>(source,0x1b)=bypass; field<bool>(source,0x1c)=relative;
        int next=0;
        if (ownVillage) add(person,personEntries,next++,TCI_VILLAGE,village);
        if (member) add(person,personEntries,next++,TCI_VILLAGE_MEMBER,villager);
        if (haveVillageOpinion) add(villageThing,villageEntries,0,TCI_CREATURE_OPINION_OF_HERO,villageHero);
        if (hasDeedLog) field<unsigned long>(sourceThing,0x28)=0x20000;
        COpinionSet out, supplied;
        returnSet=&out;
        field<COpinionSet*>(source,0x78)=&supplied;
        heroArg=haveHero ? reinterpret_cast<CTCCreatureOpinionOfHero*>(hero.bytes) : 0;
        sourceArg=haveSource ? reinterpret_cast<CTCOpinionSource*>(source.bytes) : 0;
        int i;
        for (i=0;i<5;++i) {
            values[i]=i==0 ? 1.75f : (i-2)*1.25f; villageValues[i]=(2-i)*1.5f;   // values[0] > 0, so the crime -1.5 shows
            heroStats[i]=(i-2)*0.625f; traits[i].VillageOpinionScaling=(i-1)*0.75f;
            supplied[i]=(3-i)*0.5f; out[i]=99;
        }
        heroCalls=transformCalls=forcedCalls=villageCalls=deletes=0;
        reinterpret_cast<COpinionReactionManager*>(manager.bytes)->GetReactionMatchStrength(
            (EOpinionReactionType)0,*reinterpret_cast<CThingAICreature*>(person.bytes));
        const bool calcActual=!haveSource || (haveHero && relative && hasDeedLog);
        const bool hasVillage=(member && villageFromMember) || ownVillage;
        const bool blend=haveHero && hasVillage && member && haveVillageOpinion;
        for (i=0;i<5;++i) {
            float actual=haveHero ? limit(transformed(heroArg,i,heroStats[i])+limit(values[i],2),1) : limit(heroStats[i],1);
            if (haveHero && hasVillage && crime && i==0) actual=limit(actual-1.5f,1);
            if (blend) {
                float v=limit(transformed(reinterpret_cast<CTCCreatureOpinionOfHero*>(villageHero.bytes),i,heroStats[i])+limit(villageValues[i],2),1);
                if (hasPersonality) v*=traits[i].VillageOpinionScaling;
                if (fabs(actual)<=fabs(v)) actual=v;
            }
            float expected=actual;
            if(haveSource) {
                expected=supplied[i];
                if (haveHero && !bypass) expected=limit(expected*0.5f+(i-2)*0.125f,1);
                if (calcActual) expected=limit(expected+actual,1);
            }
            CHECK(out[i]==expected); CHECK(supplied[i]==(3-i)*0.5f);
        }
        CHECK(heroCalls==(calcActual ? (blend ? 10 : 5) : 0));
        CHECK(transformCalls==(calcActual && haveHero ? (blend?10:5) : 0));
        CHECK(villageCalls==(calcActual && haveHero && member ? (villageFromMember?2:1) : 0));
        CHECK(forcedCalls==(haveSource && haveHero && !bypass ? 5 : 0));
        CHECK(deletes==(calcActual && blend && hasPersonality && crime ? 1 : 0));
        CHECK(field<int>(personality,4)==(crime ? 0 : 3));
        ++cases;
    }
    if (cases != 2048) ++issues;
    if (issues) { printf("00700ae0_TEST FAIL %d\n",issues); return 1; }
    puts("00700ae0_TEST PASS");
    return 0;
}
