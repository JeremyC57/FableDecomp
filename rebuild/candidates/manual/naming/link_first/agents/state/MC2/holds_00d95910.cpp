// NScript::CQ_HobbeCaveScript::CJames::Main() -- the boy James in the Hobbe Cave quest
// Leaf: ?Main@CJames@CQ_HobbeCaveScript@NScript@@EAEXXZ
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
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMES_MAIN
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
#include "engine/CSpawnedFunc1.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum ETextGroupSelectionMethod { GROUP_SELECT_NONE=0, GROUP_SELECT_RANDOM=1, GROUP_SELECT_RANDOM_NO_REPEAT=2, GROUP_SELECT_SEQUENTIAL=3, GROUP_SELECT_FIRST_ONLY=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
#pragma inline_depth(1)
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
#pragma inline_depth(0)
template <> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_HobbeCaveScript,CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_HobbeCaveScript* pclass,
    void (NScript::CQ_HobbeCaveScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id),Func(func),PClass(pclass),Par1(par1) {}
#pragma inline_depth()
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define JA_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define JA_START_SCRIPTING(thing, seh, priority) \
    if (seh.IsValid()) seh.Release(); \
    while (!Game->StartScriptingEntity(thing, seh, priority)) { \
        Game->NewScriptFrame(); \
        JA_T; \
    } \
    JA_T
#define JA_HEALTH_BAR \
    if (ParentClass->NymphAngry) { \
        JA_T; \
        Game->DisplayQuestInfo(true); \
        JamesHealthID = Game->AddQuestInfoBarHealth(Me, CRGBColour(255, 0, 0), "HUD_QUEST_ICON_GRANDSON", 1.0f); \
    }
#define JA_SHOUT \
    if (ShoutForHelp.GetTime() == 0 && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 40.0f)) { \
        JA_T; \
        ShoutForHelp = 7; \
        long conversation = Game->AddNewConversation(Me, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, "TEXT_QST_036_JAMES_SHOUTS_FOR_HELP", false, Me, Game->GetHero()); \
    }

void NScript::CQ_HobbeCaveScript::CJames::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    JA_T;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
    Game->MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    ParentClass->AddSpawnedFunction(new CSpawnedFunc1<CQ_HobbeCaveScript, CScriptThing>(CCharString("ParentClass.") + CCharString("CheckJamesKilled"), 0, ParentClass, &CQ_HobbeCaveScript::CheckJamesKilled, Me), CCharString(""));
    CScriptThing cage = Game->CreateEffect("NYMPH_CAGE_IDLE", Me.GetPos(), "", 0.0f, false, false);
    Game->ActivateQuest("Q_HobbeCaveBarrier");
    while (!ParentClass->DoneIntro && !ParentClass->ReleaseBrat) {
        Game->NewScriptFrame();
        JA_T;
        if (ParentClass->BratInCutscene) {
            JA_T;
            seh_me.Release();
            while (ParentClass->BratInCutscene) {
                Game->NewScriptFrame();
                JA_T;
            }
            JA_T;
            JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
        } else JA_SHOUT
    }
    JA_T;
    JA_HEALTH_BAR
    while (!ParentClass->ReleaseBrat) {
        Game->NewScriptFrame();
        JA_T;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            JA_T;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game->GetHero(), "TEXT_QST_036_JAMES_SPEAKS_WHILE_IMPRISONED_10", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    JA_T;
                }
                JA_T;
            }
        } else JA_SHOUT
        JA_HEALTH_BAR
    }
    JA_T;
    ParentClass->HobbesToSpawn = 8;
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_HOBBE_CAVE_OBJECTIVE_04", "GrannysHouse", "Greatwood");
    Game->RemoveThing(cage, false, true);
    Game->DeactivateQuest("Q_HobbeCaveBarrier", 0);
    Game->CreateEffect("NYMPH_CAGE_FADE", Me.GetPos(), "", 0.0f, false, false);
    Game->SetIsPushableByHero(Me, true);
    Game->SetIsThingForcePushable(Me, true);
    Game->EntitySetAsRespondToHit(Me, true);
    Game->EntitySetAsDamageable(Me, true);
    Game->EntitySetAsKillable(Me, true, true);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, true);
    Game->Pause(0.4f);
    if (!ParentClass->BratReturned) {
        JA_T;
        Game->EntityFollowThing(Me, Game->GetHero(), 1.0f, true);
        Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, true);
        Game->EntitySetOpinionReactionsEnabled(Me, false);
        seh_me.Release();
        if (!ParentClass->NymphAngry) {
            JA_T;
            Game->DisplayQuestInfo(true);
            JamesHealthID = Game->AddQuestInfoBarHealth(Me, CRGBColour(255, 0, 0), "HUD_QUEST_ICON_GRANDSON", 1.0f);
        }
        Game->Pause(3.0f);
        Game->EntitySetOpinionReactionsEnabled(Me, true);
    }
    CCharString region;
    CScriptThing boy;
    bool foundBoy = false;
    while (!ParentClass->BratReturned) {
        Game->NewScriptFrame();
        JA_T;
        if (Game->MsgOnRegionLoaded(region)) {
            JA_T;
            boy = Game->GetThingWithScriptName("BoyLeadsHero");
            if (boy.IsAlive()) {
                JA_T;
                Game->EntityStopFollowing(Me);
            } else {
                JA_T;
                seh_me.Release();
                Game->EntityFollowThing(Me, Game->GetHero(), 1.0f, true);
            }
            Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, true);
        }
        if (!ReachedGrannysHouse && Game->IsRegionLoaded("GrannysHouse")) {
            JA_T;
            ReachedGrannysHouse = true;
            Game->SheatheHeroWeapons();
            Game->EntityTeleportToThing(Me, Game->GetThingWithScriptName("M_JamesJamesOutro"), false);
            Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("M_HeroJamesOutro"), false);
            JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            CScriptGameResourceObjectScriptedThingBase seh_Hero;
            Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            mymap["James"] = seh_me;
            mymap["Hero"] = seh_Hero;
            RunCutsceneMacro("CS_HOBBE_CAVE_JAMES_OUTRO", mymap, 0, 0, false, true);
            boy = Game->GetThingWithScriptName("BoyLeadsHero");
        }
        if (!foundBoy && Game->IsRegionLoaded("Greatwood")) {
            JA_T;
            boy = Game->GetThingWithScriptName("BoyLeadsHero");
            foundBoy = true;
        }
        if (boy.IsAlive()) {
            JA_T;
            JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
            bool waiting = false;
            bool heroBehind = false;
            bool running = false;
            seh_me.ClearCommands();
            seh_me.MoveToPosition(boy.GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
            while (boy.IsAlive() && IsDistanceBetweenThingsOver(Me, boy, 2.0f)) {
                Game->NewScriptFrame();
                JA_T;
                if (ParentClass->WaitForJamesReleased == 1) {
                    JA_T;
                    seh_me.Release();
                    ParentClass->WaitForJamesReleased = 2;
                    while (ParentClass->WaitForJamesReleased != 3) {
                        Game->NewScriptFrame();
                        JA_T;
                    }
                    JA_T;
                    JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
                }
                heroBehind = GetDistanceBetweenThings(Me, boy) < GetDistanceBetweenThings(Game->GetHero(), boy);
                if (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 9.0f) && heroBehind) {
                    JA_T;
                    seh_me.ClearCommands();
                    seh_me.ClearAllActions();
                    if (!waiting && heroBehind) {
                        JA_T;
                        Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                        long conversation = Game->AddNewConversation(Me, false, false);
                        Game->AddPersonToConversation(conversation, Game->GetHero());
                        Game->AddLineToConversation(conversation, boy.GetDataString(), false, Me, Game->GetHero());
                        Game->Pause(1.0f);
                        waiting = true;
                    }
                } else {
                    JA_T;
                    if (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 6.5f) && heroBehind) {
                        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 8.0f)) {
                            JA_T;
                            if (running) {
                                JA_T;
                                seh_me.ClearCommands();
                                seh_me.MoveToPosition(boy.GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
                                running = false;
                            }
                        }
                    } else {
                        JA_T;
                        if (!running) {
                            JA_T;
                            seh_me.ClearCommands();
                            seh_me.MoveToPosition(boy.GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
                            running = true;
                        }
                    }
                    waiting = false;
                }
            }
            JA_T;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, boy.GetDataString() + "_REACHED_EXIT", false, Me, Game->GetHero());
            boy = CScriptThing();
        }
    }
    JA_T;
    Game->EntityStopFollowing(Me);
    Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, false);
    Game->RemoveQuestInfoElement(JamesHealthID);
    while (!ParentClass->MissionSucceeded) {
        Game->NewScriptFrame();
        JA_T;
    }
    JA_T;
    CScriptThing inHouse = Game->GetThingWithScriptName("M_InHouse");
    CScriptThing jamesLeaves = Game->GetThingWithScriptName("M_JamesLeaves");
    JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
    {
    C3DVector position = inHouse.GetPos();
    while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), position, 2.0f)) {
        Game->NewScriptFrame();
        JA_T;
        seh_me.MoveToPosition(position, 0.0f, (EScriptEntityMoveType)1, false, true);
        while (seh_me.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            JA_T;
        }
        JA_T;
    }
    JA_T;
    }
    Game->Pause(5.0f);
    {
    C3DVector position = jamesLeaves.GetPos();
    while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), position, 2.0f)) {
        Game->NewScriptFrame();
        JA_T;
        seh_me.MoveToPosition(position, 0.0f, (EScriptEntityMoveType)1, false, true);
        while (seh_me.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            JA_T;
        }
        JA_T;
    }
    JA_T;
    }
    FadeOutAndKillEntity(Me, 1.0f, true, true);
}
