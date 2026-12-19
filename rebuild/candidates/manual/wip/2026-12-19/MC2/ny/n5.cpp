// NScript::CQ_HobbeCaveScript::CNymph::Main() -- the nymph in the Hobbe Cave quest
// Leaf: ?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#define FABLE_RETAIL_SCRIPT_GETDISTANCEBETWEENTHINGS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingAlive.h"
#include "engine/CTimer.h"
#include "engine/CRGBColour.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum ETextGroupSelectionMethod { GROUP_SELECT_NONE=0, GROUP_SELECT_RANDOM=1, GROUP_SELECT_RANDOM_NO_REPEAT=2, GROUP_SELECT_SEQUENTIAL=3, GROUP_SELECT_FIRST_ONLY=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
extern CDefPointer<const CScriptDef> pGlobalScriptDef;   // 0x0143E90C
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
#pragma inline_depth(1)
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define NY_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define NY_HERO "SCRIPT_NAME_HERO"
#define NY_HIT_BY_HERO (Me.MsgIsHitBy(NY_HERO) || (Me.MsgIsHitByAnySpecialAbilityFrom(NY_HERO) && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, NY_HERO)))
#define NY_LINE(text) { \
        long conversation = Game->AddNewConversation(Me, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, text, false, Me, Game->GetHero()); \
    }
#define NY_SAY(text) \
    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) { \
        seh_me.Speak(Game->GetHero(), text, GROUP_SELECT_NONE, false, true, false); \
        while (seh_me.IsPerformingScriptTask()) { \
            Game->NewScriptFrame(); \
            NY_T; \
        } \
        NY_T; \
    }
#define NY_ASK(answer) \
    Game->GiveHeroYesNoQuestion("TEXT_QST_036_NYMPH_QUESTION_10", "TEXT_OBJECT_HERO_ANSWER_YES", "TEXT_OBJECT_HERO_ANSWER_NO", "", true); \
    long answer = Game->MsgIsQuestionAnsweredYesOrNo(); \
    while (answer < 0) { \
        Game->NewScriptFrame(); \
        NY_T; \
        answer = Game->MsgIsQuestionAnsweredYesOrNo(); \
    } \
    NY_T
#define NY_SACRIFICE_START \
    Game->EntityStopFollowing(sacrifice); \
    Game->SetEntityAsRegionFollowing(Game->GetHero(), sacrifice, false); \
    NY_SAY("TEXT_QST_036_NYMPH_ANSWERED_YES") \
    ParentClass->ReleaseBrat = true; \
    Game->ClearThingHasInformation(Me); \
    PMasterData->HobbeCaveInnocentSacrificed = 2;
#define NY_TELEPORT_SACRIFICE \
    Game->EntitySetAsAllowedToFollowHero(sacrifice, false); \
    Game->CreateEffect("HERO_TELEPORT_DISSAPEAR", sacrifice.GetPos(), "", 0.0f, false, false); \
    Game->EntityTeleportToThing(sacrifice, Game->GetThingWithScriptName("FollowerSacrificePos"), false); \
    Game->NewScriptFrame(); \
    NY_T; \
    CScriptThing effect = Game->CreateEffect("HERO_TELEPORT_APPEAR", sacrifice.GetPos(), "", 0.0f, false, false); \
    Game->GiveHeroExperience(pGlobalScriptDef->HC_SacrificeToNymphExperienceGain); \
    Game->GiveHeroMorality(pGlobalScriptDef->HC_SacrificeToNymphMoralityLoss); \
    Game->Pause(0.4f); \
    Game->RemoveThing(effect, false, true);
#define NY_CAMERA \
    CScriptGameResourceObjectMovieBase speech_movie; \
    Game->StartMovieSequence("", speech_movie); \
    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game); \
    Game->FixMovieSequenceCamera(true); \
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false); \
    Game->Pause(1.0f); \
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), true); \
    Game->NewScriptFrame(); \
    Game->CameraUseCameraPoint("CAM_NYMPH", Me, -1.0f, 0, -1);
#define NY_ANGRY_LINE(text) \
    NY_T; \
    NY_LINE(text) \
    Game->ClearThingHasInformation(Me); \
    Game->EntitySetInFaction(Me, "FACTION_MONSTERS");
#define NY_ANGRY_BAR Game->AddQuestInfoBarHealth(Me, CRGBColour(255, 0, 0, 255), "HUD_QUEST_ICON_NYMPH_WATER", 1.0f);
#define NY_ANGRY_END \
    seh_me.Release(); \
    while (true) { \
        Game->NewScriptFrame(); \
        NY_T; \
    } \
    NY_T;

void NScript::CQ_HobbeCaveScript::CNymph::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    NY_T;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game->StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        NY_T;
    }
    NY_T;
    Game->EntitySetInFaction(Me, "FACTION_HERO");
    Game->SetThingHasInformation(Me, false, true, false);
    if (false) {} else for (;; Game->NewScriptFrame()) {   // FableWin 0x037CC055 xor ecx,ecx; je
        NY_T;
        if (NY_HIT_BY_HERO) {
            NY_ANGRY_LINE("TEXT_QST_036_NYMPH_ON_HIT_10")
            NY_ANGRY_BAR
            ParentClass->NymphAngry = true;
            NY_ANGRY_END
        }
        if (ParentClass->BanditHitCount == 1 && !AttackWarning) {
            NY_T;
            NY_LINE("TEXT_QST_036_NYMPH_ON_HIT_BANDIT_10")
            AttackWarning = true;
        }
        if (ParentClass->BanditHitCount > 1) {
            NY_ANGRY_LINE("TEXT_QST_036_NYMPH_ON_HIT_BANDIT_20")
            ParentClass->NymphAngry = true;
            NY_ANGRY_BAR
            NY_ANGRY_END
        }
        if (!ParentClass->DoneIntro && IsDistanceBetweenThingsUnder(Game->GetHero(), Game->GetThingWithScriptName("M_HC_HeroRadiusCheck"), 4.0f)) {
            NY_T;
            ParentClass->BratInCutscene = true;
            CScriptGameResourceObjectScriptedThingBase seh_Hero;
            CScriptGameResourceObjectScriptedThingBase seh_James;
            Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            Game->StartScriptingEntity(Game->GetThingWithScriptName("James"), seh_James, SCRIPT_AI_PRIORITY_HIGHEST);
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->NewScriptFrame();
            NY_T;
            Game->NewScriptFrame();
            NY_T;
            Game->NewScriptFrame();
            NY_T;
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["Hero"] = seh_Hero;
            mymap["James"] = seh_James;
            mymap["Nymph"] = seh_me;
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_HOBBECAVE_ENTRANCE", mymap, 0, 0, false, true);
            seh_James.Release();
            if (!ParentClass->ReleaseBrat) {
                NY_T;
                std::vector<CScriptThing> followers;
                Game->GetFollowingEntityList(Game->GetHero(), followers);
                CScriptThing sacrifice;
                bool found = false;
                if (false) {} else for (unsigned long i = 0; i < followers.size(); ++i) {   // FableWin 0x037CCEF9 / 0x037CE3F5 xor ecx,ecx; je
                    NY_T;
                    if (ScriptTextEquals(CCharString(followers[i].GetName()), "BodyGuard")) {
                        NY_T;
                        found = false;
                    } else if (ScriptTextEquals(CCharString(followers[i].GetName()), "BanditSacrifice")) {
                        NY_T;
                        found = true;
                        sacrifice = followers[i];
                        break;
                    } else if (!found) {
                        NY_T;
                        found = true;
                        sacrifice = followers[i];
                    }
                }
                NY_T;
                if (found) {
                    NY_T;
                    NY_ASK(answer);
                    if (answer == 1) {
                        NY_T;
                        NY_SACRIFICE_START
                        if (CCharString(sacrifice.GetName()) != "BanditSacrifice") {
                            NY_T;
                            NY_TELEPORT_SACRIFICE
                            if (Game->EntityGetSex(sacrifice) == 1) {
                                NY_T;
                                Game->PlaySoundOnThing(sacrifice, "SND_SACRIFICEWHIMPERMALE");
                            } else {
                                NY_T;
                                Game->PlaySoundOnThing(sacrifice, "SND_SACRIFICEWHIMPERFEMALE");
                            }
                        }
                        Game->ActivateQuest("Q_HobbeCaveBarrier");
                    } else {
                        NY_T;
                        NY_SAY("TEXT_QST_036_NYMPH_ANSWERED_NO")
                    }
                }
            }
            Game->FixMovieSequenceCamera(false);
            ParentClass->BratInCutscene = false;
            ParentClass->DoneIntro = true;
        }
        if (Me.MsgIsTalkedToBy(NY_HERO)) {
            NY_T;
            if (!ParentClass->ReleaseBrat) {
                NY_T;
                std::vector<CScriptThing> followers;
                Game->GetFollowingEntityList(Game->GetHero(), followers);
                CScriptThing sacrifice;
                bool found = false;
                if (false) {} else for (unsigned long i = 0; i < followers.size(); ++i) {   // FableWin 0x037CCEF9 / 0x037CE3F5 xor ecx,ecx; je
                    NY_T;
                    if (ScriptTextEquals(CCharString(followers[i].GetName()), "BodyGuard")) {
                        NY_T;
                        found = false;
                    } else {
                        NY_T;
                        found = true;
                        sacrifice = followers[i];
                        break;
                    }
                }
                NY_T;
                NY_CAMERA
                NY_SAY("TEXT_QST_036_NYMPH_WANTS_SACRIFICE")
                if (found) {
                    NY_T;
                    NY_ASK(answer);
                    if (answer == 1) {
                        NY_T;
                        NY_SACRIFICE_START
                        if (CCharString(sacrifice.GetName()) != "BanditSacrifice") {
                            NY_T;
                            NY_TELEPORT_SACRIFICE
                            long conversation = Game->AddNewConversation(sacrifice, false, false);
                            Game->AddPersonToConversation(conversation, Game->GetHero());
                            Game->AddLineToConversation(conversation, "TEXT_QST_036_SACRIFICE_WHIMPER_10", false, sacrifice, Game->GetHero());
                        }
                        Game->ActivateQuest("Q_HobbeCaveBarrier");
                    } else {
                        NY_T;
                        NY_SAY("TEXT_QST_036_NYMPH_ANSWERED_NO")
                    }
                }
                Game->FixMovieSequenceCamera(false);
            } else {
                NY_T;
                NY_CAMERA
                NY_SAY("TEXT_QST_036_NYMPH_ALREADY_REPLACED_10")
                Game->FixMovieSequenceCamera(false);
            }
        }
    }
    NY_T;
}
