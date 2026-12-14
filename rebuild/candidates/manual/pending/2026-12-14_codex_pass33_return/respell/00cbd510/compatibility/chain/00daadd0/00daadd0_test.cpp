#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
// Exercise the production virtual slot and the real eight vector members.
// String fixtures borrow immutable literals. No string outlives its source.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#ifdef FABLE_TEST_WITH_GROWTH
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#endif
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_NewOakValeIntroScript.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using NScript::CQ_NewOakValeIntroScript;
typedef CQ_NewOakValeIntroScript Quest;
static long liveStrings, nextIndex, freed, timerIndexSet, timerValueSet, assignments;
static long __fastcall registerTimer(void*, void*) { return nextIndex++; }
static void __fastcall deregisterTimer(void*, void*, long index)
{
    if (index != nextIndex - 1 - freed) abort();
    ++freed;
}
static void __fastcall setTimer(void*, void*, long index, long value)
{
    ++assignments;
    timerIndexSet = index;
    timerValueSet = value;
}
CGameScriptInterfaceBase* pDSTGame;
inline CCharString::CCharString(const char* p, long len)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(p)))
{
    if (!p || len != -1) abort();
    ++liveStrings;
}
inline CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) { ++liveStrings; }
inline CCharString::~CCharString() { --liveStrings; }
inline bool CCharString::operator!=(const char* value) const
{
    return strcmp(reinterpret_cast<const char*>(PStringData), value) != 0;
}

inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
static unsigned releases;
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++releases; }
inline CScriptBase::CScriptBase() {}

static int otherCalls;
inline void Quest::RegisterMain() { ++otherCalls; }
inline void Quest::Main() { ++otherCalls; }
#ifndef FABLE_TEST_WITH_PERSIST
inline void Quest::OnPersist(CPersistContext&) { ++otherCalls; }
#else
#include "engine/CPersistContext.h"
template<> inline void CPersistContext::Transfer<bool>(const char* key, bool& value, const bool& initial)
{
    if (strcmp(key,"AttackOver") || initial) abort();
    ++otherCalls;
    value = true;
}
#endif

static int fail(int line) { printf("00daadd0_TEST FAIL (line %d)\n", line); return 1; }
static int exercise(unsigned capacity)
{
    nextIndex = 7; freed = assignments = 0;
    timerIndexSet = timerValueSet = -1;
    Quest* instance = new Quest(0, *pDSTGame);
    Quest& q = *instance;
    std::vector<CCharString>* lists[] = {
        &q.VillagerSpeechFemaleBad, &q.VillagerSpeechMaleBad,
        &q.VillagerSpeechFemaleBoth, &q.VillagerSpeechMaleBoth,
        &q.VillagerSpeechFemaleGood, &q.VillagerSpeechMaleGood,
        &q.VillagerSpeechFemaleNeither, &q.VillagerSpeechMaleNeither
    };
    for (int k=0; k<8; ++k) lists[k]->reserve(capacity);
    q.Quest::RegisterMain();
    q.Quest::Main();
#ifdef FABLE_TEST_WITH_PERSIST
    unsigned context[64] = {0};
    CPersistContext& c = *reinterpret_cast<CPersistContext*>(context);
    bool tmp=false;
    c.Transfer("AttackOver",tmp,false);
    --otherCalls;
    q.AttackOver=false;
    q.OnPersist(c);
    if (!q.AttackOver) return fail(__LINE__);
#else
    q.Quest::OnPersist(*reinterpret_cast<CPersistContext*>(&capacity));
#endif
    if (otherCalls!=3) return fail(__LINE__);
    otherCalls=0;
    q.lastVillagerSpeechIdx = 31;
    q.StopTimeIndex = 61;
    q.VictimShake = true;
    q.DadFound = true;
    q.AttackOver = true;
    q.DadFinishedIntro = true;
    q.BullySubdued = true;
    q.BullyRanOff = true;
    q.GivenHeroTeddy = true;
    q.HeroAttackedVictim = true;
    q.GoodDeedsPerformed = 12345;
    q.BadDeedsPerformed = 12345;
    q.GuardsDealtWithBadDeeds = 12345;
    q.HeroDiscoveredInfidelity = true;
    q.BarrelManLeftHeroInCharge = true;
    q.BarrelManSpokenToHeroOnReturn = true;
    q.InstructionGiven_Barrels = true;
    q.ReceiveKiss = true;
    q.ReceiveHug = true;
    q.BarrelBrokenPersistent = true;
    q.GUIBullyHealthCounter = 12345;
    q.TeddyRuined = true;
    q.GuardsSpokenOnce = true;
    q.TalkingToWoman = true;
    q.GivenSweets = true;
    q.GivenTheresaChocs = true;
    q.VictimComplainsAboutLosingTeddy = true;
    for (int i = 0; i < 5; ++i) q.WhichBadDeedsPerformed[i] = true;
    q.VillagerSpeechMaleGood.push_back("OLD");
    q.Init();
    if (q.VictimShake != false) return fail(__LINE__);
    if (q.DadFound != false) return fail(__LINE__);
    if (q.AttackOver != false) return fail(__LINE__);
    if (q.DadFinishedIntro != false) return fail(__LINE__);
    if (q.BullySubdued != false) return fail(__LINE__);
    if (q.BullyRanOff != false) return fail(__LINE__);
    if (q.GivenHeroTeddy != false) return fail(__LINE__);
    if (q.HeroAttackedVictim != false) return fail(__LINE__);
    if (q.GoodDeedsPerformed != 0) return fail(__LINE__);
    if (q.BadDeedsPerformed != 0) return fail(__LINE__);
    if (q.GuardsDealtWithBadDeeds != 0) return fail(__LINE__);
    if (q.HeroDiscoveredInfidelity != false) return fail(__LINE__);
    if (q.BarrelManLeftHeroInCharge != false) return fail(__LINE__);
    if (q.BarrelManSpokenToHeroOnReturn != false) return fail(__LINE__);
    if (q.InstructionGiven_Barrels != false) return fail(__LINE__);
    if (q.ReceiveKiss != false) return fail(__LINE__);
    if (q.ReceiveHug != false) return fail(__LINE__);
    if (q.BarrelBrokenPersistent != false) return fail(__LINE__);
    if (timerIndexSet != 7 || timerValueSet != 0) return fail(__LINE__);
    if (q.GUIBullyHealthCounter != -999) return fail(__LINE__);
    if (q.TeddyRuined != false) return fail(__LINE__);
    if (q.GuardsSpokenOnce != false) return fail(__LINE__);
    if (q.TalkingToWoman != false) return fail(__LINE__);
    if (q.GivenSweets != false) return fail(__LINE__);
    if (q.GivenTheresaChocs != false) return fail(__LINE__);
    if (q.VictimComplainsAboutLosingTeddy != false) return fail(__LINE__);
    for (int i = 0; i < 5; ++i) if (q.WhichBadDeedsPerformed[i]) return fail(__LINE__);
    if (q.VillagerSpeechFemaleBad.size() != 6) return fail(__LINE__);
    if (q.VillagerSpeechFemaleBad[0] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_10") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBad[1] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_20") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBad[2] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_30") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBad[3] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_40") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBad[4] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_50") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBad[5] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_60") return fail(__LINE__);
    if (q.VillagerSpeechMaleBad.size() != 6) return fail(__LINE__);
    if (q.VillagerSpeechMaleBad[0] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_10") return fail(__LINE__);
    if (q.VillagerSpeechMaleBad[1] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_20") return fail(__LINE__);
    if (q.VillagerSpeechMaleBad[2] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_30") return fail(__LINE__);
    if (q.VillagerSpeechMaleBad[3] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_40") return fail(__LINE__);
    if (q.VillagerSpeechMaleBad[4] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_50") return fail(__LINE__);
    if (q.VillagerSpeechMaleBad[5] != "TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_60") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBoth.size() != 4) return fail(__LINE__);
    if (q.VillagerSpeechFemaleBoth[0] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_10") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBoth[1] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_20") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBoth[2] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_30") return fail(__LINE__);
    if (q.VillagerSpeechFemaleBoth[3] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_40") return fail(__LINE__);
    if (q.VillagerSpeechMaleBoth.size() != 4) return fail(__LINE__);
    if (q.VillagerSpeechMaleBoth[0] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_10") return fail(__LINE__);
    if (q.VillagerSpeechMaleBoth[1] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_20") return fail(__LINE__);
    if (q.VillagerSpeechMaleBoth[2] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_30") return fail(__LINE__);
    if (q.VillagerSpeechMaleBoth[3] != "TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_40") return fail(__LINE__);
    if (q.VillagerSpeechFemaleGood.size() != 6) return fail(__LINE__);
    if (q.VillagerSpeechFemaleGood[0] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_10") return fail(__LINE__);
    if (q.VillagerSpeechFemaleGood[1] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_20") return fail(__LINE__);
    if (q.VillagerSpeechFemaleGood[2] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_30") return fail(__LINE__);
    if (q.VillagerSpeechFemaleGood[3] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_40") return fail(__LINE__);
    if (q.VillagerSpeechFemaleGood[4] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_50") return fail(__LINE__);
    if (q.VillagerSpeechFemaleGood[5] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_60") return fail(__LINE__);
    if (q.VillagerSpeechMaleGood.size() != 7) return fail(__LINE__);
    if (q.VillagerSpeechMaleGood[1] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_10") return fail(__LINE__);
    if (q.VillagerSpeechMaleGood[2] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_20") return fail(__LINE__);
    if (q.VillagerSpeechMaleGood[3] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_30") return fail(__LINE__);
    if (q.VillagerSpeechMaleGood[4] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_40") return fail(__LINE__);
    if (q.VillagerSpeechMaleGood[5] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_50") return fail(__LINE__);
    if (q.VillagerSpeechMaleGood[6] != "TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_60") return fail(__LINE__);
    if (q.VillagerSpeechFemaleNeither.size() != 5) return fail(__LINE__);
    if (q.VillagerSpeechFemaleNeither[0] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_10") return fail(__LINE__);
    if (q.VillagerSpeechFemaleNeither[1] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_20") return fail(__LINE__);
    if (q.VillagerSpeechFemaleNeither[2] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_30") return fail(__LINE__);
    if (q.VillagerSpeechFemaleNeither[3] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_40") return fail(__LINE__);
    if (q.VillagerSpeechFemaleNeither[4] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_50") return fail(__LINE__);
    if (q.VillagerSpeechMaleNeither.size() != 5) return fail(__LINE__);
    if (q.VillagerSpeechMaleNeither[0] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_10") return fail(__LINE__);
    if (q.VillagerSpeechMaleNeither[1] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_20") return fail(__LINE__);
    if (q.VillagerSpeechMaleNeither[2] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_30") return fail(__LINE__);
    if (q.VillagerSpeechMaleNeither[3] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_40") return fail(__LINE__);
    if (q.VillagerSpeechMaleNeither[4] != "TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_50") return fail(__LINE__);
    if (q.VillagerSpeechMaleGood[0] != "OLD") return fail(__LINE__);
    if (otherCalls || assignments!=1 || q.lastVillagerSpeechIdx!=31 || q.StopTimeIndex!=61 || liveStrings!=43)
        return fail(__LINE__);
    delete instance;
    if (liveStrings || nextIndex!=9 || freed!=2) return fail(__LINE__);
    return 0;
}
int main()
{
    void* table[90] = {0};
    table[87] = (void*)registerTimer;
    table[88] = (void*)deregisterTimer;
    table[89] = (void*)setTimer;
    void** dispatch = table;
    pDSTGame = reinterpret_cast<CGameScriptInterfaceBase*>(&dispatch);
    CScriptBase base;
    for (unsigned n=0; n<=8; ++n) if (exercise(n)) return 1;
    if (releases!=9) return 17;
    printf("00daadd0_TEST PASS 9 capacities, 378 appends\n");
    return 0;
}
