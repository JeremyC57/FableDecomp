#ifndef FABLE_ENGINE_CQ_BREAKSIEGESCRIPT_H
#define FABLE_ENGINE_CQ_BREAKSIEGESCRIPT_H
// PDB Ego_r TPI 0x1165e and retail ctor 00d1cc10: CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>.
// Layout: native base 0x48; fifteen flags 0x48..0x56; ReasonForFailure +0x58; OnPersist keys prove state names.
// Native owner ctor 00d1cc10 and registered factory confirm this layout; donor containers are larger.
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_BreakSiegeScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_BREAK_SIEGE_ORIGINAL_CTOR_PASS31
    CQ_BreakSiegeScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
    void WatchForOpenGates();
    void WatchForWinLoseConditions();
    void WatchForTermination();
    // Original public method: Ego_r TPI0x11650; FableWin name and native00d226e0 ret8.
    void SendBodyguardsToTheRightPlace(CCharString, CCharString);
    bool MissionSucceeded;
    bool MissionFailed;
    bool BanditDemandsKnown;
    bool ChiefRefusesDemands;
    bool BanditLeaderFree;
    bool BanditSiegeStart;
    bool HasFirstWaveAttacked;
    bool StartSecondWave;
    bool BanditsAttackHero;
    bool HeroLetInTown;
    bool GuardFollowingHero;
    bool EndCutsceneStarts;
    bool EndCutsceneDone;
    bool AttackedBanditLeader;
    bool QuestStartScreened;
    long ReasonForFailure;
    class CBanditAttacker : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool HeroHitMe;
    };
    class CBanditFirstWave : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CBanditSiegeLeader : public CEntityScriptBase {
    public:
#if defined(FABLE_RETAIL_SIEGE_LEADER_MAIN_PASS31) || defined(FABLE_RETAIL_SIEGE_LEADER_FACTORY_PASS31)   // FACTORY: ctor + Alloc alone (HP1, row 0x00D1DCC0)
        CBanditSiegeLeader(CQ_BreakSiegeScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript& parent, CScriptDataBase* data, const CScriptThing& me) {
            return CCountedPointer<CEntityScriptBase>(new CBanditSiegeLeader(parent, data, me));
        }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
    private:
#ifdef FABLE_RETAIL_SIEGE_LEADER_MAIN_PASS31
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (!ParentClass.BanditDemandsKnown) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.FadeScreenOutUntilNextCallToFadeScreenIn(0.5f, 0.0f);
                CScriptThing Chief = Game.GetThingWithScriptName("KG_ChiefBreakSiege");
                CScriptThing Guard = Game.GetThingWithScriptName("KG_Sheriff");
                // Inline-budget: the three later scripted resources call the 26-byte constructor at 00D21CAE, 00D21CB7 and 00D21CC3.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                CScriptGameResourceObjectScriptedThingBase seh_chief;
                CScriptGameResourceObjectScriptedThingBase seh_guard;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                Game.StartScriptingEntity(Chief, seh_chief, SCRIPT_AI_PRIORITY_HIGHEST);
                Game.StartScriptingEntity(Guard, seh_guard, SCRIPT_AI_PRIORITY_HIGHEST);
                ParentClass.SendBodyguardsToTheRightPlace("BodyguardTeleportMarker1_BSGIVEN", "BodyguardTeleportMarker2_BSGIVEN");
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                mymap["HERO"] = seh_hero;
                mymap["LEADER"] = seh_me;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                Game.FixMovieSequenceCamera(true);
                RunCutsceneMacro("CS_BREAKSIEGE_GIVEN", mymap, 0, 0, false, true);
                mymap["HERO"] = seh_hero;
                mymap["LEADER"] = seh_me;
                mymap["CHIEF"] = seh_chief;
                mymap["GUARD"] = seh_guard;
                ParentClass.SendBodyguardsToTheRightPlace("BodyguardTeleportMarker1_BSINTRO1", "BodyguardTeleportMarker2_BSINTRO1");
                RunCutsceneMacro("CS_BREAKSIEGE_INTRO", mymap, 0, 0, false, true);
                Game.FixMovieSequenceCamera(false);
                ParentClass.SendBodyguardsToTheRightPlace("BodyguardTeleportMarker1_BSINTRO2", "BodyguardTeleportMarker2_BSINTRO2");
                CScriptThing NoWayToKHG = Game.CreateObjectOnEntity("OBJECT_BANDIT_PALISADES_01", Game.GetThingWithScriptName("M_Blockage"), "Blockage");
                Game.EntityAttachToScript(NoWayToKHG, Game.GetActiveQuestName());
                std::vector<CScriptThing> Teleporters;
                Game.GetAllThingsWithScriptName("TeleportPoint", Teleporters);
                for (long i = 0; i < Teleporters.size(); ++i) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (Teleporters[i].GetDataString() == "KnotholeGlade") {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        Game.SetTeleporterAsActive(Teleporters[i], true);
                        break;
                    }
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (!ParentClass.QuestStartScreened) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.KickOffQuestStartScreen(Game.GetActiveQuestName(), true, false);
                    ParentClass.QuestStartScreened = true;
                }
                ParentClass.HeroLetInTown = true;
                Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_BREAK_SIEGE_OBJECTIVE_02", "KnotholeGlade", "KnotholeGlade");
            }
            if (!ParentClass.QuestStartScreened) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.KickOffQuestStartScreen(Game.GetActiveQuestName(), true, false);
                ParentClass.QuestStartScreened = true;
            }
            ParentClass.BanditDemandsKnown = true;
            seh_me.Release();
            while (!ParentClass.BanditSiegeStart) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            while (!ParentClass.StartSecondWave) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            while (!IsActiveThreadTerminating()) {
                if (!ParentClass.AttackedBanditLeader &&
                    (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                     (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")) ||
                     Me.MsgIsHitBy(""))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    ParentClass.AttackedBanditLeader = true;
                }
                if (ParentClass.MissionSucceeded) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (seh_me.IsValid())
                        seh_me.Release();
                    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    while (!ParentClass.EndCutsceneDone) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.RemoveThing(Me, false, true);
                }
                Game.NewScriptFrame();
            }
        }
#else
#ifdef FABLE_RETAIL_SIEGE_LEADER_DECLS_PASS31
        virtual void Init();
        virtual void OnPredicateFail();
#endif
        virtual void Main();
#endif
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool CloseToHero;
    private:
        bool HeroAttacked;
    };
    class CDisplacedTrader : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        long TimesSpokenTo;
    private:
        CTimer RandomMutteringsDelay;
    };
    class CGuardHoldingBandit : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CGuardToHelpDefend : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool GateGuard;
    private:
        bool FollowingHero;
    private:
        long TimesSpokenTo;
    };
    class CImprisonedBanditLeader : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CKG_ChiefBreakSiege : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CKG_Sheriff : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BreakSiegeScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CQ_BreakSiegeScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool ToldHeroToGatherGuards;
    };
};
}
FABLE_STATIC_ASSERT_AT(161, sizeof(NScript::CQ_BreakSiegeScript) == 0x5c);
#endif
