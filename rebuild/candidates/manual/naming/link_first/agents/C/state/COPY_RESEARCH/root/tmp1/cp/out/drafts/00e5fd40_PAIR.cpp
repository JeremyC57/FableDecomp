// NScript::CV_BodyGuardScript::CBodyGuard::Main() -- a hireable henchman: keep the alive predicate, teleport to the hero when already hired; while for hire turn hostile for 20 s when hit, ask for attention when targeted and run the hire conversation (too expensive / too many / hire question); while hired react to the hold order, the hero's hits (anger warnings, quitting), his own health, the hero's weapon (freak out / unsheathe / sheathe), the fire question, heals, summoner hits and state changes, and quit when the hero can no longer pay
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5FD40, 9381 bytes (last insn `ret` at 0x00E621E4, int3 filler, SetHenchmanAsHired 0x00E621F0 follows), thiscall; RELOCATION_MATCH under VC7.1 RTM, no flags.
// EVIDENCED: anger warnings set one `bool commented` (LOW / MEDIUM = the comment result, HIGH = true after un-hiring) tested once for the shared `T; AngerTimer += 30` (retail keeps one copy at 0x00E610AF, MEDIUM jumps into LOW's ~CCharString call 0x00E61176 -> 0x00E610A6, HIGH into 0x00E610AF; LOW / MEDIUM schedule `mov bl,al` (variable store) before `lea ecx`, HIGH after). Main loop `for (; !false; NSF) { BG_T; ...}` = sibling 0x00D0A830 idiom.
// Leaf: ?Main@CBodyGuard@CV_BodyGuardScript@NScript@@EAEXXZ
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_CBODYGUARD_MAIN
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_BodyGuardScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
class CScriptGameResourceObjectMovieBase;
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
inline CScriptThing::~CScriptThing() { }
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum ETextGroupSelectionMethod { GROUP_SELECT_NONE=0, GROUP_SELECT_RANDOM=1, GROUP_SELECT_RANDOM_NO_REPEAT=2, GROUP_SELECT_SEQUENTIAL=3, GROUP_SELECT_FIRST_ONLY=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
extern CDefPointer<const CScriptDef> pGlobalScriptDef;   // 0x0143E90C
float FABLE_FASTCALL GetDistanceBetweenThings(const CScriptThing&, const CScriptThing&);   // 0x00CBE512
FABLE_FORCEINLINE bool CScriptThing::operator==(const CScriptThing& other) const { return PImp->IsEqualTo(*other.PImp); }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define BG_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define BG_START_SCRIPTING(thing, seh) \
    if (seh.IsValid()) seh.Release(); \
    while (!Game->StartScriptingEntity(thing, seh, SCRIPT_AI_PRIORITY_HIGHEST)) { \
        Game->NewScriptFrame(); \
        BG_T; \
    } \
    BG_T
// TEXT: the henchman's own text key, "TEXT_QST_016_BODYGUARD" + <data string> + "_" + <suffix>.
#define BG_TEXT(suffix) ("TEXT_QST_016_BODYGUARD" + Me.GetDataString() + "_" + suffix)
#define BG_SPEAK(suffix) \
    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) { \
        seh_me.Speak(Game->GetHero(), BG_TEXT(suffix), GROUP_SELECT_NONE, false, true, false); \
        while (seh_me.IsPerformingScriptTask()) { \
            Game->NewScriptFrame(); \
            BG_T; \
        } \
        BG_T; \
    }
#define BG_SAY(suffix) { \
        long conversation = Game->AddNewConversation(Me, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, BG_TEXT(suffix), false, Me, Game->GetHero()); \
    }
// HIT: hit by the attacker, or by one of its special abilities that is not the hero's heal spell.
#define BG_HIT(attacker) (Me.MsgIsHitBy(attacker) || (Me.MsgIsHitByAnySpecialAbilityFrom(attacker) && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))
#define BG_COMMENT(text) ParentClass.MakeHenchmanComment(text, 1, CV_BodyGuardScript::HM_COMMENT_SINGLE, Me)

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the movie handle before this function; here this helper does.
namespace {
void UseMovie() { CScriptGameResourceObjectMovieBase movie; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_BodyGuardScript::CBodyGuard::Main()
{
    TRetVoid _Fail_Val;
    {
        CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    BG_T;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    HenchManType = ParentClass.GetHenchmanTypeFromString(Me.GetDataString());
    if (BrainState == 2) {
        BG_T;
        SetHenchmanAsHired(true);
        Game->EntityTeleportToHeroPosition(Me);
    }
    CCharString unusedText;
    long currentStateGroup = 0;
    long lastStateGroup = 0;
    CTimer FreakedOutTimer;
    CTimer AttentionTimer;
    for (; !false; Game->NewScriptFrame()) {
        BG_T;
        while (BrainState == 1) {
            Game->NewScriptFrame();
            BG_T;
            if (BG_HIT("SCRIPT_NAME_HERO")) {
                BG_T;
                Game->EntityUnsetThingAsAllyOfThing(Me, Game->GetHero());
                Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
                Game->ClearThingHasInformation(Me);
                Game->MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");
                CTimer HostileTimer;
                HostileTimer = 20;
                while (HostileTimer.GetTime() > 0) {
                    Game->NewScriptFrame();
                    BG_T;
                    if (BG_HIT("SCRIPT_NAME_HERO")) {
                        BG_T;
                        HostileTimer = 20;
                    }
                }
                BG_T;
                Game->MiniMapRemoveMarker(Me);
                Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
                Game->ClearThingBestEnemyTarget(Me);
                Game->SetThingHasInformation(Me, false, true, false);
            }
            if (AttentionTimer.GetTime() == 0 && Game->GetHeroTargetedThing() == Me) {
                BG_T;
                AttentionTimer = 10;
                BG_SAY("GET_EMPLOYER_ATTENTION")
            }
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                BG_T;
                BG_START_SCRIPTING(Me, seh_me);
                CScriptGameResourceObjectMovieBase hire_movie;
                Game->StartMovieSequence("", hire_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                if (Game->GetHeroGold() < 30) {
                    BG_T;
                    BG_SPEAK("TOO_EXPENSIVE")
                    Game->DisplayGameInfo("TEXT_QST_016_NEED_THIS_MUCH");
                    while (!Game->MsgIsGameInfoClickedPast()) {
                        Game->NewScriptFrame();
                        BG_T;
                    }
                    BG_T;
                } else if (ParentClass.HenchmanList.size() >= 2) {
                    BG_T;
                    BG_SPEAK("TOO_MANY")
                } else {
                    BG_T;
                    BG_SPEAK("INTRO")
                    Game->GiveHeroYesNoQuestion(BG_TEXT("QUESTION_HIRE"), BG_TEXT("QUESTION_YES"), BG_TEXT("QUESTION_NO"), "", true);
                    long answer = Game->MsgIsQuestionAnsweredYesOrNo();
                    while (answer < 0) {
                        Game->NewScriptFrame();
                        BG_T;
                        answer = Game->MsgIsQuestionAnsweredYesOrNo();
                    }
                    BG_T;
                    if (answer == 1) {
                        BG_T;
                        BG_SPEAK("HIRED")
                        SetHenchmanAsHired(true);
                    } else {
                        BG_T;
                        BG_SPEAK("NOT_HIRED")
                    }
                }
                if (seh_me.IsValid()) seh_me.Release();
            }
        }
        while (BrainState == 2) {
            Game->NewScriptFrame();
            BG_T;
            if (PMasterData->HenchmanOverrideState == 2) {
                BG_T;
                SetHenchmanAsHired(false);
                while (true) {
                    Game->NewScriptFrame();
                    BG_T;
                }
            }
            if (PMasterData->BodyGuardsMustStandAndWait) {
                BG_T;
                CScriptGameResourceObjectScriptedThingBase seh_wait;
                BG_START_SCRIPTING(Me, seh_wait);
                while (PMasterData->BodyGuardsMustStandAndWait) {
                    Game->NewScriptFrame();
                    BG_T;
                }
                BG_T;
                if (seh_wait.IsValid()) seh_wait.Release();
            }
            if (BG_HIT("SCRIPT_NAME_HERO")) {
                BG_T;
                bool commented = false;
                if (AngerTimer.GetTime() < 20) {
                    BG_T;
                    commented = BG_COMMENT("WARNING_LOW");
                } else if (AngerTimer.GetTime() < 45) {
                    BG_T;
                    commented = BG_COMMENT("WARNING_MEDIUM");
                } else if (AngerTimer.GetTime() < 70) {
                    BG_T;
                    if (BG_COMMENT("WARNING_HIGH")) {
                        BG_T;
                        SetHenchmanAsHired(false);
                        commented = true;
                    }
                }
                if (commented) {
                    BG_T;
                    AngerTimer = AngerTimer.GetTime() + 30;
                }
            }
            long health = (long)Game->GetHealth(Me);
            if (health < pGlobalScriptDef->HenchmanHealthCritical) {
                BG_T;
                CurrentHealthState = 2;
            } else if (health < pGlobalScriptDef->HenchmanHealthLow) {
                BG_T;
                CurrentHealthState = 1;
            } else {
                BG_T;
                CurrentHealthState = 0;
            }
            if (CurrentHealthState != PreviousHealthState) {
                BG_T;
                CCharString comment("");
                if (CurrentHealthState < PreviousHealthState) {
                    BG_T;
                    comment = "HEALED";
                } else {
                    BG_T;
                    switch (CurrentHealthState) {
                    case 0: comment = "HEALTH_FINE"; break;
                    case 1: comment = "HEALTH_LOW"; break;
                    case 2: comment = "HEALTH_VERY_LOW"; break;
                    }
                }
                if (BG_COMMENT(comment)) {
                    BG_T;
                    PreviousHealthState = CurrentHealthState;
                }
            }
            if (FreakedOut && FreakedOutTimer.GetTime() == 0) {
                BG_T;
                FreakedOut = false;
                if (currentStateGroup != 1) {
                    BG_T;
                    Game->EntitySheatheWeapons(Me, true);
                    BG_COMMENT("NOT_FREAKED");
                }
            }
            if (Me.GetCurrentStateGroupType() == 2 && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 10.0f)) {
                BG_T;
                if (ParentClass.HenchmanFreakedOutThePlayerTimer.GetTime() == 0 && !ParentClass.HeroWieldingWeapon && !Game->IsEntityWieldingWeapon(Me)) {
                    BG_T;
                    Game->EntityUnsheatheWeapons(Me, true);
                    BG_COMMENT("FREAKED");
                    ParentClass.HenchmanFreakedOutThePlayerTimer = 180;
                    FreakedOutTimer = 6;
                    FreakedOut = true;
                } else if (!FreakedOut && ParentClass.HeroWieldingWeapon && !Game->IsEntityWieldingWeapon(Me)) {
                    BG_T;
                    float pauseTime = GetDistanceBetweenThings(Me, Game->GetHero()) * 0.5f;
                    if (pauseTime > 3.0f) pauseTime = 3.0f;
                    Game->Pause(pauseTime);
                    Game->EntityUnsheatheWeapons(Me, true);
                    BG_COMMENT("UNSHEATHE");
                } else if (!FreakedOut && !ParentClass.HeroWieldingWeapon && Game->IsEntityWieldingWeapon(Me)) {
                    BG_T;
                    float pauseTime = GetDistanceBetweenThings(Me, Game->GetHero()) * 0.5f;
                    if (pauseTime > 3.0f) pauseTime = 3.0f;
                    Game->Pause(pauseTime);
                    Game->EntitySheatheWeapons(Me, true);
                }
            }
            if (!ParentClass.HeroCannotAffordHelp) {
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    BG_T;
                    BG_START_SCRIPTING(Me, seh_me);
                    CScriptGameResourceObjectMovieBase fire_movie;
                    Game->StartMovieSequence("", fire_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    Game->GiveHeroYesNoQuestion(BG_TEXT("QUESTION_FIRE"), BG_TEXT("QUESTION_YES"), BG_TEXT("QUESTION_NO"), "", true);
                    long answer = Game->MsgIsQuestionAnsweredYesOrNo();
                    while (answer < 0) {
                        Game->NewScriptFrame();
                        BG_T;
                        answer = Game->MsgIsQuestionAnsweredYesOrNo();
                    }
                    BG_T;
                    if (answer == 1) {
                        BG_T;
                        BG_SPEAK("FIRED")
                        BrainState = 3;
                    } else {
                        BG_T;
                        BG_SPEAK("NOT_FIRED")
                    }
                    if (seh_me.IsValid()) seh_me.Release();
                }
                if (Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")) {
                    BG_T;
                    BG_COMMENT("HEALED");
                }
                if (AttackedBySummonersTimer.GetTime() == 0 && BG_HIT("SummonerAttacker")) {
                    BG_T;
                    if (BG_COMMENT("SUMMONERS")) {
                        BG_T;
                        AttackedBySummonersTimer = 30;
                    }
                }
                currentStateGroup = Me.GetCurrentStateGroupType();
                if (lastStateGroup != currentStateGroup) {
                    BG_T;
                    if (currentStateGroup == 2) {
                        BG_T;
                        BG_COMMENT("FOLLOWING");
                    } else if (currentStateGroup == 1) {
                        BG_T;
                        BG_COMMENT("ATTACKING");
                    }
                }
                lastStateGroup = currentStateGroup;
            } else {
                BG_T;
                long conversation = Game->AddNewConversation(Me, false, false);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddLineToConversation(conversation, BG_TEXT("MADE_REDUNDANT"), false, Me, Game->GetHero());
                while (Game->IsConversationActive(conversation)) {
                    Game->NewScriptFrame();
                    BG_T;
                }
                BG_T;
                SetHenchmanAsHired(false);
                break;
            }
        }
        if (BrainState == 3) {
            BG_T;
            SetHenchmanAsHired(false);
        }
    }
}

void* __cdecl operator new(unsigned int size);
// The constructor and Alloc 0x00E5DD60 are inline as FableWin.pdb has them; Alloc stores the class table, and with it Main is written.
inline NScript::CV_BodyGuardScript::CBodyGuard::CBodyGuard(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CV_BodyGuardScript::CBodyGuard::Alloc(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CBodyGuard(parent, data, me));
}

// Fidelity: scaffolding, not retail. In retail the script's RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CV_BodyGuardScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CV_BodyGuardScript::CBodyGuard::Alloc; }
}

