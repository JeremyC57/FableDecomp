#ifndef FABLE_ENGINE_CQ_ARENASCRIPT_H
#define FABLE_ENGINE_CQ_ARENASCRIPT_H
// Original Ego_r TPI11b55/11bed; retail base and vector contraction, owner11c, CCellWhisper1c.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "stlport/fable_containers.h"
class CArenaRoundDef;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_ArenaScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    enum MAIN_ARENA_STATES { MAS_ON_THE_WAY=0, MAS_INTRO_HALL=1, MAS_CELLS_PRE_ARENA_INTRO=2, MAS_CELLS_PRE_ARENA_NORMAL=3, MAS_CELLS_PRE_ARENA_CHAM_CUTSCENE=4, MAS_CELLS_PRE_ARENA_NORMAL_GO=5, MAS_IN_ARENA=6, MAS_CELLS_MID_ARENA=7, MAS_IN_ARENA_WHISPER=8, MAS_OUTRO_HALL=9, MAS_FINISHING=10 };
    CCharString CrowdLoopTags[4][5];
    std::vector<CArenaRoundDef> Rounds;
    long ArenaState;
    long ArenaRound;
    long ArenaRoundWave;
    long GoldMultiplier;
    bool ChamLeaving;
    long GoldTotal;
    bool InHitCutsceneAlready;
    bool NeedBertForSpeech;
    CScriptThing CellsVillage;
    bool PlayerLeaving;
    bool PlayerWon;
    long TotalCreatures[3];
    long ExtraCreatures;
    bool MissionSucceeded;
    bool MissionFailed;
    bool ArenaSpawnNeeded[16];
    long NewCrowdPoints;
    long NewCrowdHappiness;
    long NewCrowdBaseLevel;
    CTimer GlobalCrowdTimer;
    bool FinalBattleCS;
    CScriptThing Whisper;
    bool PauseCrowdChecker;
    bool WhisperNeededForCutscene;
    long StopTimeIndex;
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
    virtual void OnPersist(CPersistContext&);
    void InitialiseVariables();
    void GivePrizeFund();
    void CrowdChecker();
    CCharString GetEndRoundQuestion();
    EMusicSetType GetFanfareMusic(int);
    void AnimateCrowd();
    void PlayWave();
    void WatchForTermination();
    class CCagedBalverine : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CArenaCellExitGuard : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CWhisperAlly : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CArenaObject : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CArenaSpawn : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CSUMMONED_CREATURE : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CArenaEnemy : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_ARENA_ENEMY_MAIN_PASS33
        // Inferred: register_scripts.obj marks the constructor, factory and Main inline.
        CArenaEnemy(CQ_ArenaScript& parent_class, CScriptDataBase* pmaster_data, const CScriptThing& thing)
            : CEntityScriptBase(parent_class.Game, thing), ParentClass(parent_class)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(pmaster_data);
        }
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript& parent_class, CScriptDataBase* pmaster_data, const CScriptThing& thing)
        {
            return CCountedPointer<CEntityScriptBase>(new CArenaEnemy(parent_class, pmaster_data, thing));
        }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        long HealthBarIndex;
        bool BigCreature;
        long MyCreatureType;
        virtual void Init();
        virtual void OnPredicateFail();
#ifdef FABLE_RETAIL_ARENA_ENEMY_MAIN_PASS33
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            {
                CIsThingConscious filter(Me);
                SetPredicate(filter);
                // Inline-budget: retail calls the complete predicate destructor at 00f1a9c3.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            MyCreatureType = 0;
            for (long i = 0; i < ParentClass.Rounds[ParentClass.ArenaRound].Waves[ParentClass.ArenaRoundWave].NumWaveCreatures; ++i) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (ParentClass.Rounds[ParentClass.ArenaRound].Waves[ParentClass.ArenaRoundWave].Creatures[i].CreatureType == Me.GetDefName()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    MyCreatureType = i;
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.EntitySetInFaction(Me, "FACTION_MONSTERS");
            BigCreature = false;
            if (Me.GetDefName() == "CREATURE_EARTH_TROLL_START_STANDING") {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                HealthBarIndex = Game.AddQuestInfoBarHealth(Me, CRGBColour(255, 255, 0), "HUD_QUEST_ICON_EARTH_TROLL", 1.0f);
                BigCreature = true;
            } else {
                if (Me.GetDefName() == "CREATURE_ROCK_TROLL_START_STANDING") {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    HealthBarIndex = Game.AddQuestInfoBarHealth(Me, CRGBColour(255, 255, 0), "HUD_QUEST_ICON_ROCK_TROLL", 1.0f);
                    BigCreature = true;
                } else {
                    if (Me.GetDefName() == "CREATURE_SCORPION_KING") {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        HealthBarIndex = Game.AddQuestInfoBarHealth(Me, CRGBColour(255, 255, 0), "HUD_QUEST_ICON_SCORPION_KING", 1.0f);
                        BigCreature = true;
                    }
                }
            }
            // Inferred: the first iteration skips NewScriptFrame. Later iterations
            // call it before the termination check. FableWin lines 2669 and 2703.
            for (; true; Game.NewScriptFrame()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Me.MsgIsHitByWithFlourish("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    if (ParentClass.GlobalCrowdTimer.GetTime() <= 0) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        Game.PlayCriteriaSoundOnThing(Game.GetNearestWithScriptName(Game.GetHero(), "ArenaSpawn"), ParentClass.CrowdLoopTags[ParentClass.NewCrowdBaseLevel][3]);
                        ParentClass.GlobalCrowdTimer = 10;
                        ParentClass.NewCrowdPoints += 5;
                    }
                } else if (Me.MsgIsHitByWithDecapitate("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    if (ParentClass.GlobalCrowdTimer.GetTime() <= 8) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        Game.PlayCriteriaSoundOnThing(Game.GetNearestWithScriptName(Game.GetHero(), "ArenaSpawn"), ParentClass.CrowdLoopTags[ParentClass.NewCrowdBaseLevel][3]);
                        ParentClass.GlobalCrowdTimer = 10;
                        ParentClass.NewCrowdPoints += 7;
                    }
                } else {
                    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                        || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        ++ParentClass.NewCrowdPoints;
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                    } else {
                        if (Me.MsgIsHitBy("WhisperAlly") || Me.MsgIsHitByAnySpecialAbilityFrom("WhisperAlly")) {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            Game.GiveThingBestEnemyTarget(Me, Game.GetThingWithScriptName("WhisperAlly"));
                        }
                    }
                }
            }
            // The script generator retains its post-loop check in the debug build.
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();
#endif
    };
    class CArenaCellDoorGuard2 : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool EarlyTalk;
        bool ChamTalk;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
    class CArenaCellDoorGuard : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool EarlyTalk;
        bool ChamTalk;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
    class CCellWhisper : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CShadow : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool EarlyTalk;
        bool ChamTalk;
        long HintNumber;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
    class CNeedle : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool EarlyTalk;
        bool ChamTalk;
        long HintNumber;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
    class CFlick : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool EarlyTalk;
        bool ChamTalk;
        long HintNumber;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
    class CCham : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CRoth : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_ArenaScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_ArenaScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool EarlyTalk;
        bool ChamTalk;
        long HintNumber;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
#ifdef FABLE_RETAIL_CQ_ARENASCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00CFABF0 NScript::CQ_ArenaScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the constructor
    // 0x00CFA660 ??0CQ_ArenaScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb; public,
    // user-declared) and the script factory
    // ?Alloc@CQ_ArenaScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb;
    // public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Declaration and in-class Alloc
    // body only, no layout change.
public:
    CQ_ArenaScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);                // 0x00CFA660
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_ArenaScript(data, game); }
#endif
};
}
FABLE_STATIC_ASSERT_AT(264, sizeof(NScript::CQ_ArenaScript)==0x11c);
FABLE_STATIC_ASSERT_AT(265, sizeof(NScript::CQ_ArenaScript::CCellWhisper)==0x1c);
#endif
