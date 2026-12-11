// Leaf: ?Init@CQ_NewOakValeIntroScript@NScript@@UAEXXZ
// Flags: /Gr
// Inline-budget: use the landed 00433530 uninitialized-copy expansion for all 42 vector growth paths.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;                            // 0x0143E8F8
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }

void NScript::CQ_NewOakValeIntroScript::Init()
{
    VictimShake = false;
    DadFound = false;
    AttackOver = false;
    DadFinishedIntro = false;
    BullySubdued = false;
    BullyRanOff = false;
    GivenHeroTeddy = false;
    HeroAttackedVictim = false;
    GoodDeedsPerformed = 0;
    BadDeedsPerformed = 0;
    GuardsDealtWithBadDeeds = 0;
    HeroDiscoveredInfidelity = false;
    BarrelManLeftHeroInCharge = false;
    BarrelManSpokenToHeroOnReturn = false;
    InstructionGiven_Barrels = false;
    ReceiveKiss = false;
    ReceiveHug = false;
    BarrelBrokenPersistent = false;
    TalkIntermittentTimer = 0;
    GUIBullyHealthCounter = -999;
    TeddyRuined = false;
    GuardsSpokenOnce = false;
    TalkingToWoman = false;
    GivenSweets = false;
    GivenTheresaChocs = false;
    VictimComplainsAboutLosingTeddy = false;
    if (false) {} else for (int i = 0; i < 5; ++i)
        WhichBadDeedsPerformed[i] = false;

    VillagerSpeechFemaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_10");
    VillagerSpeechFemaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_20");
    VillagerSpeechFemaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_30");
    VillagerSpeechFemaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_40");
    VillagerSpeechFemaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_50");
    VillagerSpeechFemaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_FEMALE_60");

    VillagerSpeechMaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_10");
    VillagerSpeechMaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_20");
    VillagerSpeechMaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_30");
    VillagerSpeechMaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_40");
    VillagerSpeechMaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_50");
    VillagerSpeechMaleBad.push_back("TEXT_QST_048_VILLAGER_DONE_BAD_DEEDS_MALE_60");

    VillagerSpeechFemaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_10");
    VillagerSpeechFemaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_20");
    VillagerSpeechFemaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_30");
    VillagerSpeechFemaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_FEMALE_40");

    VillagerSpeechMaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_10");
    VillagerSpeechMaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_20");
    VillagerSpeechMaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_30");
    VillagerSpeechMaleBoth.push_back("TEXT_QST_048_VILLAGER_DONE_BOTH_DEEDS_MALE_40");

    VillagerSpeechFemaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_10");
    VillagerSpeechFemaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_20");
    VillagerSpeechFemaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_30");
    VillagerSpeechFemaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_40");
    VillagerSpeechFemaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_50");
    VillagerSpeechFemaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_FEMALE_60");

    VillagerSpeechMaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_10");
    VillagerSpeechMaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_20");
    VillagerSpeechMaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_30");
    VillagerSpeechMaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_40");
    VillagerSpeechMaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_50");
    VillagerSpeechMaleGood.push_back("TEXT_QST_048_VILLAGER_DONE_GOOD_DEEDS_MALE_60");

    VillagerSpeechFemaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_10");
    VillagerSpeechFemaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_20");
    VillagerSpeechFemaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_30");
    VillagerSpeechFemaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_40");
    VillagerSpeechFemaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_FEMALE_50");

    VillagerSpeechMaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_10");
    VillagerSpeechMaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_20");
    VillagerSpeechMaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_30");
    VillagerSpeechMaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_40");
    VillagerSpeechMaleNeither.push_back("TEXT_QST_048_VILLAGER_DONE_NO_DEEDS_MALE_50");
}
