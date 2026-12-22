#ifndef FABLE_ENGINE_NSCRIPT_CQR_ESCORTTRADERSCRIPT_H
#define FABLE_ENGINE_NSCRIPT_CQR_ESCORTTRADERSCRIPT_H
#include "engine/CLevelScriptBase.h"
#include "engine/CTimer.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
// Original Ego_r/FableWin owner and full field order; native base0x48, vectors12bytes.
class CScriptThing;
class CScriptGameResourceObjectScriptedThingBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQR_EscortTraderScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
 typedef CQR_EscortTraderScript TMyClass;
 typedef CQ_SunnyvaleMasterData TMyMasterScriptData;
#ifdef FABLE_RETAIL_ESCORT_SPEECH_PASS33
 CQR_EscortTraderScript(CScriptDataBase* data,CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data,game) {}
 static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data,CGameScriptInterfaceBase& game) {
    return new CQR_EscortTraderScript(data,game);
 }
#else
 CQR_EscortTraderScript(CScriptDataBase*,CGameScriptInterfaceBase&);
 static CScriptBase* __fastcall Alloc(CScriptDataBase*,CGameScriptInterfaceBase&);
#endif
 static CCharString __fastcall StatGetClassName();
 static CScriptDataBase* (__fastcall* __fastcall StatGetMasterScriptDataAlloc())();
 virtual void RegisterMain();
 enum EscortTraderSuccessType { ET_SUCCESS_TYPE_LOW=0, ET_SUCCESS_TYPE_MEDIUM=1, ET_SUCCESS_TYPE_HIGH=2, ET_SUCCESS_TYPE_PERFECT=3, ET_SUCCESS_TYPE_MAX=4 };
 enum ETradeRoutes { ETR_OAK_VALE=0, ETR_ORCHARD_FARM=1, ETR_GRAVEYARD=2, ETR_NUM_ROUTES=3 };
 enum EscortTraderQuestStage { QUEST_STAGE_NONE=0, QUEST_STAGE_SETUP=1, QUEST_STAGE_HIRED_FOLLOWING=2, QUEST_STAGE_HIRED_WAITING=3, QUEST_STAGE_MAX=4 };
 enum SubObjectives { OBJECTIVE_NONE=0, OBJECTIVE_ESCORT_TRADER=1, OBJECTIVE_SECOND_OBJECTIVE=2, OBJECTIVE_THIRD_OBJECTIVE=3, OBJECTIVE_MAX=4 };
 bool MissionSucceeded;
 bool MissionFailed;
 bool HiredByTrader;
 bool TraderAtDestination;
 bool TraderDepartedLost;
 bool GreetedHero;
 bool TraderKilled;
 bool TraderHit;
 bool TraderFollowing;
 bool TraderDeparted;
 long BanditSpawnCount;
 long BanditKillCount;
 bool TraderIntroDone;
 bool DoneExpressions;
 bool TraderCreated;
 bool WrongTurnDetected;
 bool TheBlackGateIsClosed;
 bool AddedQuestInfo;
 bool GoneWrongWay;
 bool TotallyLost;
 long TraderHitCount;
 long TraderHealthBarID;
 float TraderInitialHealth;
 bool ExpressionDetectedFollow;
 bool ExpressionDetectedWait;
 bool AddedBonusObject;
 CCharString BonusObject;
 CTimer TraderComplainTimer;
 CTimer TraderExpressionDetectTimer;
 CTimer TraderHitDetectTimer;
 CTimer TraderRandomSpeechTimer;
 CCharString RandomSpeechFollow[10];
 CCharString RandomSpeechWait[5];
 ETradeRoutes TradeRoute;
 std::vector<CCharString> RouteDynamic[3];
 std::vector<CCharString> RouteStatic[3];
 CCharString PreviousLoadedRegion;
 CCharString CurrentLoadedRegion;
 bool RegionChangeDetected;
 EscortTraderQuestStage QuestStage;
 virtual void OnPersist(CPersistContext&);
 virtual void Init();
 virtual void Main();
 void WatchForFailure();
 void WatchForTermination();
 void WatchForRegionLoads();
 bool TravellingWrongPath();
#ifdef FABLE_RETAIL_ESCORT_IN_FINAL_REGION_PASS33
 // Inferred: FableWin register_scripts.obj marks this method inline.
 bool InFinalRegion()
 {
     return CurrentLoadedRegion == RouteStatic[TradeRoute].back();
 }
#else
 bool InFinalRegion();
#endif
 bool InInitialRegion();
 void DoMission();
 void EscortTrader();
 void EndMission();
 void WatchForExpressionFollow(CScriptThing);
 void WatchForExpressionWait(CScriptThing);
 void ResetTraderRandomSpeechTime();
#ifdef FABLE_RETAIL_ESCORT_GET_TRADER_RANDOM_SPEECH_ENABLED_PASS33
 // Inferred: FableWin register_scripts.obj marks this method inline.
 bool GetTraderRandomSpeechEnabled()
 {
     if (CurrentLoadedRegion == RouteStatic[TradeRoute].back()) return false;
     if ((QuestStage == QUEST_STAGE_HIRED_FOLLOWING ||
          QuestStage == QUEST_STAGE_HIRED_WAITING) && !TraderAtDestination)
         return true;
     return false;
 }
#else
 bool GetTraderRandomSpeechEnabled();
#endif
 class CTraderToEscort;
#ifdef FABLE_RETAIL_ESCORT_EXPRESSION_ENABLE_FOLLOW_PASS33
 // Inferred: FableWin register_scripts.obj marks this method inline.
 void ExpressionEnableFollow(const CScriptThing& trader, CScriptGameResourceObjectScriptedThingBase& handle)
 {
     if (handle.IsValid() && handle.IsFollowActionRunning(Game.GetHero())) {
         if (IsActiveThreadTerminating()) return;
         if (handle.IsValid()) handle.Release();
         while (!Game.StartScriptingEntity(trader, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
             Game.NewScriptFrame();
             if (IsActiveThreadTerminating()) return;
         }
         if (IsActiveThreadTerminating()) return;
         handle.StopFollowingThing(Game.GetHero());
         if (handle.IsValid()) handle.Release();
     }
     Game.NewScriptFrame();
     if (IsActiveThreadTerminating()) return;
     Game.NewScriptFrame();
     if (IsActiveThreadTerminating()) return;
     ExpressionDetectedFollow = false;
     ExpressionDetectedWait = false;
     TraderFollowing = true;
     RegionChangeDetected = false;
     QuestStage = QUEST_STAGE_HIRED_FOLLOWING;
     Game.MiniMapRemoveMarker(trader);
     Game.SetThingHasInformation(trader, false, false, false);
     Game.EntityFollowThing(trader, Game.GetHero(), 1.0f, true);
     Game.EntitySetAsDisplayingEmoteIcon(trader, true);
     Game.SetEntityAsRegionFollowing(Game.GetHero(), trader, true);
 }
#else
 void ExpressionEnableFollow(const CScriptThing&,CScriptGameResourceObjectScriptedThingBase&);
#endif
#ifdef FABLE_RETAIL_ESCORT_EXPRESSION_ENABLE_WAIT_PASS33
 // Inferred: FableWin register_scripts.obj marks this method inline.
 void ExpressionEnableWait(const CScriptThing& trader, CScriptGameResourceObjectScriptedThingBase& handle)
 {
     if (handle.IsValid() && handle.IsFollowActionRunning(Game.GetHero())) {
         if (IsActiveThreadTerminating()) return;
         if (handle.IsValid()) handle.Release();
         while (!Game.StartScriptingEntity(trader, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
             Game.NewScriptFrame();
             if (IsActiveThreadTerminating()) return;
         }
         if (IsActiveThreadTerminating()) return;
         handle.StopFollowingThing(Game.GetHero());
         if (handle.IsValid()) handle.Release();
     }
     Game.NewScriptFrame();
     if (IsActiveThreadTerminating()) return;
     Game.NewScriptFrame();
     if (IsActiveThreadTerminating()) return;
     ExpressionDetectedFollow = false;
     ExpressionDetectedWait = false;
     TraderFollowing = false;
     QuestStage = QUEST_STAGE_HIRED_WAITING;
     Game.SetThingHasInformation(trader, true, false, false);
     Game.EntityStopFollowing(trader);
     Game.EntitySetAsDisplayingEmoteIcon(trader, false);
     Game.SetEntityAsRegionFollowing(Game.GetHero(), trader, false);
 }
#else
 void ExpressionEnableWait(const CScriptThing&,CScriptGameResourceObjectScriptedThingBase&);
#endif
#ifdef FABLE_RETAIL_ESCORT_FORCE_DISABLE_FOLLOW_PASS33
 // Inferred: FableWin register_scripts.obj marks this method inline.
 void ForceDisableFollow(const CScriptThing& trader)
 {
     ExpressionDetectedFollow = false;
     TraderExpressionDetectTimer = pGlobalScriptDef->EscortTraderExpressionDetectTimer;
     Game.MiniMapRemoveMarker(trader);
     Game.EntityStopFollowing(trader);
     Game.EntitySetAsDisplayingEmoteIcon(trader, false);
     Game.SetEntityAsRegionFollowing(Game.GetHero(), trader, false);
 }
#else
 void ForceDisableFollow(const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_ESCORT_FORCE_ENABLE_WAIT_PASS33
 // Inferred: FableWin register_scripts.obj marks this method inline.
 void ForceEnableWait(const CScriptThing& trader)
 {
     TraderFollowing = false;
     QuestStage = QUEST_STAGE_HIRED_WAITING;
     Game.EntityStopFollowing(trader);
     Game.EntitySetAsDisplayingEmoteIcon(trader, false);
     Game.SetEntityAsRegionFollowing(Game.GetHero(), trader, false);
 }
#else
 void ForceEnableWait(const CScriptThing&);
#endif
 EscortTraderSuccessType GetSuccessType(const CScriptThing&);
 void WatchForTraderHit(CScriptThing);
 void WatchForTraderDead(CScriptThing);
 class CM_BanditTrigger;
 class CAttackingBandit;
 void WatchForBanditDead(CScriptThing);
};
}
FABLE_STATIC_ASSERT_AT(94, sizeof(NScript::CQR_EscortTraderScript)==0x120);
#ifdef FABLE_RETAIL_ESCORT_BANDIT_TRIGGER
// Opt-in: the nested entity CM_BanditTrigger (Ego_r.pdb, 32 bytes: ParentClass +0x14, PMasterData +0x18, BanditTriggered +0x1C). Table 0x012E1538: 1 Main
// 0x00E1E960, 2 Init 0x00E1E930, 3 GetParentScript 0x00E1E920, 4 OnPersist 0x00E205D0. Spellings: Ego_r.pdb / FableWin.pdb. Declarations only.
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQR_EscortTraderScript::CM_BanditTrigger : public CEntityScriptBase {
public:
    typedef CQR_EscortTraderScript TParentClass;
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQR_EscortTraderScript&, CScriptDataBase*, const CScriptThing&); // 0x00E1E880
    virtual CScriptBase* GetParentScript() const;
protected:
    CQR_EscortTraderScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    bool BanditTriggered;
    virtual void OnPersist(CPersistContext&);
    virtual void Init();
    virtual void Main();
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQR_EscortTraderScript::CM_BanditTrigger) == 0x20);
#endif
#ifdef FABLE_RETAIL_ESCORT_TRADER_INIT_PASS29
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQR_EscortTraderScript::CTraderToEscort : public CEntityScriptBase {
public:
    typedef CQR_EscortTraderScript TParentClass;
#if defined(FABLE_RETAIL_ESCORT_TRADER_MAIN_PASS33) || defined(FABLE_RETAIL_ESCORT_TRADER_FACTORY_PASS33) || defined(FABLE_TEST_TRADER_CTOR)
    // Inferred: FableWin module 23 marks the factory, constructor and getter inline.
    CTraderToEscort(
        CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game, me), ParentClass(parent)
    {
        PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
    }

#ifdef FABLE_TEST_TRADER_CTOR
    static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me);
    virtual CScriptBase* GetParentScript() const;
#else
    static CCountedPointer<CEntityScriptBase> __fastcall Alloc(
        CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
    {
        return CCountedPointer<CEntityScriptBase>(new CTraderToEscort(parent, data, me));
    }

    virtual CScriptBase* GetParentScript() const
    {
        return &ParentClass;
    }
#endif
#else
    CTraderToEscort(CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me);
    static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me);
    virtual CScriptBase* GetParentScript() const;
#endif
private:
    virtual void Init();
#ifdef FABLE_RETAIL_ESCORT_SPEECH_PASS33
    virtual void Main() {
        TRetVoid _Fail_Val;
        SetPredicate(CIsThingAlive(Me) && CIsThingAlive(Game.GetHero()));
        NSF;
        TT;
        CScriptGameResourceObjectScriptedThingBase seh_me;
        CTimer TraderProximityTimer;
        CScriptThing regionExit;
        float distanceHeroToTrader = 0.0f;
        float distanceHeroToExit = 0.0f;
        TraderProximityTimer = 0;
        if (!ParentClass.AddedBonusObject) {
            TT;
            ParentClass.AddedBonusObject = true;
            if ((unsigned long)GetMasterData()->OrchardFarmTraderEscortCounter >=
                pGlobalScriptDef->EscortTraderRewardObjectPerfect.size()) {
                TT;
                long idx = rand() % pGlobalScriptDef->EscortTraderRewardObjectPerfect.size();
                FABLE_RETAIL_ASSERT(idx < SCRIPT_DEF_VARIABLE(EscortTraderRewardObjectPerfect).size());
                ParentClass.BonusObject = pGlobalScriptDef->EscortTraderRewardObjectPerfect[idx];
                Game.AddItemToContainer(Me, ParentClass.BonusObject);
            } else {
                TT;
                FABLE_RETAIL_ASSERT(GetMasterData()->OrchardFarmTraderEscortCounter >= 0);
                ParentClass.BonusObject =
                    pGlobalScriptDef
                        ->EscortTraderRewardObjectPerfect[GetMasterData()->OrchardFarmTraderEscortCounter];
                Game.AddItemToContainer(Me, ParentClass.BonusObject);
            }
        }
        Game.EntityGiveGold(Me, pGlobalScriptDef->EscortTraderRewardDownpayment * 4);
        if (ParentClass.HiredByTrader) {
            TT;
            Game.EntityGiveGold(Me, -pGlobalScriptDef->EscortTraderRewardDownpayment);
            Game.EntitySetAsAllowedToFollowHero(Me, true);
        }
        if (ParentClass.QuestStage == QUEST_STAGE_HIRED_FOLLOWING) {
            TT;
            ParentClass.ExpressionEnableFollow(Me, seh_me);
        }
        // Inferred: the release build drops the checked script branch preceding the frame loop.
        if (false) {
        } else
            for (;; NSF) {
                TT;
                if (ParentClass.TotallyLost) {
                    TT;
                    ParentClass.ForceDisableFollow(Me);
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    {
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                        NSF;
                        TT;
                        NSF;
                        if (T) goto heroFacingInterrupted;
                        Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
                        NSF;
                        if (T) goto traderTurningInterrupted;
                        NSF;
                        if (T) goto traderFacingInterrupted;
                        TE_PAUSED_START(lostStart, SCRIPT_AI_PRIORITY_HIGHEST)
                        TE_PAUSED_SAY(lineTotallyLost, "TEXT_QST_053_TOTALLY_LOST")
                        Game.GiveHeroRenownPoints(pGlobalScriptDef->EscortTraderFailureRenown);
                        CScriptThing Exit = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
                        if (Exit.IsAlive()) {
                            if (T) goto exitFoundInterrupted;
                            if (seh_me.IsValid()) {
                                if (T) goto exitReadyInterrupted;
                                seh_me.MoveToPosition(Exit.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
                            }
                            while (!IsDistanceBetweenThingsUnder(Me, Exit, 2.0f)) {
                                NSF;
                                if (T) goto leavingInterrupted;
                            }
                            if (T) goto reachedExitInterrupted;
                            FadeOutAndKillEntity(Me, 1.0f, true, true);
                            ParentClass.TraderDepartedLost = true;
                        }
                    }
                    goto lostComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    heroFacingInterrupted: return;
                    traderTurningInterrupted: return;
                    traderFacingInterrupted: return;
                    TE_CANCEL_TASK(lostStart)
                    TE_CANCEL_TASK(lineTotallyLost)
                    exitFoundInterrupted: return;
                    exitReadyInterrupted: return;
                    leavingInterrupted: return;
                    reachedExitInterrupted: return;
                    lostComplete: ;
                }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                if (ParentClass.TraderRandomSpeechTimer == 0 &&
                    ParentClass.GetTraderRandomSpeechEnabled()) {
                    TT;
                    CCharString randomSpeech = GetRandomSpeech();
                    TE_LINE(randomSpeech)
                    ParentClass.ResetTraderRandomSpeechTime();
                }
                if (ParentClass.TraderHit && ParentClass.QuestStage != QUEST_STAGE_NONE &&
                    ParentClass.TraderHitDetectTimer == 0) {
                    TT;
                    TE_LINE("TEXT_QST_053_HIT")
                    ParentClass.TraderHit = false;
                    ParentClass.TraderHitDetectTimer = pGlobalScriptDef->EscortTraderHitDetectTimer;
                    ParentClass.ResetTraderRandomSpeechTime();
                }
                if (ParentClass.QuestStage == QUEST_STAGE_NONE) {
                    TT;
                    bool hero_spoken = false;
                    while (!hero_spoken) {
                        NSF;
                        TT;
                        if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 3.0f)) {
                            TT;
                            if (!ParentClass.GreetedHero) {
                                TE_LINE("TEXT_QST_053_GREETING")
                                ParentClass.GreetedHero = true;
                            }
                            Game.EntityForceToLookAtThing(Me, Game.GetHero());
                            while (!hero_spoken) {
                                NSF;
                                TT;
                                if (ParentClass.ExpressionDetectedFollow) {
                                    TT;
                                    if (ParentClass.TraderExpressionDetectTimer == 0) {
                                        TT;
                                        TE_LINE("TEXT_QST_053_HASTY1")
                                    }
                                    ParentClass.ForceDisableFollow(Me);
                                }
                                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                                    TT;
                                    hero_spoken = true;
                                } else if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), 5.0f)) {
                                    TT;
                                    TE_RELEASE
                                    break;
                                }
                            }
                            TT;
                            Game.EntityForceToLookAtNothing(Me);
                        }
                    }
                    TT;
                    ParentClass.QuestStage = QUEST_STAGE_SETUP;
                } else if (ParentClass.QuestStage == QUEST_STAGE_SETUP) {
                    TT;
                    if (!ParentClass.TraderIntroDone) {
                        TT;
                        TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                            Game.StartMovieSequence("", speech_movie);
                            {
                                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                                TE_PAUSED_SAY(lineIntro01, "TEXT_QST_053_INTRO_01")
                                TE_PAUSED_SAY(lineIntro02, "TEXT_QST_053_INTRO_02")
                                TE_PAUSED_SAY(lineIntro03, "TEXT_QST_053_INTRO_03")
                                TE_PAUSED_SAY(lineIntro04, "TEXT_QST_053_INTRO_04")
                                TE_PAUSED_START(introStart, SCRIPT_AI_PRIORITY_HIGH)
                                ParentClass.TraderIntroDone = true;
                            }
                            goto introComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            TE_CANCEL_TASK(lineIntro01)
                            TE_CANCEL_TASK(lineIntro02)
                            TE_CANCEL_TASK(lineIntro03)
                            TE_CANCEL_TASK(lineIntro04)
                            TE_CANCEL_TASK(introStart)
                            introComplete: ;
                        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    TE_START(SCRIPT_AI_PRIORITY_HIGH) {
                        CTimer timer_var;
                        timer_var = 5;
                        while (true) {
                            NSF;
                            TT;
                            if (ParentClass.ExpressionDetectedFollow) {
                                TT;
                                if (ParentClass.TraderExpressionDetectTimer == 0) {
                                    TT;
                                    TE_LINE("TEXT_QST_053_HASTY2")
                                }
                                ParentClass.ForceDisableFollow(Me);
                            }
                            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                                TT;
                                Game.GiveHeroYesNoQuestion("TEXT_QST_053_QUEST_ON_QUESTION",
                                                           "TEXT_OBJECT_HERO_ANSWER_YES",
                                                           "TEXT_OBJECT_HERO_ANSWER_NO", "", true);
                                long YNQAnswer;
                                while (!((YNQAnswer = Game.MsgIsQuestionAnsweredYesOrNo()) >= 0)) {
                                    NSF;
                                    TT;
                                }
                                TT;
                                if (YNQAnswer == 1) {
                                    TT;
                                    break;
                                }
                            }
                            if (timer_var == 0) {
                                TT;
                                TE_RELEASE
                            }
                        }
                        TT;
                    }
                    if (!ParentClass.DoneExpressions) {
                        TT;
                        TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                            Game.StartMovieSequence("", speech_movie);
                            {
                                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                TE_PAUSED_SAY(lineIntro05, "TEXT_QST_053_INTRO_05")
                                TE_PAUSED_SAY(linePlan01, "TEXT_QST_053_PLAN_01")
                                TE_PAUSED_SAY(linePlan02, "TEXT_QST_053_PLAN_02")
                                TE_PAUSED_SAY(linePlan03, "TEXT_QST_053_PLAN_03")
                                TE_PAUSED_SAY(linePlan04, "TEXT_QST_053_PLAN_04")
                                TE_PAUSED_SAY(linePlan05, "TEXT_QST_053_PLAN_05")
                                ParentClass.ResetTraderRandomSpeechTime();
                                Game.GiveHeroGold(pGlobalScriptDef->EscortTraderRewardDownpayment);
                                Game.EntityGiveGold(Me, -pGlobalScriptDef->EscortTraderRewardDownpayment);
                                Game.GiveHeroQuestCardDirectly("OBJECT_QUEST_ORCHARD_FARM_ESCORT",
                                                               Game.GetActiveQuestName(), true);
                                Game.SetQuestCardObjective(Game.GetActiveQuestName(),
                                                           "TEXT_QUEST_ORCHARD_FARM_ESCORT_OBJECTIVE_02",
                                                           "OrchardFarm", "Greatwood");
                                Game.EntitySetAsAllowedToFollowHero(Me, true);
                                Game.EntityStopFollowing(Me);
                                ParentClass.HiredByTrader = true;
                                ParentClass.RegionChangeDetected = false;
                                ParentClass.DoneExpressions = true;
                                TE_RELEASE
                            }
                            goto planComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            TE_CANCEL_TASK(lineIntro05)
                            TE_CANCEL_TASK(linePlan01)
                            TE_CANCEL_TASK(linePlan02)
                            TE_CANCEL_TASK(linePlan03)
                            TE_CANCEL_TASK(linePlan04)
                            TE_CANCEL_TASK(linePlan05)
                            planComplete: ;
                        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    while (!ParentClass.TraderFollowing) {
                        NSF;
                        TT;
                        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                            TT;
                            TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                Game.StartMovieSequence("", speech_movie);
                                {
                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                    TE_PAUSED_SAY(lineWaiting01, "TEXT_QST_053_WAITING_01")
                                    TE_RELEASE
                                    ParentClass.ResetTraderRandomSpeechTime();
                                }
                                goto waitingComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                TE_CANCEL_TASK(lineWaiting01)
                                waitingComplete: ;
                            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        }
                        if (ParentClass.ExpressionDetectedFollow) {
                            TT;
                            TE_LINE("TEXT_QST_053_FOLLOW")
                            if (!ParentClass.AddedQuestInfo) {
                                TT;
                                ParentClass.TraderHealthBarID = Game.AddQuestInfoBarHealth(
                                    Me, CRGBColour(0, 255, 0, 255), "HUD_QUEST_ICON_TRADER", 1.0f);
                                ParentClass.TraderInitialHealth = Game.GetHealth(Me);
                                Game.DisplayQuestInfo(true);
                                ParentClass.AddedQuestInfo = true;
                            }
                            ParentClass.ExpressionEnableFollow(Me, seh_me);
                            ParentClass.ResetTraderRandomSpeechTime();
                        }
                    }
                    TT;
                } else if (ParentClass.QuestStage == QUEST_STAGE_HIRED_FOLLOWING) {
                    TT;
                    if (ParentClass.TraderFollowing) {
                        TT;
                        regionExit = Game.GetNearestWithDefName(Game.GetHero(), "REGION_EXIT_POINT");
                        distanceHeroToTrader = GetDistanceBetweenThings(Me, Game.GetHero());
                        distanceHeroToExit = GetDistanceBetweenThings(Game.GetHero(), regionExit);
                        TE_CONV
                        if (distanceHeroToExit < pGlobalScriptDef->EscortTraderRegionExitWait &&
                            distanceHeroToTrader > pGlobalScriptDef->EscortTraderRegionExitDist &&
                            TraderProximityTimer == 0) {
                            TT;
                            TE_ADD("TEXT_QST_053_EXIT_PROXIMITY_WARNING")
                            TraderProximityTimer = pGlobalScriptDef->EscortTraderProximityTimer;
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else if (distanceHeroToExit < pGlobalScriptDef->EscortTraderRegionExitStop &&
                                   distanceHeroToTrader > pGlobalScriptDef->EscortTraderRegionExitDist) {
                            TT;
                            TE_ADD("TEXT_QST_053_EXIT_PROXIMITY_DETACH")
                            ParentClass.ForceEnableWait(Me);
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else if (distanceHeroToTrader > pGlobalScriptDef->EscortTraderFollowProximity1 &&
                                   TraderProximityTimer == 0) {
                            TT;
                            TE_ADD("TEXT_QST_053_PROXIMITY_WARNING")
                            TraderProximityTimer = pGlobalScriptDef->EscortTraderProximityTimer;
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else if (distanceHeroToTrader > pGlobalScriptDef->EscortTraderFollowProximity2) {
                            TT;
                            TE_ADD("TEXT_QST_053_PROXIMITY_DETACH")
                            ParentClass.ForceEnableWait(Me);
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else {
                            TT;
                            if (ParentClass.ExpressionDetectedWait) {
                                TT;
                                TE_ADD("TEXT_QST_053_WAIT_01")
                                ParentClass.ExpressionEnableWait(Me, seh_me);
                                ParentClass.ResetTraderRandomSpeechTime();
                            }
                        }
                    }
                    if (ParentClass.RegionChangeDetected) {
                        TT;
                        TE_CONV
                        if (ParentClass.TraderFollowing) {
                            TT;
                            if (ParentClass.TheBlackGateIsClosed) {
                                TT;
                                TE_ADD("TEXT_QST_053_FOUND")
                                ParentClass.TheBlackGateIsClosed = false;
                                ParentClass.GoneWrongWay = false;
                                ParentClass.ResetTraderRandomSpeechTime();
                            } else if (ParentClass.TravellingWrongPath()) {
                                TT;
                                if (ParentClass.GoneWrongWay) {
                                    TT;
                                    ParentClass.TotallyLost = true;
                                } else {
                                    TT;
                                    TE_ADD("TEXT_QST_053_LOST")
                                    TE_ADD("TEXT_QST_053_LOST_DETACH")
                                    ParentClass.ForceEnableWait(Me);
                                    ParentClass.GoneWrongWay = true;
                                    ParentClass.ResetTraderRandomSpeechTime();
                                }
                            } else if (ParentClass.InFinalRegion()) {
                                TT;
                                NSF;
                                TT;
                                ParentClass.GoneWrongWay = false;
                                CScriptThing FarmDoors = Game.GetThingWithScriptName("FarmRearEntrance");
                                CScriptThing OR_GoodHSP = Game.GetThingWithScriptName("OrchardFarmGoodHSP");
                                CScriptThing OR_EvilHSP = Game.GetThingWithScriptName("OrchardFarmEvilHSP");
                                bool inThroughTheBackDoor = GetDistanceBetweenThings(OR_EvilHSP, Game.GetHero()) <
                                                            GetDistanceBetweenThings(OR_GoodHSP, Game.GetHero());
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                CScriptThing teleportHero;
                                CScriptThing teleportTrader;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                if (inThroughTheBackDoor) {
                                    TT;
                                    teleportHero = Game.GetThingWithScriptName("M_ET_BlackGateHero");
                                    teleportTrader = Game.GetThingWithScriptName("M_ET_BlackGateTrader");
                                } else {
                                    TT;
                                    teleportHero = Game.GetThingWithScriptName("M_ET_FrontDoorHero");
                                    teleportTrader = Game.GetThingWithScriptName("M_ET_FrontDoorTrader");
                                }
                                Game.EntityTeleportToThing(Me, teleportTrader, false);
                                Game.EntityTeleportToThing(Game.GetHero(), teleportHero, false);
                                NSF;
                                TT;
                                NSF;
                                TT;
                                Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                                NSF;
                                TT;
                                NSF;
                                TT;
                                Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
                                NSF;
                                TT;
                                NSF;
                                TT;
                                if (inThroughTheBackDoor && FarmDoors.IsAlive()) {
                                    TT;
                                    TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                        CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                        Game.StartMovieSequence("", speech_movie);
                                        {
                                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                            TE_PAUSED_SAY(lineTheBlackGateIsClosed, "TEXT_QST_053_THE_BLACK_GATE_IS_CLOSED")
                                            TE_RELEASE
                                            ParentClass.TheBlackGateIsClosed = true;
                                            Game.MiniMapAllowRouteBetweenRegions("GreatwoodEntrance", "OrchardFarm",
                                                                                 false);
                                        }
                                        goto gateComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                        TE_CANCEL_TASK(lineTheBlackGateIsClosed)
                                        gateComplete: ;
                                    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                } else {
                                    TT;
                                    if (!ParentClass.TraderAtDestination) {
                                        TT;
                                        CScriptThing door = Game.GetThingWithScriptName("OFFarmhouseDoor");
                                        bool closeDoor = false;
                                        if (door.IsAlive() && !door.IsOpenDoor()) {
                                            TT;
                                            Game.OpenDoor(door);
                                            closeDoor = true;
                                        }
                                        Game.MiniMapRemoveMarker(Me);
                                        ParentClass.TraderFollowing = false;
                                        Game.RemoveQuestInfoElement(ParentClass.TraderHealthBarID);
                                        ParentClass.ForceDisableFollow(Me);
                                        if (!ParentClass.TraderDeparted) {
                                            TT;
                                            long reward;
                                            EscortTraderSuccessType success = ParentClass.GetSuccessType(Me);
                                            Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                                            TE_START(SCRIPT_AI_PRIORITY_HIGHEST)
                                            if (success == ET_SUCCESS_TYPE_PERFECT) {
                                                TT;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                Game.StartMovieSequence("", speech_movie);
                                                {
                                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                                    TE_PAUSED_SAY(lineSuccessPerfect01, "TEXT_QST_053_SUCCESS_PERFECT_01")
                                                    TE_PAUSED_SAY(lineSuccessPerfect02, "TEXT_QST_053_SUCCESS_PERFECT_02")
                                                    reward = pGlobalScriptDef->EscortTraderRewardDownpayment * 3;
                                                    Game.GiveHeroGold(reward);
                                                    Game.EntityGiveGold(Me, -reward);
                                                    Game.GiveHeroObject(ParentClass.BonusObject, -1, false);
                                                    Game.RemoveItemFromContainer(Me, ParentClass.BonusObject);
                                                }
                                                goto perfectComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                TE_CANCEL_TASK(lineSuccessPerfect01)
                                                TE_CANCEL_TASK(lineSuccessPerfect02)
                                                perfectComplete: ;
                                            } else if (success == ET_SUCCESS_TYPE_HIGH) {
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                TT;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                Game.StartMovieSequence("", speech_movie);
                                                {
                                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                                    TE_PAUSED_SAY(lineSuccessHigh01, "TEXT_QST_053_SUCCESS_HIGH_01")
                                                    TE_PAUSED_SAY(lineSuccessHigh02, "TEXT_QST_053_SUCCESS_HIGH_02")
                                                    reward = pGlobalScriptDef->EscortTraderRewardDownpayment * 2;
                                                    Game.GiveHeroGold(reward);
                                                    Game.EntityGiveGold(Me, -reward);
                                                }
                                                goto highComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                TE_CANCEL_TASK(lineSuccessHigh01)
                                                TE_CANCEL_TASK(lineSuccessHigh02)
                                                highComplete: ;
                                            } else if (success == ET_SUCCESS_TYPE_MEDIUM) {
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                TT;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                Game.StartMovieSequence("", speech_movie);
                                                {
                                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                                    TE_PAUSED_SAY(lineSuccessMedium01, "TEXT_QST_053_SUCCESS_MEDIUM_01")
                                                    TE_PAUSED_SAY(lineSuccessMedium02, "TEXT_QST_053_SUCCESS_MEDIUM_02")
                                                    reward = pGlobalScriptDef->EscortTraderRewardDownpayment;
                                                    Game.GiveHeroGold(reward);
                                                    Game.EntityGiveGold(Me, -reward);
                                                }
                                                goto mediumComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                TE_CANCEL_TASK(lineSuccessMedium01)
                                                TE_CANCEL_TASK(lineSuccessMedium02)
                                                mediumComplete: ;
                                            } else if (success == ET_SUCCESS_TYPE_LOW) {
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                TT;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                Game.StartMovieSequence("", speech_movie);
                                                {
                                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                                    TE_PAUSED_SAY(lineSuccessLow01, "TEXT_QST_053_SUCCESS_LOW_01")
                                                    TE_PAUSED_SAY(lineSuccessLow02, "TEXT_QST_053_SUCCESS_LOW_02")
                                                }
                                                goto lowComplete;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                                TE_CANCEL_TASK(lineSuccessLow01)
                                                TE_CANCEL_TASK(lineSuccessLow02)
                                                lowComplete: ;
                                            } else {
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                                TT;
                                                // The original checked build reports an invalid success category here.
                                            }
                                            TE_START(SCRIPT_AI_PRIORITY_HIGH)
                                            ParentClass.TraderDeparted = true;
                                        }
                                        ParentClass.MissionSucceeded = true;
                                        TE_START(SCRIPT_AI_PRIORITY_HIGHEST)
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                        while (!door.IsOpenDoor()) {
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                            NSF;
                                            TT;
                                        }
                                        TT;
                                        CScriptThing exit = Game.GetThingWithScriptName("M_TraderExit");
                                        FABLE_RETAIL_ASSERT(exit.IsAlive());
                                        Game.SetThingPersistent(Me, false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                        seh_me.MoveToPosition(exit.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                        while (!IsDistanceBetweenThingsUnder(Me, exit, 3.0f)) {
                                            NSF;
                                            TT;
                                        }
                                        TT;
                                        ParentClass.TraderAtDestination = true;
                                        FadeOutAndKillEntity(Me, 1.0f, true, true);
                                        if (closeDoor) {
                                            TT;
                                            Game.CloseDoor(door);
                                        }
                                        return;
                                    }
                                }
                            } else {
                                TT;
                                TE_ADD("TEXT_QST_053_FOUND")
                                ParentClass.GoneWrongWay = false;
                                ParentClass.ResetTraderRandomSpeechTime();
                            }
                        }
                        ParentClass.RegionChangeDetected = false;
                    }
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        TT;
                        TE_LINE("TEXT_QST_053_REMINDER")
                        ParentClass.ResetTraderRandomSpeechTime();
                    }
                } else if (ParentClass.QuestStage == QUEST_STAGE_HIRED_WAITING) {
                    TT;
                    if (ParentClass.ExpressionDetectedFollow) {
                        TT;
                        TE_LINE("TEXT_QST_053_FOLLOW")
                        ParentClass.ExpressionEnableFollow(Me, seh_me);
                        ParentClass.ResetTraderRandomSpeechTime();
                    }
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        TT;
                        TE_LINE("TEXT_QST_053_WAIT_02")
                        ParentClass.ResetTraderRandomSpeechTime();
                    }
                }
            }
        TT;
        while (true) {
            NSF;
            TT;
        }
        TT;
    }

#elif defined(FABLE_RETAIL_ESCORT_TRADER_MAIN_PASS33)
    virtual void Main() {
        TRetVoid _Fail_Val;
        SetPredicate(CIsThingAlive(Me) && CIsThingAlive(Game.GetHero()));
        NSF;
        TT;
        CScriptGameResourceObjectScriptedThingBase seh_me;
        CTimer TraderProximityTimer;
        CScriptThing regionExit;
        float distanceHeroToTrader = 0.0f;
        float distanceHeroToExit = 0.0f;
        TraderProximityTimer = 0;
        if (!ParentClass.AddedBonusObject) {
            TT;
            ParentClass.AddedBonusObject = true;
            if ((unsigned long)GetMasterData()->OrchardFarmTraderEscortCounter >=
                pGlobalScriptDef->EscortTraderRewardObjectPerfect.size()) {
                TT;
                long idx = rand() % pGlobalScriptDef->EscortTraderRewardObjectPerfect.size();
                FABLE_RETAIL_ASSERT(idx < SCRIPT_DEF_VARIABLE(EscortTraderRewardObjectPerfect).size());
                ParentClass.BonusObject = pGlobalScriptDef->EscortTraderRewardObjectPerfect[idx];
                Game.AddItemToContainer(Me, ParentClass.BonusObject);
            } else {
                TT;
                FABLE_RETAIL_ASSERT(GetMasterData()->OrchardFarmTraderEscortCounter >= 0);
                ParentClass.BonusObject =
                    pGlobalScriptDef
                        ->EscortTraderRewardObjectPerfect[GetMasterData()->OrchardFarmTraderEscortCounter];
                Game.AddItemToContainer(Me, ParentClass.BonusObject);
            }
        }
        Game.EntityGiveGold(Me, pGlobalScriptDef->EscortTraderRewardDownpayment * 4);
        if (ParentClass.HiredByTrader) {
            TT;
            Game.EntityGiveGold(Me, -pGlobalScriptDef->EscortTraderRewardDownpayment);
            Game.EntitySetAsAllowedToFollowHero(Me, true);
        }
        if (ParentClass.QuestStage == QUEST_STAGE_HIRED_FOLLOWING) {
            TT;
            ParentClass.ExpressionEnableFollow(Me, seh_me);
        }
        if (false) {
        } else
            for (;; NSF) {
                TT;
                if (ParentClass.TotallyLost) {
                    TT;
                    ParentClass.ForceDisableFollow(Me);
                    TE_MOVIE
                    Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                    NSF;
                    TT;
                    NSF;
                    TT;
                    Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
                    NSF;
                    TT;
                    NSF;
                    TT;
                    TE_START(SCRIPT_AI_PRIORITY_HIGHEST)
                    TE_SAY("TEXT_QST_053_TOTALLY_LOST")
                    Game.GiveHeroRenownPoints(pGlobalScriptDef->EscortTraderFailureRenown);
                    CScriptThing Exit = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
                    if (Exit.IsAlive()) {
                        TT;
                        if (seh_me.IsValid()) {
                            TT;
                            seh_me.MoveToPosition(Exit.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
                        }
                        while (!IsDistanceBetweenThingsUnder(Me, Exit, 2.0f)) {
                            NSF;
                            TT;
                        }
                        TT;
                        FadeOutAndKillEntity(Me, 1.0f, true, true);
                        ParentClass.TraderDepartedLost = true;
                    }
                }
                if (ParentClass.TraderRandomSpeechTimer == 0 &&
                    ParentClass.GetTraderRandomSpeechEnabled()) {
                    TT;
                    CCharString randomSpeech = GetRandomSpeech();
                    TE_LINE(randomSpeech)
                    ParentClass.ResetTraderRandomSpeechTime();
                }
                if (ParentClass.TraderHit && ParentClass.QuestStage != QUEST_STAGE_NONE &&
                    ParentClass.TraderHitDetectTimer == 0) {
                    TT;
                    TE_LINE("TEXT_QST_053_HIT")
                    ParentClass.TraderHit = false;
                    ParentClass.TraderHitDetectTimer = pGlobalScriptDef->EscortTraderHitDetectTimer;
                    ParentClass.ResetTraderRandomSpeechTime();
                }
                if (ParentClass.QuestStage == QUEST_STAGE_NONE) {
                    TT;
                    bool hero_spoken = false;
                    while (!hero_spoken) {
                        NSF;
                        TT;
                        if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 3.0f)) {
                            TT;
                            if (!ParentClass.GreetedHero) {
                                TE_LINE("TEXT_QST_053_GREETING")
                                ParentClass.GreetedHero = true;
                            }
                            Game.EntityForceToLookAtThing(Me, Game.GetHero());
                            while (!hero_spoken) {
                                NSF;
                                TT;
                                if (ParentClass.ExpressionDetectedFollow) {
                                    TT;
                                    if (ParentClass.TraderExpressionDetectTimer == 0) {
                                        TT;
                                        TE_LINE("TEXT_QST_053_HASTY1")
                                    }
                                    ParentClass.ForceDisableFollow(Me);
                                }
                                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                                    TT;
                                    hero_spoken = true;
                                } else if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), 5.0f)) {
                                    TT;
                                    TE_RELEASE
                                    break;
                                }
                            }
                            TT;
                            Game.EntityForceToLookAtNothing(Me);
                        }
                    }
                    TT;
                    ParentClass.QuestStage = QUEST_STAGE_SETUP;
                } else if (ParentClass.QuestStage == QUEST_STAGE_SETUP) {
                    TT;
                    if (!ParentClass.TraderIntroDone) {
                        TT;
                        TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
                            TE_MOVIE
                            Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                            TE_SAY("TEXT_QST_053_INTRO_01")
                            TE_SAY("TEXT_QST_053_INTRO_02")
                            TE_SAY("TEXT_QST_053_INTRO_03")
                            TE_SAY("TEXT_QST_053_INTRO_04")
                            TE_START(SCRIPT_AI_PRIORITY_HIGH)
                            ParentClass.TraderIntroDone = true;
                        }
                    }
                    TE_START(SCRIPT_AI_PRIORITY_HIGH) {
                        CTimer timer_var;
                        timer_var = 5;
                        while (true) {
                            NSF;
                            TT;
                            if (ParentClass.ExpressionDetectedFollow) {
                                TT;
                                if (ParentClass.TraderExpressionDetectTimer == 0) {
                                    TT;
                                    TE_LINE("TEXT_QST_053_HASTY2")
                                }
                                ParentClass.ForceDisableFollow(Me);
                            }
                            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                                TT;
                                Game.GiveHeroYesNoQuestion("TEXT_QST_053_QUEST_ON_QUESTION",
                                                           "TEXT_OBJECT_HERO_ANSWER_YES",
                                                           "TEXT_OBJECT_HERO_ANSWER_NO", "", true);
                                long YNQAnswer;
                                while (!((YNQAnswer = Game.MsgIsQuestionAnsweredYesOrNo()) >= 0)) {
                                    NSF;
                                    TT;
                                }
                                TT;
                                if (YNQAnswer == 1) {
                                    TT;
                                    break;
                                }
                            }
                            if (timer_var == 0) {
                                TT;
                                TE_RELEASE
                            }
                        }
                        TT;
                    }
                    if (!ParentClass.DoneExpressions) {
                        TT;
                        TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
                            TE_MOVIE
                            TE_SAY("TEXT_QST_053_INTRO_05")
                            TE_SAY("TEXT_QST_053_PLAN_01")
                            TE_SAY("TEXT_QST_053_PLAN_02")
                            TE_SAY("TEXT_QST_053_PLAN_03")
                            TE_SAY("TEXT_QST_053_PLAN_04")
                            TE_SAY("TEXT_QST_053_PLAN_05")
                            ParentClass.ResetTraderRandomSpeechTime();
                            Game.GiveHeroGold(pGlobalScriptDef->EscortTraderRewardDownpayment);
                            Game.EntityGiveGold(Me, -pGlobalScriptDef->EscortTraderRewardDownpayment);
                            Game.GiveHeroQuestCardDirectly("OBJECT_QUEST_ORCHARD_FARM_ESCORT",
                                                           Game.GetActiveQuestName(), true);
                            Game.SetQuestCardObjective(Game.GetActiveQuestName(),
                                                       "TEXT_QUEST_ORCHARD_FARM_ESCORT_OBJECTIVE_02",
                                                       "OrchardFarm", "Greatwood");
                            Game.EntitySetAsAllowedToFollowHero(Me, true);
                            Game.EntityStopFollowing(Me);
                            ParentClass.HiredByTrader = true;
                            ParentClass.RegionChangeDetected = false;
                            ParentClass.DoneExpressions = true;
                            TE_RELEASE
                        }
                    }
                    while (!ParentClass.TraderFollowing) {
                        NSF;
                        TT;
                        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                            TT;
                            TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
                                TE_MOVIE
                                TE_SAY("TEXT_QST_053_WAITING_01")
                                TE_RELEASE
                                ParentClass.ResetTraderRandomSpeechTime();
                            }
                        }
                        if (ParentClass.ExpressionDetectedFollow) {
                            TT;
                            TE_LINE("TEXT_QST_053_FOLLOW")
                            if (!ParentClass.AddedQuestInfo) {
                                TT;
                                ParentClass.TraderHealthBarID = Game.AddQuestInfoBarHealth(
                                    Me, CRGBColour(0, 255, 0, 255), "HUD_QUEST_ICON_TRADER", 1.0f);
                                ParentClass.TraderInitialHealth = Game.GetHealth(Me);
                                Game.DisplayQuestInfo(true);
                                ParentClass.AddedQuestInfo = true;
                            }
                            ParentClass.ExpressionEnableFollow(Me, seh_me);
                            ParentClass.ResetTraderRandomSpeechTime();
                        }
                    }
                    TT;
                } else if (ParentClass.QuestStage == QUEST_STAGE_HIRED_FOLLOWING) {
                    TT;
                    if (ParentClass.TraderFollowing) {
                        TT;
                        regionExit = Game.GetNearestWithDefName(Game.GetHero(), "REGION_EXIT_POINT");
                        distanceHeroToTrader = GetDistanceBetweenThings(Me, Game.GetHero());
                        distanceHeroToExit = GetDistanceBetweenThings(Game.GetHero(), regionExit);
                        TE_CONV
                        if (distanceHeroToExit < pGlobalScriptDef->EscortTraderRegionExitWait &&
                            distanceHeroToTrader > pGlobalScriptDef->EscortTraderRegionExitDist &&
                            TraderProximityTimer == 0) {
                            TT;
                            TE_ADD("TEXT_QST_053_EXIT_PROXIMITY_WARNING")
                            TraderProximityTimer = pGlobalScriptDef->EscortTraderProximityTimer;
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else if (distanceHeroToExit < pGlobalScriptDef->EscortTraderRegionExitStop &&
                                   distanceHeroToTrader > pGlobalScriptDef->EscortTraderRegionExitDist) {
                            TT;
                            TE_ADD("TEXT_QST_053_EXIT_PROXIMITY_DETACH")
                            ParentClass.ForceEnableWait(Me);
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else if (distanceHeroToTrader > pGlobalScriptDef->EscortTraderFollowProximity1 &&
                                   TraderProximityTimer == 0) {
                            TT;
                            TE_ADD("TEXT_QST_053_PROXIMITY_WARNING")
                            TraderProximityTimer = pGlobalScriptDef->EscortTraderProximityTimer;
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else if (distanceHeroToTrader > pGlobalScriptDef->EscortTraderFollowProximity2) {
                            TT;
                            TE_ADD("TEXT_QST_053_PROXIMITY_DETACH")
                            ParentClass.ForceEnableWait(Me);
                            ParentClass.ResetTraderRandomSpeechTime();
                        } else {
                            TT;
                            if (ParentClass.ExpressionDetectedWait) {
                                TT;
                                TE_ADD("TEXT_QST_053_WAIT_01")
                                ParentClass.ExpressionEnableWait(Me, seh_me);
                                ParentClass.ResetTraderRandomSpeechTime();
                            }
                        }
                    }
                    if (ParentClass.RegionChangeDetected) {
                        TT;
                        TE_CONV
                        if (ParentClass.TraderFollowing) {
                            TT;
                            if (ParentClass.TheBlackGateIsClosed) {
                                TT;
                                TE_ADD("TEXT_QST_053_FOUND")
                                ParentClass.TheBlackGateIsClosed = false;
                                ParentClass.GoneWrongWay = false;
                                ParentClass.ResetTraderRandomSpeechTime();
                            } else if (ParentClass.TravellingWrongPath()) {
                                TT;
                                if (ParentClass.GoneWrongWay) {
                                    TT;
                                    ParentClass.TotallyLost = true;
                                } else {
                                    TT;
                                    TE_ADD("TEXT_QST_053_LOST")
                                    TE_ADD("TEXT_QST_053_LOST_DETACH")
                                    ParentClass.ForceEnableWait(Me);
                                    ParentClass.GoneWrongWay = true;
                                    ParentClass.ResetTraderRandomSpeechTime();
                                }
                            } else if (ParentClass.InFinalRegion()) {
                                TT;
                                NSF;
                                TT;
                                ParentClass.GoneWrongWay = false;
                                CScriptThing FarmDoors = Game.GetThingWithScriptName("FarmRearEntrance");
                                CScriptThing OR_GoodHSP = Game.GetThingWithScriptName("OrchardFarmGoodHSP");
                                CScriptThing OR_EvilHSP = Game.GetThingWithScriptName("OrchardFarmEvilHSP");
                                bool inThroughTheBackDoor = GetDistanceBetweenThings(OR_EvilHSP, Game.GetHero()) <
                                                            GetDistanceBetweenThings(OR_GoodHSP, Game.GetHero());
                                CScriptThing teleportHero;
                                CScriptThing teleportTrader;
                                if (inThroughTheBackDoor) {
                                    TT;
                                    teleportHero = Game.GetThingWithScriptName("M_ET_BlackGateHero");
                                    teleportTrader = Game.GetThingWithScriptName("M_ET_BlackGateTrader");
                                } else {
                                    TT;
                                    teleportHero = Game.GetThingWithScriptName("M_ET_FrontDoorHero");
                                    teleportTrader = Game.GetThingWithScriptName("M_ET_FrontDoorTrader");
                                }
                                Game.EntityTeleportToThing(Me, teleportTrader, false);
                                Game.EntityTeleportToThing(Game.GetHero(), teleportHero, false);
                                NSF;
                                TT;
                                NSF;
                                TT;
                                Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                                NSF;
                                TT;
                                NSF;
                                TT;
                                Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
                                NSF;
                                TT;
                                NSF;
                                TT;
                                if (inThroughTheBackDoor && FarmDoors.IsAlive()) {
                                    TT;
                                    TE_START(SCRIPT_AI_PRIORITY_HIGHEST) {
                                        TE_MOVIE
                                        TE_SAY("TEXT_QST_053_THE_BLACK_GATE_IS_CLOSED")
                                        TE_RELEASE
                                        ParentClass.TheBlackGateIsClosed = true;
                                        Game.MiniMapAllowRouteBetweenRegions("GreatwoodEntrance", "OrchardFarm",
                                                                             false);
                                    }
                                } else {
                                    TT;
                                    if (!ParentClass.TraderAtDestination) {
                                        TT;
                                        CScriptThing door = Game.GetThingWithScriptName("OFFarmhouseDoor");
                                        bool closeDoor = false;
                                        if (door.IsAlive() && !door.IsOpenDoor()) {
                                            TT;
                                            Game.OpenDoor(door);
                                            closeDoor = true;
                                        }
                                        Game.MiniMapRemoveMarker(Me);
                                        ParentClass.TraderFollowing = false;
                                        Game.RemoveQuestInfoElement(ParentClass.TraderHealthBarID);
                                        ParentClass.ForceDisableFollow(Me);
                                        if (!ParentClass.TraderDeparted) {
                                            TT;
                                            long reward;
                                            EscortTraderSuccessType success = ParentClass.GetSuccessType(Me);
                                            Game.EntitySetFacingAngleTowardsThing(Game.GetHero(), Me, false);
                                            TE_START(SCRIPT_AI_PRIORITY_HIGHEST)
                                            if (success == ET_SUCCESS_TYPE_PERFECT) {
                                                TT;
                                                TE_MOVIE
                                                TE_SAY("TEXT_QST_053_SUCCESS_PERFECT_01")
                                                TE_SAY("TEXT_QST_053_SUCCESS_PERFECT_02")
                                                reward = pGlobalScriptDef->EscortTraderRewardDownpayment * 3;
                                                Game.GiveHeroGold(reward);
                                                Game.EntityGiveGold(Me, -reward);
                                                Game.GiveHeroObject(ParentClass.BonusObject, -1, false);
                                                Game.RemoveItemFromContainer(Me, ParentClass.BonusObject);
                                            } else if (success == ET_SUCCESS_TYPE_HIGH) {
                                                TT;
                                                TE_MOVIE
                                                TE_SAY("TEXT_QST_053_SUCCESS_HIGH_01")
                                                TE_SAY("TEXT_QST_053_SUCCESS_HIGH_02")
                                                reward = pGlobalScriptDef->EscortTraderRewardDownpayment * 2;
                                                Game.GiveHeroGold(reward);
                                                Game.EntityGiveGold(Me, -reward);
                                            } else if (success == ET_SUCCESS_TYPE_MEDIUM) {
                                                TT;
                                                TE_MOVIE
                                                TE_SAY("TEXT_QST_053_SUCCESS_MEDIUM_01")
                                                TE_SAY("TEXT_QST_053_SUCCESS_MEDIUM_02")
                                                reward = pGlobalScriptDef->EscortTraderRewardDownpayment;
                                                Game.GiveHeroGold(reward);
                                                Game.EntityGiveGold(Me, -reward);
                                            } else if (success == ET_SUCCESS_TYPE_LOW) {
                                                TT;
                                                TE_MOVIE
                                                TE_SAY("TEXT_QST_053_SUCCESS_LOW_01")
                                                TE_SAY("TEXT_QST_053_SUCCESS_LOW_02")
                                            } else {
                                                TT;
                                                // The original checked build reports an invalid success category here.
                                            }
                                            TE_START(SCRIPT_AI_PRIORITY_HIGH)
                                            ParentClass.TraderDeparted = true;
                                        }
                                        ParentClass.MissionSucceeded = true;
                                        TE_START(SCRIPT_AI_PRIORITY_HIGHEST)
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                        while (!door.IsOpenDoor()) {
                                            NSF;
                                            TT;
                                        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                        TT;
                                        CScriptThing exit = Game.GetThingWithScriptName("M_TraderExit");
                                        FABLE_RETAIL_ASSERT(exit.IsAlive());
                                        Game.SetThingPersistent(Me, false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                                        seh_me.MoveToPosition(exit.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                                        while (!IsDistanceBetweenThingsUnder(Me, exit, 3.0f)) {
                                            NSF;
                                            TT;
                                        }
                                        TT;
                                        ParentClass.TraderAtDestination = true;
                                        FadeOutAndKillEntity(Me, 1.0f, true, true);
                                        if (closeDoor) {
                                            TT;
                                            Game.CloseDoor(door);
                                        }
                                        return;
                                    }
                                }
                            } else {
                                TT;
                                TE_ADD("TEXT_QST_053_FOUND")
                                ParentClass.GoneWrongWay = false;
                                ParentClass.ResetTraderRandomSpeechTime();
                            }
                        }
                        ParentClass.RegionChangeDetected = false;
                    }
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        TT;
                        TE_LINE("TEXT_QST_053_REMINDER")
                        ParentClass.ResetTraderRandomSpeechTime();
                    }
                } else if (ParentClass.QuestStage == QUEST_STAGE_HIRED_WAITING) {
                    TT;
                    if (ParentClass.ExpressionDetectedFollow) {
                        TT;
                        TE_LINE("TEXT_QST_053_FOLLOW")
                        ParentClass.ExpressionEnableFollow(Me, seh_me);
                        ParentClass.ResetTraderRandomSpeechTime();
                    }
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        TT;
                        TE_LINE("TEXT_QST_053_WAIT_02")
                        ParentClass.ResetTraderRandomSpeechTime();
                    }
                }
            }
        TT;
        while (true) {
            NSF;
            TT;
        }
        TT;
    }

#else
    virtual void Main();
#endif
protected:
    CQR_EscortTraderScript& ParentClass;                // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    long lastRandomSpeechFollowIdx1;                    // +0x1c
    long lastRandomSpeechFollowIdx2;                    // +0x20
    long lastRandomSpeechWaitIdx1;                      // +0x24
    long lastRandomSpeechWaitIdx2;                      // +0x28
#ifdef FABLE_RETAIL_CQR_ESCORTTRADERSCRIPT_TRADERTOESCORT
#ifdef FABLE_RETAIL_ESCORT_GET_RANDOM_SPEECH_PASS33
    // Inferred: FableWin register_scripts.obj marks this method inline.
    CCharString GetRandomSpeech()
    {
        CCharString empty;
        CCharString none(empty);
        CCharString speech;
        long index;
        for (;;) {
            if (IsActiveThreadTerminating()) return none;
            if (ParentClass.QuestStage == QUEST_STAGE_HIRED_FOLLOWING) {
                if (IsActiveThreadTerminating()) return none;
                index = rand() % 10;
                if (index != lastRandomSpeechFollowIdx1 && index != lastRandomSpeechFollowIdx2) {
                    if (IsActiveThreadTerminating()) return none;
                    lastRandomSpeechFollowIdx2 = lastRandomSpeechFollowIdx1;
                    lastRandomSpeechFollowIdx1 = index;
                    speech = ParentClass.RandomSpeechFollow[index];
                    break;
                }
            } else if (ParentClass.QuestStage == QUEST_STAGE_HIRED_WAITING) {
                if (IsActiveThreadTerminating()) return none;
                index = rand() % 5;
                if (index != lastRandomSpeechWaitIdx1 && index != lastRandomSpeechWaitIdx2) {
                    if (IsActiveThreadTerminating()) return none;
                    lastRandomSpeechWaitIdx2 = lastRandomSpeechWaitIdx1;
                    lastRandomSpeechWaitIdx1 = index;
                    speech = ParentClass.RandomSpeechWait[index];
                    break;
                }
            }
            Game.NewScriptFrame();
        }
        if (IsActiveThreadTerminating()) return none;
        return speech;
    }
#else
    CCharString GetRandomSpeech();
#endif
#ifdef FABLE_RETAIL_ESCORT_SPEECH_PASS33
    // FableWin module 23, slot 5. The retail override returns immediately.
    virtual void OnPredicateFail() {}
#else
    virtual void OnPredicateFail();
#endif
public:
    CQ_SunnyvaleMasterData* GetMasterData() { return PMasterData; }
#endif
};
}
#endif
#ifdef FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
// Ego_r nested entity layout and both donor Init spellings.
namespace NScript {
class CQR_EscortTraderScript::CAttackingBandit : public CEntityScriptBase {
public:
#ifdef FABLE_RETAIL_ESCORT_SPEECH_PASS33
    CAttackingBandit(CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data))
    {
    }

    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
        CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me)
    {
        return CCountedPointer<CEntityScriptBase>(new CAttackingBandit(parent, data, me));
    }

    virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
#ifdef FABLE_TEST_ESCORT_SPEECH_PASS33
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
        CQR_EscortTraderScript&, CScriptDataBase*, const CScriptThing&);
#endif
    virtual CScriptBase* GetParentScript() const;
#endif
protected:
    CQR_EscortTraderScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    bool Screamed;
#ifdef FABLE_RETAIL_ESCORT_SPEECH_PASS33
    // FableWin module 23, slot 5. The retail override returns immediately.
    virtual void OnPredicateFail() {}
#elif defined(FABLE_TEST_ESCORT_SPEECH_PASS33)
    virtual void OnPredicateFail();
#endif
#ifdef FABLE_RETAIL_ESCORT_SPEECH_PASS33
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        SetPredicate(CIsThingAlive(Me));
        NSF;
        TT;
        CScriptGameResourceObjectScriptedThingBase seh_me;
        TE_START((EScriptAIPriority)3)
        CScriptThing trader = Game.GetThingWithScriptName("TraderToEscort");
        if (trader.IsAlive()) {
            Game.EntitySetThingAsEnemyOfThing(Me, Game.GetHero());
            Game.EntitySetThingAsEnemyOfThing(Me, trader);
            seh_me.FollowThing(trader, 1.0f, true);
            if (!Screamed) {
                TT;
                while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 10.0f)) {
                    NSF;
                    TT;
                }
                TT;
                CCharString laugh("SND_MAN_05_NONSPEECH_AMBUSHLAUGH_0");
                laugh += GFIntToCharString(ParentClass.BanditSpawnCount);
                Game.PlaySoundOnThing(Me, laugh);
                Screamed = true;
                seh_me.StopFollowingThing(Game.GetHero());
            }
            while (trader.IsAlive()) {
                NSF;
                TT;
            }
        }
        TT;
    }
#else
    virtual void Main();
#endif
    virtual void Init();
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQR_EscortTraderScript::CAttackingBandit) == 0x20);
#endif
#endif
