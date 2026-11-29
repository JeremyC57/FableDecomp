#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_GATE2_GUARD_CTORS_PASS31
// NScript::CQ_BanditCampBossBattleScript::CGate3Guard::Main
// Leaf: ?Main@CGate3Guard@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ
// Flags: none
// Inferred: FableWin register_scripts.obj records the original inline guard, allocator and quest members.
// Pick-any: the 46-byte movie deleting destructor is covered by the AUTH30 comparison.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"

#define FABLE_RETAIL_BANDIT_GATE_THREE_FACTORY_PASS31
#define FABLE_RETAIL_BANDIT_GATE_THREE_BODY_PASS31
#ifndef FABLE_ENGINE_CQ_BANDITCAMPBOSSBATTLESCRIPT_H
#define FABLE_ENGINE_CQ_BANDITCAMPBOSSBATTLESCRIPT_H
// Retail opt-in (chunk 783): NScript::CQ_BanditCampBossBattleScript, new header (no includer before chunk 783).
// Layout: Ego_r.pdb CQ_BanditCampBossBattleScript (struct_layouts_egor.tsv, 132 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48): the flags +0x48..+0x54, KingHealth +0x58, flags +0x5c..+0x65, AngryBanditNeeded +0x68,
// BanditsNeededForCutscene +0x6c, PubGameChatted +0x6d -- the offsets the landed rows read (Init 0x00D03610 writes the flags,
// CCampHostage2::Main 0x00D08790 reads HostagesRescued +0x4e / HostageKilled +0x4f, CGate3Guard::Main 0x00D07490 reads
// Gate3Open +0x4d). Retail methods: ctor 0x00D035E0, Init 0x00D03610, RegisterMain 0x00D03820, WatchForTermination 0x00D04260.
// Nested entity script: only CGate3Guard so far (Ego_r.pdb CGate3Guard, 28 bytes: CEntityScriptBase 0x14, ParentClass +0x14,
// PMasterData +0x18; vtable 0x012C8E9C: 1 Main 0x00D07490, 2 Init 0x00D07410, 3 GetParentScript 0x00D073E0; Alloc 0x00D07340).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, as the Sunnyvale quest scripts (the master-data type reaches no mangled name
// used here). ParentClass is a reference as in the other quest headers (engine/CV_DemonDoorsScript.h, CQ_ArenaScript.h).
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_BanditCampBossBattleScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_BanditCampBossBattleScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_GATE2_GUARD_CTORS_PASS31
    CQ_BanditCampBossBattleScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();                                         // 0x00D03820
    virtual void Main();
    virtual void Init();                                                 // 0x00D03610
    void WatchForTermination();                                          // 0x00D04260
    // Retail opt-in (chunk 787): the spawned thread bodies Main 0x00D038E0 hands to CSpawnedFunc (thread-name literals + Ego_r.pdb
    //   ?<Name>@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ), and the nested entity scripts its bindings allocate (Ego_r.pdb
    //   ?Alloc@<Class>@CQ_BanditCampBossBattleScript@NScript@@SI...); declarations only, no layout change.
    void BanditKingMissionProcess();                                     // 0x00D109F0
    void WatchForBanditCampGates();                                      // 0x00D04770
    void ProcessHostageCutscenes();                                      // 0x00D0FE80
    void CheckForFirstAreaMassacre();                                    // 0x00D0EE70
    void CheckForSecondAreaMassacre();                                   // 0x00D0F640
    void CheckForSecondAreaDoorHelp();                                   // 0x00D043A0
    class CGate2Guard1;                                                  // Alloc 0x00D071F0
    class CBCGameMaster;                                                 // Alloc 0x00D066B0
    class CAssassinMarker;                                               // Alloc 0x00D048C0
    class CAssassin1;                                                    // Alloc 0x00D04990
    class CAssassin2;                                                    // Alloc 0x00D05910
    class CAssassin3;                                                    // Alloc 0x00D05FE0
    class CCampHostage;                                                  // Alloc 0x00D07D20
    class CCampHostage2;                                                 // Alloc 0x00D08670
    class CCampHostageDoor;                                              // Alloc 0x00D08A70
    class CCampHostageGuard;                                             // Alloc 0x00D08E50
    class CBanditForger;                                                 // Alloc 0x00D0C2C0
    class CBanditKing;                                                   // Alloc 0x00D0A700
    class CCROWDBANDITS;                                                 // Alloc 0x00D0B2D0
    bool AttackedOuterGateGuards;                                        // +0x48
    bool AttackedGate2OuterGuard;                                        // +0x49
    bool AttackedGate3OuterGuard;                                        // +0x4a
    bool Gate1Open;                                                      // +0x4b
    bool Gate2Open;                                                      // +0x4c
    bool Gate3Open;                                                      // +0x4d
    bool HostagesRescued;                                                // +0x4e
    bool HostageKilled;                                                  // +0x4f
    bool ItsAllOver;                                                     // +0x50
    bool TheresaFrescoShown;                                             // +0x51
    bool BanditKingFightStarted;                                         // +0x52
    bool BanditKingFightEnded;                                           // +0x53
    bool BanditKingCrowdSpawn;                                           // +0x54
    long KingHealth;                                                     // +0x58 (PDB int)
    bool SpokenToSecondGuard;                                            // +0x5c
    bool MissionSucceeded;                                               // +0x5d
    bool MissionFailed;                                                  // +0x5e
    bool Gate1Passed;                                                    // +0x5f
    bool AssassinsUnderAttack;                                           // +0x60
    bool AssassinCutsceneTriggered;                                      // +0x61
    bool TalkedToAssassin;                                               // +0x62
    bool PlayGuardTooCloseCutscene;                                      // +0x63
    bool TwinBladeKilled;                                                // +0x64
    bool TwinBladeAttacked;                                              // +0x65
    long AngryBanditNeeded;                                              // +0x68
    bool BanditsNeededForCutscene;                                       // +0x6c
    bool PubGameChatted;                                                 // +0x6d
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GATE2GUARD1
    // Retail opt-in (Codex pass 21): both original PDBs, size 0x20; native
    // Alloc 00D071F0 and vtable 012C8E80 prove Main slot 1, Init slot 2.
#ifdef FABLE_RETAIL_BANDIT_CAMP_OPEN_GATE_PASS31
    void OpenGate(float delay, CCharString gate)
    {
        Game.Pause(delay);
        Game.OpenDoor(Game.GetThingWithScriptName(gate));
    }
#else
    void OpenGate(float, CCharString); // 00D0EBC0, both PDB signatures and thread target.
#endif
    class CGate2Guard1 : public CEntityScriptBase {
    public:
        typedef CQ_BanditCampBossBattleScript TParentClass;
#ifdef FABLE_RETAIL_GATE_ORIGINAL_FACTORY_PASS31
        CGate2Guard1(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        { return CCountedPointer<CEntityScriptBase>(new CGate2Guard1(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
#ifdef FABLE_RETAIL_GATE_ORIGINAL_BODY_PASS31
        // Inferred: the FableWin CGate2Guard1 Main is marked inline in register_scripts.obj.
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
            Game.EntitySetAsKillable(Me, false, true);
            CTimer MoanTimer;
            MoanTimer = 0;
            bool TalkedTo = false;
            long HitNumber = 0;
            for (;; Game.NewScriptFrame()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (!ParentClass.Gate2Open) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        switch (HitNumber) {
                        case 0:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_FIRST", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(true);
                            ++HitNumber;
                            break;
                        case 1:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_SECOND", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(true);
                            break;
                        case 2:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_THIRD", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(true);
                            break;
                        case 3:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_FOURTH", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(false);
                            Game.ModifyThingHealth(Me, 10000.0f, false);
                            Game.EntitySetAsKillable(Me, true, true);
                            Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                            Game.ClearThingHasInformation(Me);
                            break;
                        }
                    }
                    if (MoanTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 8.0f)) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        long Conversation = Game.AddNewConversation(Me, false, false);
                        Game.AddPersonToConversation(Conversation, Game.GetHero());
                        if (!TalkedTo) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            TalkedTo = true;
                            Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT2_COMMENT_FIRST", false, Me, Game.GetHero());
                        } else {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT2_COMMENT_SECOND", false, Me, Game.GetHero());
                        }
                        MoanTimer = 10;
                    }
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        ParentClass.SpokenToSecondGuard = true;
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        if (!Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS", Game.GetHero())) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            CScriptGameResourceObjectMovieBase speech_movie;
                            Game.StartMovieSequence("", speech_movie);
                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_GATE_BLOCKED", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                        } else {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_MEDIUM);
                            {
                                CScriptGameResourceObjectMovieBase speech_movie;
                                Game.StartMovieSequence("", speech_movie);
                                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                    seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_GIVEN_CAMP_PASS", GROUP_SELECT_NONE, false, true, false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                            }
                            ParentClass.Gate2Open = true;
                            ParentClass.AddSpawnedFunction(new CSpawnedFunc2<CQ_BanditCampBossBattleScript, float, CCharString>(
                                CCharString("ParentClass.", -1) + CCharString("OpenGate", -1), 0, &ParentClass,
                                &CQ_BanditCampBossBattleScript::OpenGate, 2.0f, "Gate2Outer"), CCharString(""));
                            long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);
                            Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                            Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_009_BANDIT2_PASS", false, Me, Game.GetHero());
                            Game.ClearThingHasInformation(Me);
                        }
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                } else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_ASIDE", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        {
                            CScriptGameResourceObjectMovieBase speech_movie;
                            Game.StartMovieSequence("", speech_movie);
                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_ATTACKED_NEW", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                        }
                        Me.SetFriendsWithEverythingFlag(false);
                        Game.EntitySetAsKillable(Me, true, true);
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        Game.ClearThingHasInformation(Me);
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (true) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();
#endif
        virtual void Init();
    protected:
        CQ_BanditCampBossBattleScript& ParentClass; // +0x14
        CQ_SunnyvaleMasterData* PMasterData; // +0x18
    private:
        long AIState; // +0x1c
    };
#endif
    class CGate3Guard : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_BANDIT_GATE_THREE_FACTORY_PASS31
        CGate3Guard(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        { return CCountedPointer<CEntityScriptBase>(new CGate3Guard(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D07340
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D073E0
    private:
#ifdef FABLE_RETAIL_BANDIT_GATE_THREE_BODY_PASS31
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
            bool TalkedTo = false;
            bool SpokenToMe = false;
            CTimer MoanTimer;
            MoanTimer = 0;
            Game.SetQuestCardObjective("Q_BanditCamp", "TEXT_QUEST_BANDIT_CAMP_OBJECTIVE_06", "", "BanditCampMain");
            // Inferred: the generated frame loop has an outer constant-true guard.
            if (true) {
                for (;; Game.NewScriptFrame()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                        || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                            && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        if (seh_me.IsValid())
                            seh_me.Release();
                        Game.ClearThingHasInformation(Me);
                        while (true) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                        // Inferred: the debug script generator retains this termination check after the idle loop.
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (!ParentClass.Gate3Open) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (MoanTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 8.0f)) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            long Conversation = Game.AddNewConversation(Me, false, false);
                            Game.AddPersonToConversation(Conversation, Game.GetHero());
                            if (!SpokenToMe) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                SpokenToMe = true;
                                Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT3_COMMENT_FIRST", false, Me, Game.GetHero());
                            } else {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT3_COMMENT_SECOND", false, Me, Game.GetHero());
                            }
                            MoanTimer = 10;
                        }
                        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (!TalkedTo) {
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
                                {
                                    CScriptGameResourceObjectMovieBase speech_movie;
                                    Game.StartMovieSequence("", speech_movie);
                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                        seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT3_COMMENT_FIRST_CHAT", GROUP_SELECT_NONE, false, true, false);
                                        while (seh_me.IsPerformingScriptTask()) {
                                            Game.NewScriptFrame();
                                            if (IsActiveThreadTerminating())
                                                return _Fail_Val.Return();
                                        }
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                    TalkedTo = true;
                                }
                            } else {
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
                                {
                                    CScriptGameResourceObjectMovieBase speech_movie;
                                    Game.StartMovieSequence("", speech_movie);
                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                        seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT3_COMMENT_SECOND_CHAT", GROUP_SELECT_NONE, false, true, false);
                                        while (seh_me.IsPerformingScriptTask()) {
                                            Game.NewScriptFrame();
                                            if (IsActiveThreadTerminating())
                                                return _Fail_Val.Return();
                                        }
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();                                             // slot 1 0x00D07490
#endif
        virtual void Init();                                             // slot 2 0x00D07410
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSINS_PASS29
    class CAssassin2 : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
        virtual void Init();
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CAssassin3 : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
        virtual void Init();
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSIN1
    // Retail opt-in (chunk 845, re-applied by B24A11 2026-11-24 onto today's header): Ego_r.pdb CAssassin1 (28 bytes: CEntityScriptBase
    //   0x14, ParentClass +0x14, PMasterData +0x18); vtable 0x012C8B9C: 0 scalar deleting dtor 0x00D04A40, 1 Main 0x00D04AE0, 2 Init
    //   0x00D04A60, 3 GetParentScript 0x00D04A30, 4-6 the CEntityScriptBase OnPersist / OnPredicateFail / OnInterrupted (0x00CDEBC0..
    //   0x00CDEBE0); Alloc 0x00D04990. Names: Ego_r.pdb / FableWin.pdb ?Main@ / ?Init@ / ?GetParentScript@ / ?Alloc@CAssassin1@
    //   CQ_BanditCampBossBattleScript@NScript@@ (FableWin 0x03691C40 / 0x03691B40 / 0x03691B20 / 0x03691A10). Declarations only; existing
    //   includers do not define the macro.
    class CAssassin1 : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D04990
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D04A30
    private:
        virtual void Main();                                             // slot 1 0x00D04AE0
        virtual void Init();                                             // slot 2 0x00D04A60
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSINMARKER
    // Retail opt-in (chunk 863, re-applied by B24A4 2026-11-24 onto today's header): Ego_r.pdb CAssassinMarker (28 bytes:
    //   CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18; the landed Alloc 0x00D048C0 allocates 0x1c); vtable 0x012C8B80:
    //   0 scalar deleting dtor 0x00D04970, 1 Main 0x00D11930, 2 CEntityScriptBase::Init 0x00CDEBB0 (not overridden), 3 GetParentScript
    //   0x00D04960, 4 OnPersist 0x00CDEBC0, 5 OnPredicateFail 0x00CDEBD0, 6 OnInterrupted 0x00CDEBE0 (base). Names: Ego_r.pdb /
    //   FableWin.pdb ?Main@CAssassinMarker@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ. Declarations only; existing includers do not
    //   define the macro.
    class CAssassinMarker : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D048C0
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D04960
    private:
        virtual void Main();                                             // slot 1 0x00D11930
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_BANDITKING
    // Retail opt-in (chunk 800): Ego_r.pdb CBanditKing (32 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18,
    //   HealthBarIndex +0x1c -- Main 0x00D0A830 stores AddQuestInfoBar's result at [esi+1Ch]); vtable 0x012C9474: 0 scalar deleting
    //   dtor 0x00D0A810, 1 Main 0x00D0A830, 2 CEntityScriptBase::Init 0x00CDEBB0 (not overridden), 3 GetParentScript 0x00D0A7A0,
    //   4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail 0x00D0A7B0, 6 CEntityScriptBase::OnInterrupted 0x00CDEBE0;
    //   Alloc 0x00D0A700 (the landed rows' leaves). Declarations only; existing includers do not define the macro.
    class CBanditKing : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D0A700
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D0A7A0
    private:
        virtual void Main();                                             // slot 1 0x00D0A830
        virtual void OnPredicateFail();                                  // slot 5 0x00D0A7B0
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        long HealthBarIndex;                                             // +0x1c
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS
    // Retail opt-in (p25A, 0x00D0B3E0): Ego_r.pdb CCROWDBANDITS (28 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData
    //   +0x18); vtable 0x012C95F0 (read from retail .rdata): 0 scalar deleting dtor 0x00D0B3C0, 1 Main 0x00D0B3E0, 2 CEntityScriptBase::Init
    //   0x00CDEBB0 (not overridden), 3 GetParentScript 0x00D0B370, 4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail
    //   0x00D0B380; Alloc 0x00D0B2D0 (bound by the landed script Main 0x00D038E0, "CROWDBANDITS"). Ego_r.pdb names Alloc / Main /
    //   OnPredicateFail. Declarations only; existing includers do not define the macro.
    class CCROWDBANDITS : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D0B2D0
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS_CTOR
        // NF186 opt-in (q4862, ??_G 0x00D0B3C0): the PDB ctor
        //   ??0CCROWDBANDITS@CQ_BanditCampBossBattleScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (Ego_r.pdb / FableWin.pdb;
        //   no retail address: Alloc 0x00D0B2D0 expands it). Declaration only.
        CCROWDBANDITS(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me);
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D0B370
    private:
        virtual void Main();                                             // slot 1 0x00D0B3E0
        virtual void OnPredicateFail();                                  // slot 5 0x00D0B380
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE
    // Retail opt-in (chunk 852): Ego_r.pdb CCampHostage (28 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18);
    //   vtable 0x012C8F8C: 0 scalar deleting dtor 0x00D07E30, 1 Main 0x00D07E50, 2 Init 0x00D07DD0, 3 GetParentScript 0x00D07DC0,
    //   4..6 the CEntityScriptBase defaults 0x00CDEBC0 / 0x00CDEBD0 / 0x00CDEBE0; Alloc 0x00D07D20. Names: Ego_r.pdb / FableWin.pdb
    //   ?<Name>@CCampHostage@CQ_BanditCampBossBattleScript@NScript@@ (Main / Init private EAEXXZ). Declarations only.
    class CCampHostage : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D07D20
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D07DC0
    private:
        virtual void Main();                                             // slot 1 0x00D07E50
        virtual void Init();                                             // slot 2 0x00D07DD0
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GAMEMASTER
    // Retail opt-in (chunk 852): Ego_r.pdb CBCGameMaster (36 bytes = the retail new size in Alloc 0x00D066B0: CEntityScriptBase 0x14,
    //   ParentClass +0x14, PMasterData +0x18, AIState +0x1c, GivenPass +0x20 -- Init 0x00D06760 clears [ecx+20h], Main 0x00D067A0
    //   reads [esi+20h]); vtable 0x012C8DE4: 0 scalar deleting dtor 0x00D06780, 1 Main 0x00D067A0, 2 Init 0x00D06760,
    //   3 GetParentScript 0x00D06750, 4 OnPersist 0x00D0EE10, 5 OnPredicateFail 0x00D06770, 6 CEntityScriptBase::OnInterrupted
    //   0x00CDEBE0. Names: Ego_r.pdb / FableWin.pdb ?<Name>@CBCGameMaster@CQ_BanditCampBossBattleScript@NScript@@. Declarations only.
    class CBCGameMaster : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D066B0
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D06750
    private:
        virtual void Main();                                             // slot 1 0x00D067A0
        virtual void Init();                                             // slot 2 0x00D06760
        virtual void OnPersist(CPersistContext&);                        // slot 4 0x00D0EE10
        virtual void OnPredicateFail();                                  // slot 5 0x00D06770
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        long AIState;                                                    // +0x1c
        bool GivenPass;                                                  // +0x20
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_FORGER
    // Retail opt-in (chunk 806): Ego_r.pdb CBanditForger (32 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18,
    //   GivenPass +0x1c -- Main 0x00D0C410 reads and sets [esi+1Ch]); vtable 0x012C9700: 0 scalar deleting dtor 0x00D0C370, 1 Main
    //   0x00D0C410, 2 Init 0x00D0C390, 3 GetParentScript 0x00D0C360, 4 OnPersist 0x00D0EE40; Alloc 0x00D0C2C0 (allocates 0x20 and
    //   stores the vtable). Names: Ego_r.pdb / FableWin.pdb ?<Name>@CBanditForger@CQ_BanditCampBossBattleScript@NScript@@ (Main / Init
    //   private EAEXXZ). Declarations only; existing includers do not define the macro.
    class CBanditForger : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_BANDIT_FORGER_INLINE_PASS31
        CBanditForger(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing)
          : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) {
            return CCountedPointer<CEntityScriptBase>(new CBanditForger(parent,data,thing));
        }   // 0x00D0C2C0
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D0C2C0
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D0C360
        virtual void OnPersist(CPersistContext&);                        // slot 4 0x00D0EE40
    private:
#ifdef FABLE_RETAIL_BANDIT_FORGER_INLINE_PASS31
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            bool TalkedTo=false;
            bool HasPass=true;
            bool PsstAmount=false;
            bool NotAttacked=true;
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me,seh_me,SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CTimer ForgeTimer;
            ForgeTimer=0;
            if (!GivenPass) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.GiveThingHeroRewardItem(Me,"OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS","");
                GivenPass=true;
            }
            while (!TalkedTo && NotAttacked) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO")) || Game.AreEntitiesEnemies(Me,Game.GetHero())) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    NotAttacked=false;
                }
                if (ForgeTimer<=0 && IsDistanceBetweenThingsUnder(Game.GetHero(),Me,10.0f) && !ParentClass.Gate2Open && !Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",Game.GetHero())) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    Game.EntitySetFacingAngleTowardsThing(Me,Game.GetHero(),false);
                    seh_me.PlayAnimation("ST_WAVE_SPECIAL_02",false,false,false,true,NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations,false,false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    if (!PsstAmount) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        long Conversation=Game.AddNewConversation(Me,false,false);
                        Game.AddPersonToConversation(Conversation,Game.GetHero());
                        Game.AddLineToConversation(Conversation,"TEXT_QST_009_FORGER_ASIDE_FIRST",false,Me,Game.GetHero());
                        PsstAmount=true;
                    }
                    else {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        long Conversation=Game.AddNewConversation(Me,false,false);
                        Game.AddPersonToConversation(Conversation,Game.GetHero());
                        Game.AddLineToConversation(Conversation,"TEXT_QST_009_FORGER_ASIDE_SECOND",false,Me,Game.GetHero());
                        PsstAmount=false;
                    }
                    ForgeTimer=10;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("",speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (ParentClass.Gate2Open) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_EARLY_NOT_NEED",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                    }
                    else if (Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",Game.GetHero())) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_EARLY_GOT_PASS",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                    }
                    else {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_CHAT",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                        Game.GiveHeroYesNoQuestion("TEXT_QST_009_FORGER_CHAT_QUESTION","TEXT_OBJECT_HERO_ANSWER_YES","TEXT_OBJECT_HERO_ANSWER_NO","",true);
                        long answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        while (answer<0) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (answer==1) {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHeroGold()<pGlobalScriptDef->BAC_ForgerGoldAmount) {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_FAILED",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                            }
                            else {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_SUCCESS",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                Game.GiveHeroObject("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",-1,false);
                                Game.GiveHeroGold(-pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.EntityGiveGold(Me,pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.RemoveItemFromContainer(Me,"OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS");
                                HasPass=false;
                                Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_SMALL);
                                Game.ClearThingHasInformation(Me);
                            }
                        }
                        else {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_TURNED_DOWN",GROUP_SELECT_NONE,false,true,false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                        }
                    }
                    TalkedTo=true;
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (HasPass && NotAttacked) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO")) || Game.AreEntitiesEnemies(Me,Game.GetHero())) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    NotAttacked=false;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("",speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (ParentClass.Gate2Open || Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",Game.GetHero())) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_LATE_NOT_NEED",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                    }
                    else {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        Game.GiveHeroYesNoQuestion("TEXT_QST_009_FORGER_SECOND_QUESTION","TEXT_OBJECT_HERO_ANSWER_YES","TEXT_OBJECT_HERO_ANSWER_NO","",true);
                        long answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        while (answer<0) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (answer==1) {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHeroGold()<pGlobalScriptDef->BAC_ForgerGoldAmount) {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_SECOND_FAIL",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                            }
                            else {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_SUCCESS",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                Game.GiveHeroObject("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",-1,false);
                                Game.GiveHeroGold(-pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.EntityGiveGold(Me,pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.RemoveItemFromContainer(Me,"OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS");
                                Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_SMALL);
                                Game.ClearThingHasInformation(Me);
                                HasPass=false;
                            }
                        }
                        else {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_TURNED_DOWN",GROUP_SELECT_NONE,false,true,false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                        }
                    }
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (!NotAttacked) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.ClearThingHasInformation(Me);
                Game.GiveThingBestEnemyTarget(Me,Game.GetHero());
            }
            if (seh_me.IsValid()) seh_me.Release();
            for (;;) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
                                                     // slot 1 0x00D0C410
#else
        virtual void Main();                                             // slot 1 0x00D0C410
#endif
        virtual void Init();                                             // slot 2 0x00D0C390
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        bool GivenPass;                                                  // +0x1c
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CAMPHOSTAGEGUARD
    // Retail opt-in (chunk 812): Ego_r.pdb CCampHostageGuard (32 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18,
    //   DropPass +0x1c); vtable 0x012C9130 (stored by the landed Alloc 0x00D08E50): 0 scalar deleting dtor 0x00D08FF0, 1 Main 0x00D09010,
    //   2 Init 0x00D08F00, 3 GetParentScript 0x00D08EF0, 4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail 0x00D08FB0,
    //   6 CEntityScriptBase::OnInterrupted 0x00CDEBE0. Ego_r.pdb / FableWin.pdb ?Main@ / ?Init@ / ?OnPredicateFail@CCampHostageGuard@
    //   CQ_BanditCampBossBattleScript@NScript@@EAEXXZ (private). Declarations only; existing includers do not define the macro.
    class CCampHostageGuard : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_HOSTAGE_GUARD_INLINE_PASS31
        CCampHostageGuard(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing)
          : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) {
            return CCountedPointer<CEntityScriptBase>(new CCampHostageGuard(parent,data,thing));
        }   // 0x00D08E50
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D08E50
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D08EF0
    private:
#ifdef FABLE_RETAIL_HOSTAGE_GUARD_INLINE_PASS31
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
            CTimer GoadingTimer;
            GoadingTimer = 0;
            long GoadLevel = 0;
            bool SpokenTo = false;
            CScriptThing Hostage = Game.GetNearestWithScriptName(Me, "CampHostage");
            Game.EntitySetFacingAngleTowardsThing(Me, Hostage, false);
            long MarkerAt = 1;
            bool Turning = false;
            CTimer TurnTimer;
            DropPass = true;
            while (!ParentClass.HostagesRescued) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (Game.MsgOnHeroPickedPocket(Me)) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    DropPass = false;
                }
                if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 7.0f) && IsDistanceBetweenThingsUnder(Me, Hostage, 12.0f) && GoadingTimer.GetTime() <= 0) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    long Conversation = Game.AddNewConversation(Me, false, false);
                    Game.AddPersonToConversation(Conversation, Hostage);
                    switch (GoadLevel) {
                    case 0:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_FIRST", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 1:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_SECOND", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 2:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_THIRD", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 3:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_FOURTH", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 4:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_FIFTH", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 5:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_SIXTH", false, Me, Hostage);
                        GoadLevel = 6;
                        break;
                    case 6:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_SEVENTH", false, Me, Hostage);
                        GoadLevel = 5;
                        break;
                    }
                    GoadingTimer = 10;
                }
                if (MarkerAt == 1) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (IsDistanceBetweenThingsOver(Me, Game.GetThingWithScriptName("GuardFirstMarker"), 2.0f) && !seh_me.IsPerformingScriptTask()) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardFirstMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        if (TurnTimer.GetTime() <= 0) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (!Turning) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = true;
                                TurnTimer = 10;
                            } else {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = false;
                                MarkerAt = 2;
                            }
                        }
                    }
                } else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (IsDistanceBetweenThingsOver(Me, Game.GetThingWithScriptName("GuardSecondMarker"), 2.0f) && !seh_me.IsPerformingScriptTask()) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardSecondMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        if (TurnTimer.GetTime() <= 0) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (!Turning) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = true;
                                TurnTimer = 10;
                            } else {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = false;
                                MarkerAt = 1;
                            }
                        }
                    }
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.ClearCommands();
                    if (!SpokenTo) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_FIRST_CHAT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        Game.EntitySetFacingAngleTowardsThing(Me, Hostage, false);
                        SpokenTo = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_SECOND_CHAT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        Game.EntitySetFacingAngleTowardsThing(Me, Hostage, false);
                    }
                }
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")) || ParentClass.HostageKilled) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.ClearThingHasInformation(Me);
                    Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                    if (seh_me.IsValid())
                        seh_me.Release();
                    while (true) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            SpokenTo = false;
            Game.ClearThingHasInformation(Me);
            for (; !false; Game.NewScriptFrame()) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (IsDistanceBetweenThingsOver(Me, Game.GetThingWithScriptName("GuardFirstMarker"), 2.0f) && !seh_me.IsPerformingScriptTask()) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardFirstMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
                }
                if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 7.0f) && IsDistanceBetweenThingsUnder(Me, Game.GetThingWithScriptName("GuardFirstMarker"), 12.0f) && GoadingTimer.GetTime() <= 0) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    long Conversation = Game.AddNewConversation(Me, false, false);
                    Game.AddPersonToConversation(Conversation, Game.GetHero());
                    switch (GoadLevel) {
                    case 0:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_FIRST", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 1:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_SECOND", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 2:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_THIRD", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 3:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_FOURTH", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 4:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_FIFTH", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 5:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_SIXTH", false, Me, Game.GetHero());
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (true) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    GoadingTimer = 10;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.ClearCommands();
                    if (!SpokenTo) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_LATE_SPEAK_FIRST", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        SpokenTo = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_LATE_SPEAK_SECOND", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                }
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.ClearCommands();
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_LATE_HIT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        if (seh_me.IsValid())
                            seh_me.Release();
                    }
                    while (true) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();                                             // slot 1 0x00D09010
#endif
        virtual void Init();                                             // slot 2 0x00D08F00
        virtual void OnPredicateFail();                                  // slot 5 0x00D08FB0
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        bool DropPass;                                                   // +0x1c
    };
#endif
};
}
FABLE_STATIC_ASSERT_AT(220, sizeof(NScript::CQ_BanditCampBossBattleScript) == 0x70);
FABLE_STATIC_ASSERT_AT(221, sizeof(NScript::CQ_BanditCampBossBattleScript::CGate3Guard) == 0x1c);
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_BANDITKING
FABLE_STATIC_ASSERT_AT(223, sizeof(NScript::CQ_BanditCampBossBattleScript::CBanditKing) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_FORGER
FABLE_STATIC_ASSERT_AT(226, sizeof(NScript::CQ_BanditCampBossBattleScript::CBanditForger) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS
FABLE_STATIC_ASSERT_AT(248, sizeof(NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE
FABLE_STATIC_ASSERT_AT(229, sizeof(NScript::CQ_BanditCampBossBattleScript::CCampHostage) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GAMEMASTER
FABLE_STATIC_ASSERT_AT(232, sizeof(NScript::CQ_BanditCampBossBattleScript::CBCGameMaster) == 0x24);
#endif

#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSINMARKER
FABLE_STATIC_ASSERT_AT(224, sizeof(NScript::CQ_BanditCampBossBattleScript::CAssassinMarker) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSIN1
FABLE_STATIC_ASSERT_AT(237, sizeof(NScript::CQ_BanditCampBossBattleScript::CAssassin1) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CAMPHOSTAGEGUARD
FABLE_STATIC_ASSERT_AT(236, sizeof(NScript::CQ_BanditCampBossBattleScript::CCampHostageGuard) == 0x20);
#endif
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_BANDITCAMPBOSSBATTLESCRIPT_H

// Fidelity: scaffolding, not retail. The original entity binding uses this member.
namespace {
typedef NScript::CQ_BanditCampBossBattleScript GateQuest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *GateAllocator)(
    GateQuest&, CScriptDataBase*, const CScriptThing&);
GateAllocator GetGate3GuardAllocator() { return &GateQuest::CGate3Guard::Alloc; }
}

#define FABLE_RETAIL_SECRET_PASSAGE_PHASE_ONE_PASS31
#include "engine/NScript_CQ_SecretPassageScript.h"
// Fidelity: scaffolding, not retail. Keep the original inline owner as a selectable COMDAT.
namespace {
typedef NScript::CQ_SecretPassageScript Passage;
typedef void (Passage::*PhaseMethod)();
PhaseMethod GetPhaseOne() { return &Passage::PhaseOne; }
}

#define FABLE_RETAIL_PARANOID_CHECK_NECKLACE_PASS31
#include "engine/CV_ParanoidWhispersScript.h"
// Fidelity: scaffolding, not retail. The original quest spawns this member at 00EBEF80.
namespace {
typedef NScript::CV_ParanoidWhispersScript WhisperQuest;
typedef void (WhisperQuest::*NecklaceMethod)();
NecklaceMethod GetNecklaceCheck() { return &WhisperQuest::CheckForNecklaceAndQuit; }
}

#include "engine/CScriptDef.h"

#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef NScript::CQ_BanditCampBossBattleScript Quest;
struct Setup {
    int talk_bits, hit, hit_frame, start_at, reacquire_at, end_frame, cancel_check, speech_frames, near_at;
    bool open, healthy, alive;
    Setup() : talk_bits((1<<2)|(1<<7)), hit(0), hit_frame(2), start_at(0), reacquire_at(0), end_frame(19), cancel_check(0), speech_frames(1), near_at(0), open(false), healthy(true), alive(true) {}
};
struct Observations {
    int frame, checks, starts, actors, actor_deletes, movies, movie_deletes, pauses, unpauses;
    int timers, timer_deletes, time, checks_alive, facing, conversations, people, lines, task_end;
    int opens, objectives, experience, cleared, enemy, release_calls, inner_calls, predicate, speech_count;
    char dialogue[48][70];
    bool valid;
};
static Setup cfg;
static Observations seen;
static int scenario,total_frames,total_checks,total_actors,total_movies;
static Quest* quest;
static const CEntityScriptBase* owner;
static CCountedPointer<CScriptThing> thing_keys[5];
#define CHECK(x) do{if(!(x)){printf("case %d frame %d check %d line %d: %s\n",scenario,seen.frame,seen.checks,__LINE__,#x);exit(2);}}while(0)
static bool is_thing(const CScriptThing& handle,int identity){return handle.PImp.Get()==thing_keys[identity].Get();}
static CScriptThing make_thing(int identity){CScriptThing h;h.PImp=thing_keys[identity];return h;}
static void line(const char* text){CHECK(seen.lines<48&&strlen(text)<70);strcpy(seen.dialogue[seen.lines++],text);}
static int count_line(const char* suffix){
    int count=0;
    for(int i=0;i<seen.lines;++i)if(!strcmp(seen.dialogue[i]+strlen("TEXT_QST_009_BANDIT3_"),suffix))++count;
    return count;
}
static void check_hero_name(const CScriptThing& h,const CCharString& n){CHECK(is_thing(h,0)&&!strcmp(n.GetAsCharArray(),"SCRIPT_NAME_HERO"));}
class Actor: public CScriptGameResourceObjectScriptedThingBase {public: ~Actor(){++seen.actor_deletes;}};
class Movie: public CScriptGameResourceObjectMovieBase {public: ~Movie(){++seen.movie_deletes;}};
const char CCharString::NullChar=0;
template<class T> void CBasicString<T>::SetString(const T* src,unsigned long n){
 PData=new T[n+1];memcpy(PData,src,n*sizeof(T));PData[n]=0;StringLength=n;DataLength=n+1;
}
CCharString::CCharString():PStringData(0) {}
CCharString::CCharString(const char* text,long len):PStringData(0){
 if(len<0)len=strlen(text);if(len)PStringData=new CCharStringData(text,len);
}
CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){if(PStringData)++PStringData->NoRefs;}
CCharString::~CCharString(){if(PStringData && --PStringData->NoRefs==0)delete PStringData;}
const CCharString& CCharString::operator=(const CCharString& v){
 if(v.PStringData)++v.PStringData->NoRefs;
 if(PStringData && --PStringData->NoRefs==0)delete PStringData;
 PStringData=v.PStringData;return *this;
}

class GateGame: public CGameScriptInterfaceBase {
public:
    CScriptThing hero;
    void NewScriptFrame() const {
        ++seen.frame;CHECK(seen.frame<65);
        if(seen.time>0)--seen.time;
    }
    bool StartScriptingEntity(const CScriptThing& h,CScriptGameResourceObjectScriptedThingBase& resource,EScriptAIPriority priority) {
        CHECK(is_thing(h,0)&&priority==SCRIPT_AI_PRIORITY_HIGHEST);
        ++seen.starts;if(seen.frame<(seen.actors?cfg.reacquire_at:cfg.start_at))return false;
        CHECK(resource.PImp.IsNull());resource.PImp.Reset(new Actor);++seen.actors;return true;
    }
    CScriptThing& GetHero() { return hero; }
    float GetHealth(const CScriptThing& h) const {CHECK(is_thing(h,0));return cfg.healthy?10.0f:0.0f;}
    long AddNewConversation(const CScriptThing& me,bool first,bool second) const {CHECK(is_thing(me,0)&&!first&&!second);return 40+(++seen.conversations);}
    void AddPersonToConversation(long id,const CScriptThing& h) const {CHECK(id==40+seen.conversations&&is_thing(h,1));++seen.people;}
    void AddLineToConversation(long id,const CCharString& n,bool force,const CScriptThing& speaker,const CScriptThing& listener) const {CHECK(id==40+seen.conversations&&!force&&is_thing(speaker,0)&&is_thing(listener,1));line(n.GetAsCharArray());}
    long RegisterTimer() {CHECK(seen.timers++==0);return 17;}
    void SetTimer(long id,long time) {CHECK(id==17&&seen.timers==1&&(time==0||time==10));seen.time=time;}
    long GetTimer(long id) const {CHECK(id==17&&seen.timers==1);return seen.time;}
    void DeregisterTimer(long id) {CHECK(id==17&&seen.timers==1&&seen.timer_deletes++==0);}
    void StartMovieSequence(const CCharString& name,CScriptGameResourceObjectMovieBase& movie) {CHECK(!name.GetAsCharArray()[0]&&movie.PImp.IsNull()&&seen.pauses==seen.unpauses);movie.PImp.Reset(new Movie);++seen.movies;}
    void PauseAllNonScriptedEntities(bool pause) {if(pause){CHECK(seen.pauses==seen.unpauses);++seen.pauses;}else{CHECK(seen.pauses==seen.unpauses+1);++seen.unpauses;}}
    void SetQuestCardObjective(const CCharString& q,const CCharString& t,const CCharString& map,const CCharString& m) const {
        CHECK(!strcmp(q.GetAsCharArray(),"Q_BanditCamp")&&!strcmp(t.GetAsCharArray(),"TEXT_QUEST_BANDIT_CAMP_OBJECTIVE_06")&&!strcmp(map.GetAsCharArray(),"")&&!strcmp(m.GetAsCharArray(),"BanditCampMain"));
        CHECK(seen.timers==1&&seen.objectives++==0);
    }
    void ClearThingHasInformation(const CScriptThing& h) const {CHECK(is_thing(h,0)&&seen.enemy==1&&seen.release_calls>0&&seen.cleared++==0);}
    void GiveThingBestEnemyTarget(const CScriptThing& me,const CScriptThing& h) const {CHECK(is_thing(me,0)&&is_thing(h,1)&&seen.enemy++==0);}
    void Error(const CCharString&, const CCharString&, const CCharString&, unsigned long) const { abort(); }
    void TraceMessage(const CCharString&) const { abort(); }
    void Validate() const { abort(); }
    void SetDebugCameraType(long) const { abort(); }
    void DeactivateBoastUi() const { abort(); }
    bool IsXbox() const { abort(); }
    bool IsEntityUnderScriptedControl(const CScriptThing&) const { abort(); }
    bool IsActiveThreadTerminating() const { abort(); }
    bool IsLevelLoaded(const CCharString&) const { abort(); }
    bool IsRegionLoaded(const CCharString&) const { abort(); }
    bool IsRegionLoadedAndPreloaded(const CCharString&) const { abort(); }
    bool IsRegionDefLoaded(const CCharString&) const { abort(); }
    const CCharString& GetRegionName() const { abort(); }
    bool MsgIsLevelLoaded(const CCharString&) const { abort(); }
    bool MsgIsLevelUnloaded(const CCharString&) const { abort(); }
    bool MsgOnLevelLoaded(std::list<CCharString,std::allocator<CCharString> >&) const { abort(); }
    bool MsgOnLevelUnloaded(std::list<CCharString,std::allocator<CCharString> >&) const { abort(); }
    bool MsgIsRegionLoaded(const CCharString&) const { abort(); }
    bool MsgIsRegionUnloaded(const CCharString&) const { abort(); }
    bool MsgOnRegionLoaded(CCharString&) const { abort(); }
    bool MsgOnRegionUnloaded(CCharString&) const { abort(); }
    bool MsgOnRegionPreunload(CCharString&) const { abort(); }
    bool MsgOnQuestCompleted(const CCharString&) const { abort(); }
    bool MsgOnAnyQuestCompleted(CCharString&) const { abort(); }
    bool MsgOnQuestFailed(const CCharString&) const { abort(); }
    bool MsgOnQuestCompletedBeforeScreenShown(const CCharString&) const { abort(); }
    bool MsgOnQuestFailedBeforeScreenShown(const CCharString&) const { abort(); }
    bool MsgOnQuestAccepted(CCharString&) const { abort(); }
    bool MsgOnFeatAccepted(long&) const { abort(); }
    bool MsgIsBoastMade(long) const { abort(); }
    bool MsgOnBoastMade(long&, CCharString&) const { abort(); }
    bool MsgOnBoastsMade(std::vector<std::pair<long,CCharString>,std::allocator<std::pair<long,CCharString> > >&) const { abort(); }
    void RemoveBoastMessage() const { abort(); }
    bool IsQuestStartScreenActive(CCharString&) const { abort(); }
    bool MsgOnLeavingQuestStartScreen(CCharString&) const { abort(); }
    bool MsgOnLeavingExperienceSpendingScreen() const { abort(); }
    long MsgIsQuestionAnsweredYesOrNo() const { abort(); }
    bool MsgIsGameInfoClickedPast() const { abort(); }
    bool MsgIsTutorialClickedPast() const { abort(); }
    bool MsgIsActionModeButtonPressed() const { abort(); }
    bool MsgOnExpressionPerformed(CCharString&) const { abort(); }
    bool MsgIsCutSceneSkipped() const { abort(); }
    void RemoveAllCutSceneSkippedMessages() const { abort(); }
    bool MsgOnHeroHairTypeChanged(EClothingCoversArea, CCharString&) const { abort(); }
    bool MsgOnHeroUsedTeleporter(CCharString&) const { abort(); }
    bool MsgOnHeroUsedGuildSeal() const { abort(); }
    bool MsgOnGameSavedManually() const { abort(); }
    bool MsgOnHeroSlept(bool&) const { abort(); }
    bool MsgOnHeroFiredRangedWeapon() const { abort(); }
    bool MsgOnHeroCastSpell(EHeroAbility&) const { abort(); }
    bool MsgOnHeroPickedPocket(CScriptThing&) const { abort(); }
    bool MsgOnHeroPickedLock(CScriptThing&) const { abort(); }
    bool MsgOnFishingGameFinished(CScriptThing&) const { abort(); }
    bool MsgOnTavernGameFinished(const CScriptThing&) const { abort(); }
    bool MsgOnHeroRewardedWithItemsFrom(CCharString&) const { abort(); }
    bool MsgOnChestOpeningCancelled() const { abort(); }
    void DontPopulateNextLoadedRegion() const { abort(); }
    void GetWanderingPopulationScriptDefNameInCurrentRegion(CCharString&) const { abort(); }
    void GetWanderingPopulationScriptDefNameInRegion(const CCharString&, CCharString&) const { abort(); }
    bool IsHeroAllowedHenchmenInCurrentRegion() const { abort(); }
    bool IsHeroAllowedHenchmenInRegion(const CCharString&) const { abort(); }
    void PostAddScriptedEntities() const { abort(); }
    bool IsPlayerHoldingUnsheatheRangedWeaponButton() const { abort(); }
    bool IsPlayerHoldingLockTargetButton() const { abort(); }
    bool IsPlayerHoldingFireRangedWeaponButton() const { abort(); }
    bool IsPlayerHoldingFirstPersonTargetingButton() const { abort(); }
    bool IsHeroInProjectileWeaponMode() const { abort(); }
    CScriptThing GetHeroTargetedThing() const { abort(); }
    CScriptThing GetThingWithScriptName(const CCharString&, const CCharString&) const { abort(); }
    CScriptThing GetThingWithScriptName(const CCharString&) const { abort(); }
    CScriptThing GetRandomThingWithScriptName(const CCharString&) const { abort(); }
    long GetAllThingsWithScriptName(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    long GetAllCreaturesInAreaWithScriptName(const CCharString&, const C3DVector&, float, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    CScriptThing GetNearestWithScriptName(const CScriptThing&, const CCharString&) const { abort(); }
    CScriptThing GetFurthestWithScriptName(const CScriptThing&, const CCharString&) const { abort(); }
    long GetAllThingsWithDefNameByDistanceFrom(const CScriptThing&, const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    long GetAllThingsWithDefName(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    CScriptThing GetNearestWithDefName(const CScriptThing&, const CCharString&) const { abort(); }
    CScriptThing GetFurthestWithDefName(const CScriptThing&, const CCharString&) const { abort(); }
    CScriptThing GetThingWithUID(unsigned __int64) const { abort(); }
    long GetAllCreaturesExcludingHero(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    long GetAllThingsInLevel(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    bool IsThingWithThisUIDAlive(unsigned __int64) const { abort(); }
    CScriptThing CreateCreature(const CCharString&, const C3DVector&, const CCharString&, bool) const { abort(); }
    CScriptThing CreateCreatureNearby(const CCharString&, const C3DVector&, float, const CCharString&, bool) const { abort(); }
    CScriptThing CreateCreatureOnEntity(const CCharString&, const CScriptThing&, const CCharString&) const { abort(); }
    CScriptThing TurnCreatureInto(const CScriptThing&, const CCharString&) const { abort(); }
    void SetCreatureCreationDelayFrames(long) { abort(); }
    void ResetCreatureCreationDelayFrames() { abort(); }
    CScriptThing CreateObject(const CCharString&, const C3DVector&, const CCharString&) const { abort(); }
    CScriptThing CreateObject(const CCharString&, const C3DVector&, float, const CCharString&) const { abort(); }
    CScriptThing CreateObjectOnEntity(const CCharString&, const CScriptThing&, const CCharString&) const { abort(); }
    CScriptThing CreateEffect(const CCharString&, const CScriptThing&, const CCharString&, const CCharString&, bool, bool) const { abort(); }
    CScriptThing CreateEffect(const CCharString&, const C3DVector&, const CCharString&, float, bool, bool) const { abort(); }
    CScriptThing CreateLight(const C3DVector&, const CRGBColour&, const CCharString&, float, float, bool) const { abort(); }
    CScriptThing CreateExperienceOrb(const C3DVector&, long) const { abort(); }
    CScriptThing CreateExplosion(const CCharString&, const C3DVector&, const C3DVector*, CCharString) const { abort(); }
    CScriptThing CreatePhysicalBarrier(float, const C3DVector&, const C3DVector*, CCharString) const { abort(); }
    CScriptThing CreateRumble(const C3DVector&, float, float, CCharString) const { abort(); }
    void ClearAllRumbles() const { abort(); }
    void RemoveThing(const CScriptThing&, bool, bool) const { abort(); }
    void ShowOnScreenMessage(const CCharString&, float) const { abort(); }
    void ShowOnScreenMessage(const CCharString&, const CCharString&, const CCharString&, float) const { abort(); }
    void ShowOnScreenMessage(const C2DVector&, const CCharString&, const CRGBColour&, const CCharString&) const { abort(); }
    void AddScreenMessage(const CCharString&, ETextGroupSelectionMethod) const { abort(); }
    void AddScreenTitleMessage(const CCharString&, float, bool) const { abort(); }
    void GiveHeroYesNoQuestion(const CCharString&, const CCharString&, const CCharString&, const CCharString&, bool) const { abort(); }
    void DisplayGameInfo(const CCharString&) const { abort(); }
    void DisplayGameInfoText(const CWideString&) const { abort(); }
    bool IsSafeToDisplayGameInfo() const { abort(); }
    bool DisplayTutorial(ETutorialCategory) const { abort(); }
    bool IsTutorialSystemEnabled() const { abort(); }
    void GiveHeroWeapon(const CCharString&, bool) const { abort(); }
    void GiveHeroObject(const CCharString&, long, bool) const { abort(); }
    void SetWeaponAsHerosActiveWeapon(const CCharString&) const { abort(); }
    void GiveHeroItem(const CScriptThing&) const { abort(); }
    bool GiveHeroItemsFromContainer(const CScriptThing&, bool) const { abort(); }
    void TakeObjectFromHero(const CCharString&) const { abort(); }
    void GiveHeroGold(long) const { abort(); }
    long GetHeroGold() const { abort(); }
    void GiveHeroExperience(long) const { abort(); }
    void SetHeroAbleToGainExperience(bool) const { abort(); }
    void SheatheHeroWeapons() const { abort(); }
    void SetHeroWillAsUsable(bool) const { abort(); }
    void SetHeroWeaponsAsUsable(bool) const { abort(); }
    void SetWeaponOutCrimeEnabled(bool) const { abort(); }
    void SetGuardsIgnoreCrimes(bool) const { abort(); }
    void RemoveAllHeroWeapons() const { abort(); }
    bool IsReportedOrUnreportedCrimeKnown(const CScriptThing&) const { abort(); }
    void ConfiscateAllHeroItems() const { abort(); }
    void ConfiscateAllHeroWeapons() const { abort(); }
    void ConfiscateItemsOfTypeFromHero(const CCharString&) const { abort(); }
    void ReturnAllConfiscatedItemsToHero() const { abort(); }
    bool GiveHeroTutorial(ETutorialCategory) const { abort(); }
    void MakeHeroCarryItemInHand(const CCharString&) const { abort(); }
    void MakeHeroCarryItemInHand(const CScriptThing&, bool, bool) const { abort(); }
    void AddTattooToHero(const CCharString&) const { abort(); }
    void GiveHeroAbility(EHeroAbility, bool) const { abort(); }
    bool IsPlayerZTargetingThing(const CScriptThing&) const { abort(); }
    bool IsPlayerCreatureBlocking() const { abort(); }
    bool IsPlayerCreatureReadyToFireProjectileWeapon(float&) const { abort(); }
    long GetPlayerCreatureCombatMultiplier() const { abort(); }
    long GetPlayerCreatureCombatMultiplierRunningNumHits() const { abort(); }
    void ResetPlayerCreatureCombatMultiplier() const { abort(); }
    bool IsPlayerCreatureFlourishEnabled() const { abort(); }
    void SetPlayerCreatureOnlyTarget(const CScriptThing&) const { abort(); }
    void ResetPlayerCreatureOnlyTarget() const { abort(); }
    void RespawnHero(bool) const { abort(); }
    void GiveHeroMorality(float) const { abort(); }
    float GetHeroMorality() const { abort(); }
    EMorality GetHeroMoralityCategory() const { abort(); }
    void ChangeHeroMoralityDueToTheft() const { abort(); }
    void ChangeHeroMoralityDueToPicklock() const { abort(); }
    void GiveHeroRenownPoints(long) const { abort(); }
    long GetHeroRenownLevel() const { abort(); }
    bool IsHeroRenownLevelFull() const { abort(); }
    void IncreaseHeroRenownLevel() const { abort(); }
    long GetHeroStrengthLevel() const { abort(); }
    long GetHeroSkillLevel() const { abort(); }
    long GetHeroWillLevel() const { abort(); }
    long GetHeroStatLevel(EHeroTrainableStatType) const { abort(); }
    long GetHeroStatMax(EHeroTrainableStatType) const { abort(); }
    void SetHeroAge(float) const { abort(); }
    float GetHeroAge() const { abort(); }
    void SetHeroAsTeenager(bool) const { abort(); }
    void SetHeroAsApprentice(bool) const { abort(); }
    float GetDistanceHeroCanBeHeardFrom() const { abort(); }
    long GetHeroRoughExperienceLevel() const { abort(); }
    long GetHeroExperienceAvailableToSpend() const { abort(); }
    float GetHeroFatness() const { abort(); }
    float GetHeroScariness() const { abort(); }
    float GetHeroAttractiveness() const { abort(); }
    float GetHeroWillEnergyLevel() const { abort(); }
    void SetHeroWillEnergyLevel(float) const { abort(); }
    void SetHeroWillEnergyAsAbleToRefill(bool) const { abort(); }
    long GetNumberOfItemsOfTypeInInventory(const CCharString&) const { abort(); }
    bool IsObjectInThingsPossession(const CCharString&, const CScriptThing&) const { abort(); }
    bool IsHeroHandLampLit() const { abort(); }
    void SetHeroHandLampAsLit(bool) const { abort(); }
    bool IsWearingClothingItem(const CScriptThing&, const CCharString&) const { abort(); }
    bool IsHeroNaked() const { abort(); }
    void RemoveHeroClothing() const { abort(); }
    void SetHeroAsWearing(const CCharString&) const { abort(); }
    void ChangeHeroHairstyle(const CCharString&) const { abort(); }
    void RemoveHeroHairstyle() const { abort(); }
    bool IsWearingHairstyle(CScriptThing&, const CCharString&) const { abort(); }
    bool IsPlayerCarryingItemOfType(const CCharString&) const { abort(); }
    bool IsPlayerWieldingWeapon() const { abort(); }
    bool IsEntityWieldingWeapon(const CScriptThing&) const { abort(); }
    bool IsEntityWieldingMeleeWeapon(const CScriptThing&) const { abort(); }
    bool IsEntityWieldingRangedWeapon(const CScriptThing&) const { abort(); }
    bool GetPreviouslyWieldedMeleeWeaponName(CCharString&) const { abort(); }
    bool GetPreviouslyWieldedRangedWeaponName(CCharString&) const { abort(); }
    bool IsEntityAbleToAttack(const CScriptThing&) const { abort(); }
    CScriptThing EntityGetThingInPrimarySlot(const CScriptThing&) const { abort(); }
    void ApplyHeroPenaltyForDeath() const { abort(); }
    void GiveHeroTitle(const CCharString&) const { abort(); }
    EHeroTitle GetHeroTitle() const { abort(); }
    void EntitySetAsMarryable(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsAbleToRegionFollowWhenMarried(const CScriptThing&, bool) const { abort(); }
    void EntityForceMarriageToHero(const CScriptThing&, bool) const { abort(); }
    bool IsEntityMarriedToHero(const CScriptThing&) const { abort(); }
    bool IsEntityMarriable(const CScriptThing&) const { abort(); }
    bool GetHeroHasMarried() const { abort(); }
    bool GetHeroHasCurrentMarriage() const { abort(); }
    bool GetHeroHasDivorcedMarriage() const { abort(); }
    bool GetHeroHasChildren() const { abort(); }
    bool GetHeroHasMurderedWife() const { abort(); }
    bool IsHeroChild() const { abort(); }
    void CancelHeroTeleportEffects() const { abort(); }
    long GetNumberOfTimesHeroHasHadSex() const { abort(); }
    void SetNumberOfTimesHeroHasHadSex(long) const { abort(); }
    void SetHeroAsHavingHadSex(bool) const { abort(); }
    void SetHeroAsHavingHadGaySex(bool) const { abort(); }
    void GiveThingHeroRewardItem(const CScriptThing&, const CCharString&, const CCharString&) const { abort(); }
    void GiveThingItemInHand(const CScriptThing&, const CCharString&, bool) const { abort(); }
    void GiveThingItemInSlot(const CScriptThing&, const CCharString&, const CCharString&) const { abort(); }
    void GiveHeroExpression(const CCharString&, long, bool) const { abort(); }
    bool HeroHasExpression(const CCharString&) const { abort(); }
    bool IsHeroPerformingExpression(const CCharString&) const { abort(); }
    bool IsDPadButtonHeldForExpression(const CCharString&) const { abort(); }
    void EntityFollowThing(const CScriptThing&, const CScriptThing&, float, bool) const { abort(); }
    void EntityStopFollowing(const CScriptThing&) const { abort(); }
    bool GetFollowingEntityList(const CScriptThing&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    bool GetHeroSummonedCreaturesList(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    bool GetPerceivingHeroEntityList(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
    bool IsEntityFollowingHero(const CScriptThing&) const { abort(); }
    void EntitySetAsAllowedToFollowHero(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsAllowedToChangeRegionFollowingState(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsRespondingToFollowAndWaitExpressions(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsMirroringHeroEnemyRelationsWhileFollowing(const CScriptThing&, bool) const { abort(); }
    void TeleportAllFollowersToHeroPosition() const { abort(); }
    void EntityTeleportToHeroPosition(const CScriptThing&) const { abort(); }
    void SendEntityEvent(NEntityEvents::EEventType, const CScriptThing&, const CScriptThing&, CThing*) const { abort(); }
    float GetWaterHeightAtPosition(const C3DVector&) const { abort(); }
    bool IsFishingSpotEnabled(const CScriptThing&) const { abort(); }
    void DisableFishingSpot(const CScriptThing&) const { abort(); }
    void UpdateFishWeight(const CScriptThing&) const { abort(); }
    float GetBestFishWeight(const CCharString&) const { abort(); }
    void HeroGoFishing(bool) const { abort(); }
    long GetHeroFishingLevel() const { abort(); }
    void HeroGoDigging() const { abort(); }
    void HeroStopDigging() const { abort(); }
    void HeroPlayOracleMinigame() const { abort(); }
    bool IsHeroPlayingOracleMinigame() const { abort(); }
    bool HasHeroWonOracleMinigame() const { abort(); }
    void HeroPlayFireheartMinigame() const { abort(); }
    void HeroQuitFireheartMinigame() const { abort(); }
    bool HasHeroForceQuitFireheartMinigame() const { abort(); }
    float GetHeroHealth() const { abort(); }
    float GetHeroHealthMax() const { abort(); }
    float GetHeroHealthPercentage() const { abort(); }
    long GetHeroWillEnergy() const { abort(); }
    long GetHeroWillEnergyMax() const { abort(); }
    long GetHeroWillEnergyPercentage() const { abort(); }
    void ChangeHeroHealthBy(float, bool, bool) const { abort(); }
    void ModifyThingHealth(const CScriptThing&, float, bool) const { abort(); }
    void EntitySetMaxHealth(const CScriptThing&, float, bool) const { abort(); }
    void SetThingAsKilled(const CScriptThing&) const { abort(); }
    void GiveHeroNewQuestObjective(const CCharString&, unsigned long) const { abort(); }
    void TellHeroQuestObjectiveCompleted(unsigned long) const { abort(); }
    void TellHeroQuestObjectiveFailed(unsigned long) const { abort(); }
    void AddQuestRegion(const CCharString&, const CCharString&) const { abort(); }
    void SetQuestWorldMapOffset(const CCharString&, const C2DCoordI&) const { abort(); }
    bool IsHeroOnQuest() const { abort(); }
    void HeroReceiveMessageFromGuildMaster(const CCharString&, const CCharString&, bool, bool) const { abort(); }
    void SetGuildMasterMessages(bool) const { abort(); }
    void ActivateQuest(const CCharString&) const { abort(); }
    void ActivateMultipleQuests(const CArray<CCharString>&) const { abort(); }
    void ActivateQuestWithoutLoadingResources(const CCharString&) const { abort(); }
    void ActivateMultipleQuestsWithoutLoadingResources(const CArray<CCharString>&) const { abort(); }
    void DeactivateQuest(const CCharString&, unsigned long) const { abort(); }
    void DeactivateQuestLater(const CCharString&, unsigned long) const { abort(); }
    void PrepareQuestsWhenFinalQuestIsActivated(const CCharString&) const { abort(); }
    void PrepareQuestsWhenFinalQuestIsCompleted() const { abort(); }
    bool IsQuestActive(const CCharString&) const { abort(); }
    bool IsQuestRegistered(const CCharString&) const { abort(); }
    bool IsQuestCompleted(const CCharString&) const { abort(); }
    bool IsQuestFailed(const CCharString&) const { abort(); }
    void SetQuestAsCompleted(const CCharString&, bool, bool, bool) const { abort(); }
    void SetQuestAsFailed(const CCharString&, bool, const CWideString&, bool) const { abort(); }
    void SetQuestAsPersistent(const CCharString&, bool) const { abort(); }
    const CCharString& GetExclusiveQuestScriptName() const { abort(); }
    void AddQuestCard(const CCharString&, const CCharString&, bool, bool) const { abort(); }
    void RemoveQuestCardFromGuild(const CCharString&) const { abort(); }
    void RemoveQuestCardFromHero(const CCharString&) const { abort(); }
    void GiveHeroQuestCardDirectly(const CCharString&, const CCharString&, bool) const { abort(); }
    void SetQuestCardGoldReward(const CCharString&, long) const { abort(); }
    void SetQuestCardRenownReward(const CCharString&, long) const { abort(); }
    void RemoveAllAvailableQuestCardsFromGuild() const { abort(); }
    void FailAllActiveQuests() const { abort(); }
    void GetAllActiveQuestInfo(std::vector<CCharString,std::allocator<CCharString> >&, std::vector<CCharString,std::allocator<CCharString> >&) const { abort(); }
    void AddFeatCard(long, const CCharString&, const CCharString&) const { abort(); }
    void AddBoast(const CCharString&, long, long, long, bool, const CCharString&, long) const { abort(); }
    void RemoveBoast(long, const CCharString&) const { abort(); }
    void SetBoastAsFailed(long, const CCharString&) const { abort(); }
    void SetBoastAsCompleted(long, const CCharString&) const { abort(); }
    bool IsBoastTaken(long, const CCharString&) const { abort(); }
    void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, long) const { abort(); }
    void KickOffQuestStartScreen(const CCharString&, bool, bool) const { abort(); }
    void KickOffDeathScreen() const { abort(); }
    void KickOffCreditsScreen(CCharString&) const { abort(); }
    void SetPreferredQuickAccessItem(const CCharString&, long, long) const { abort(); }
    CCharString GetDeathRecoveryMarkerName() const { abort(); }
    void SetDeathRecoveryMarkerName(const CCharString&) const { abort(); }
    void ResetDeathRecoveryMarkerNameToDefault() const { abort(); }
    bool IsToFailQuestOnDeath() const { abort(); }
    void SetWhetherToFailQuestOnDeath(bool) const { abort(); }
    void ResetWhetherToFailQuestOnDeathToDefault() const { abort(); }
    CScriptThing GetMostRecentValidUsedTarget() const { abort(); }
    CCharString GetMostRecentValidUsedTargetName() const { abort(); }
    void DisplayQuestInfo(bool) const { abort(); }
    void SetQuestInfoName(const char*) const { abort(); }
    void SetQuestInfoText(const char*) const { abort(); }
    long AddQuestInfoBar(float, float, const CRGBColour&, const CRGBColour&, const CCharString&, const CCharString&, float) const { abort(); }
    long AddQuestInfoBarHealth(const CScriptThing&, const CRGBColour&, const CCharString&, float) const { abort(); }
    long AddQuestInfoTimer(const CTimer&, const CCharString&, float) const { abort(); }
    long AddQuestInfoCounter(const CCounter&, const CCharString&, float) const { abort(); }
    long AddQuestInfoCounter(const CCharString&, long, float) const { abort(); }
    long AddQuestInfoCounterList(const CCharString&, long, float) const { abort(); }
    long AddQuestInfoTick(const CCharString&, bool, float) const { abort(); }
    long AddQuestInfoTick(EGameAction, bool, float) const { abort(); }
    void UpdateQuestInfoBar(long, float, float, float) const { abort(); }
    void ChangeQuestInfoBarColour(long, const CRGBColour&, const CRGBColour&) const { abort(); }
    void UpdateQuestInfoTimer(long, float) const { abort(); }
    void UpdateQuestInfoCounter(long, long, long) const { abort(); }
    void UpdateQuestInfoCounterList(long, long, long) const { abort(); }
    void UpdateQuestInfoTick(long, bool) const { abort(); }
    void RemoveQuestInfoElement(long) const { abort(); }
    void RemoveAllQuestInfoElements() const { abort(); }
    void DisplayTime(bool) const { abort(); }
    void DisplayMoneyBag(bool) const { abort(); }
    void DisplayMiniGameInfo(bool, EMiniGameType) const { abort(); }
    void UpdateMiniGameInfoBar(float) const { abort(); }
    bool IsEntityPickPocketable(const CScriptThing&) const { abort(); }
    bool IsEntityPickLockable(const CScriptThing&) const { abort(); }
    bool IsEntityStealable(const CScriptThing&) const { abort(); }
    void EntitySetAsPickPocketed(const CScriptThing&) const { abort(); }
    void EntitySetAsPickLocked(const CScriptThing&) const { abort(); }
    void EntitySetAsStolen(const CScriptThing&) const { abort(); }
    void MiniMapAddMarker(const CScriptThing&, const CCharString&) const { abort(); }
    void MiniMapSetMarkerGraphic(const CScriptThing&, const CCharString&) const { abort(); }
    void MiniMapRemoveMarker(const CScriptThing&) const { abort(); }
    void MiniMapRemoveAllMarkers() const { abort(); }
    void MiniMapAllowRouteBetweenRegions(const CCharString&, const CCharString&, bool) const { abort(); }
    void MiniMapSetAsEnabled(bool) const { abort(); }
    void EntitySetAsHiddenOnMiniMap(const CScriptThing&, bool) const { abort(); }
    void SetHUDEnabled(bool) const { abort(); }
    bool TextEntryExists(const CCharString&) const { abort(); }
    CCharString GetValidTextEntryNameWithAttitude(const CScriptThing&, const CCharString&) const { abort(); }
    void SetThingHasInformation(const CScriptThing&, bool, bool, bool) const { abort(); }
    void EntitySetWillBeUsingNarrator(const CScriptThing&, const CCharString&) const { abort(); }
    void EntityResetAsPureAINarrator(const CScriptThing&) const { abort(); }
    void RemoveConversation(long, bool) const { abort(); }
    bool IsConversationActive(long) const { abort(); }
    void PlayAVIMovie(const CCharString&) const { abort(); }
    void FixMovieSequenceCamera(bool) const { abort(); }
    void FadeScreenOutUntilNextCallToFadeScreenIn(float, float) { abort(); }
    bool FadeScreenOut(float, float, CRGBColour) { abort(); }
    void FadeScreenIn() { abort(); }
    bool IsScreenFadingOut() const { abort(); }
    void Pause(float) const { abort(); }
    void EndCutFade() { abort(); }
    void EndLetterBox() { abort(); }
    void PauseAllEntities(bool) { abort(); }
    void SetAllowScreenFadingOnNextRegionChange(bool) { abort(); }
    void SetAllowScreenFadingIfAlreadyFaded(bool) { abort(); }
    void SetToKeepHeroAbilitiesDuringCutscenes(bool) const { abort(); }
    void SetToDisplayTutorialsDuringCutscenes(bool) const { abort(); }
    void SetCutsceneMode(bool, bool) const { abort(); }
    bool IsInCutscene() const { abort(); }
    void SetCutsceneSkippable(bool) const { abort(); }
    void SetCutsceneSkippableWhilePaused(bool) const { abort(); }
    void SetCutsceneActionMode(bool, const CCharString&) const { abort(); }
    void PreloadNewScene(float) const { abort(); }
    void StartProgressDisplay() const { abort(); }
    void StopProgressDisplay() const { abort(); }
    void SetScreenMessagesEnabled(bool) const { abort(); }
    bool IsHeroControlledByPlayer() const { abort(); }
    bool IsInMovieSequence() const { abort(); }
    void CancelAbilitiesForCutscene() const { abort(); }
    void ResumeAbilitiesForCutscene() const { abort(); }
    void CancelUsingAbility(EHeroAbility) const { abort(); }
    void SetAbilityAvailability(EHeroAbility, bool) const { abort(); }
    void SetEnvironmentalEffectsAlwaysUpdate(bool) const { abort(); }
    void SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden(bool) const { abort(); }
    void RemoveDeadCreature(const CCharString&) const { abort(); }
    void CameraSetCameraPreloadFlag(bool) const { abort(); }
    void CameraCircleAroundThing(const CScriptThing&, const C3DVector&, float) const { abort(); }
    void CameraCircleAroundPos(const C3DVector&, const C3DVector&, float) const { abort(); }
    void CameraMoveToPosAndLookAtPos(const C3DVector&, const C3DVector&, float) const { abort(); }
    void CameraMoveToPosAndLookAtThing(const C3DVector&, const CScriptThing&, float) const { abort(); }
    void CameraMoveBetweenLookingAt(const C3DVector&, const C3DVector&, const C3DVector&, float, float) const { abort(); }
    void CameraMoveBetweenLookingAt(const C3DVector&, const C3DVector&, const CScriptThing&, float, float) const { abort(); }
    void CameraMoveBetweenLookFromAndLookTo(const C3DVector&, const C3DVector&, const C3DVector&, const C3DVector&, float) const { abort(); }
    void CameraUseCameraPoint(const CCharString&, const CScriptThing&, float, long, long) const { abort(); }
    void CameraUseCameraPoint(const CScriptThing&, const CScriptThing&, float, long, long) const { abort(); }
    void CameraUseCameraPoint(const CCharString&, const C3DVector*, const CRightHandedSet*, float, long, long) const { abort(); }
    void CameraUseCameraPoint(const CScriptThing&, const C3DVector*, const CRightHandedSet*, float, long, long) const { abort(); }
    void CameraDoConversation(const CScriptThing&, const CScriptThing&, ECameraOp, bool) const { abort(); }
    void CameraDefault() { abort(); }
    void CameraResetToViewBehindHero(float) { abort(); }
    bool IsCameraInScriptedMode() const { abort(); }
    void CameraUseScreenEffect(float, float, float) const { abort(); }
    void CameraCancelScreenEffect() const { abort(); }
    bool IsCameraPosOnScreen(const C3DVector&) const { abort(); }
    float GetGameAngleXY() const { abort(); }
    void CameraEarthquakeIntensityAtPos(const C3DVector&, float, float) const { abort(); }
    void CameraShake(float, float) const { abort(); }
    void OpenDoor(const CScriptThing&) const { abort(); }
    void CloseDoor(const CScriptThing&) const { abort(); }
    void OpenHouseDoors(const CScriptThing&) const { abort(); }
    void CloseHouseDoors(const CScriptThing&) const { abort(); }
    void JamDoor(const CScriptThing&) const { abort(); }
    void SetDoorTriggerType(const CScriptThing&, EDoorTriggerType) const { abort(); }
    void OverrideAutomaticHouseLocking(const CScriptThing&, bool) const { abort(); }
    void SetHouseOwnedByPlayer(const CScriptThing&, bool, bool) const { abort(); }
    void SetBuyableHouseAsScripted(const CScriptThing&, bool) const { abort(); }
    bool IsChestOpen(const CScriptThing&) const { abort(); }
    bool OpenChest(const CScriptThing&, bool) const { abort(); }
    void CloseChest(const CScriptThing&) const { abort(); }
    long GetNumberOfKeysNeededToUnlockChest(const CScriptThing&, CCharString&) const { abort(); }
    void DisplayLockedChestMessage(const CScriptThing&) const { abort(); }
    void SetTrophyAsMountable(const CScriptThing&, bool) const { abort(); }
    void SetVillageLimbo(const CScriptThing&, bool) const { abort(); }
    void SetCreatureNotReload(const CScriptThing&) const { abort(); }
    bool IsSleepingTime(const CScriptThing&) const { abort(); }
    void EnableGuards(const CScriptThing&, bool) const { abort(); }
    void EnableVillagerDefTypes(const CScriptThing&, bool, const CCharString&) const { abort(); }
    CScriptThing TryToRespawnDefNamed(const CScriptThing&, const CCharString&, const C3DVector&) const { abort(); }
    void ClearHeroEnemyOfGuards(const CScriptThing&) const { abort(); }
    void SetThingAsUsable(const CScriptThing&, bool) const { abort(); }
    void SetThingHomeBuilding(const CScriptThing&, const CScriptThing&) const { abort(); }
    void SetVillageAttitude(const CScriptThing&, EScriptVillageAttitude) const { abort(); }
    void AddCrimeCommitted(const CScriptThing&, ECrime, bool, const CScriptThing*, const CScriptThing*, EOpinionPostDeedType) const { abort(); }
    void ClearThingBestEnemyTarget(const CScriptThing&) const { abort(); }
    void EntitySetInLimbo(const CScriptThing&, bool, bool) const { abort(); }
    bool IsEntityInLimbo(const CScriptThing&) const { abort(); }
    bool EntityGetShotStrikePos(const CScriptThing&, C3DVector&) const { abort(); }
    void EntitySetNegateAllHits(const CScriptThing&, bool) const { abort(); }
    void EntitySetEvadeAllHits(const CScriptThing&, bool) const { abort(); }
    void EntitySetAbleToBeEngagedInCombat(const CScriptThing&, bool) const { abort(); }
    void EntitySetAlwaysBlockAttacksFromThing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
    void EntitySetAttackThingImmediately(const CScriptThing&, const CScriptThing&, bool, bool) const { abort(); }
    void EntitySetCombatType(const CScriptThing&, const CCharString&) const { abort(); }
    void EntityResetCombatTypeToDefault(const CScriptThing&) const { abort(); }
    void EntitySetMaxNumberOfAttackers(const CScriptThing&, long) const { abort(); }
    void EntityClearMaxNumberOfAttackers(const CScriptThing&) const { abort(); }
    void EntityAttachToScript(const CScriptThing&, const CCharString&) const { abort(); }
    void EntitySetCombatAbility(const CScriptThing&, float) const { abort(); }
    void EntitySetRangedTarget(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntityClearRangedTarget(const CScriptThing&) const { abort(); }
    void EntitySetTargetable(const CScriptThing&, bool) const { abort(); }
    void EntitySetTargetingType(const CScriptThing&, ETargetingType) const { abort(); }
    void EntitySetTargetingValidTargetWithoutLOS(const CScriptThing&, bool) const { abort(); }
    void EntityTeleportToThing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
    void EntityTeleportToPosition(const CScriptThing&, const C3DVector&, float, bool, bool) const { abort(); }
    void EntitySetFacingAngle(const CScriptThing&, float, bool) const { abort(); }
    void EntitySetFacingAngleTowardsThing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
    void EntitySetPerceptionVariables(const CScriptThing&, float, float, float) const { abort(); }
    void SetThingPersistent(const CScriptThing&, bool) const { abort(); }
    void EntitySetThingAsWantingMoney(const CScriptThing&, long) const { abort(); }
    void EntitySetAppearanceMorphSeed(const CScriptThing&, long) const { abort(); }
    void SetEntityAsRegionFollowing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
    void SetEntityAsFollowingHeroThroughTeleporters(const CScriptThing&, bool) const { abort(); }
    void EntitySetAppearanceSeed(const CScriptThing&, unsigned long) const { abort(); }
    void EntityGetAppearanceSeed(const CScriptThing&, unsigned long&) const { abort(); }
    void EntitySetAsForSale(const CScriptThing&, bool) const { abort(); }
    void EntitySetStockItemPrice(const CScriptThing&, long) const { abort(); }
    long EntityGetStockItemPrice(const CScriptThing&) const { abort(); }
    void EntityPlayObjectAnimation(const CScriptThing&, const CCharString&, bool) const { abort(); }
    void EntitySetMaxRunningSpeed(const CScriptThing&, float) const { abort(); }
    void EntitySetMaxWalkingSpeed(const CScriptThing&, float) const { abort(); }
    void EntityResetMaxRunningSpeed(const CScriptThing&) const { abort(); }
    void EntityResetMaxWalkingSpeed(const CScriptThing&) const { abort(); }
    void EntityAttachToVillage(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntitySetAsSittingOnFloor(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsHavingBoundHands(CScriptThing&, bool) const { abort(); }
    void EntitySetAsRemoveAllMovementBlockingModes(CScriptThing&) const { abort(); }
    void EntitySetAsScared(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsDrunk(CScriptThing&, bool) const { abort(); }
    void EntityForceToLookAtThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntityForceToLookAtCamera(const CScriptThing&, bool) const { abort(); }
    void EntityForceToLookAtNothing(const CScriptThing&) const { abort(); }
    void EntityResetForceToLookAt(const CScriptThing&) const { abort(); }
    void EntitySetShotAccuracyPercentage(const CScriptThing&, long) const { abort(); }
    CScriptThing EntityGetStandingOnThing(const CScriptThing&) const { abort(); }
    CScriptThing EntityGetStandingInsideBuilding(const CScriptThing&) const { abort(); }
    void EntityDropGenericBox(const CScriptThing&) const { abort(); }
    void EntitySheatheWeapons(const CScriptThing&, bool) const { abort(); }
    void EntityUnsheatheWeapons(const CScriptThing&, bool) const { abort(); }
    void EntityUnsheatheMeleeWeapon(const CScriptThing&, bool) const { abort(); }
    void EntityUnsheatheRangedWeapon(const CScriptThing&, bool) const { abort(); }
    void EntitySetAlpha(const CScriptThing&, float, bool) const { abort(); }
    void EntitySetAsDrawable(const CScriptThing&, bool) const { abort(); }
    void EntitySetCutsceneBehaviour(const CScriptThing&, ECutsceneBehaviour) const { abort(); }
    ESex EntityGetSex(const CScriptThing&) const { abort(); }
    void EntitySetAsAbleToWalkThroughSolidObjects(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsRespondToHit(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsDamageable(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsKillable(const CScriptThing&, bool, bool) const { abort(); }
    void EntitySetAsLocked(const CScriptThing&, bool) const { abort(); }
    void EntityDecapitate(const CScriptThing&) const { abort(); }
    void EntityGiveGold(const CScriptThing&, long) const { abort(); }
    void EntitySetAllowBossPhaseChanges(const CScriptThing&, bool) const { abort(); }
    long EntityGetBossPhase(const CScriptThing&) const { abort(); }
    void EntitySetBossPhase(const CScriptThing&, long) const { abort(); }
    void EntityResetCreatureMode(const CScriptThing&) const { abort(); }
    bool EntitySetAsReceivingEvents(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsToAddToComboMultiplierWhenHit(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsToAddToStatChangesWhenHit(const CScriptThing&, bool) const { abort(); }
    void EntityLeaveCombatStance(const CScriptThing&) const { abort(); }
    void EntitySetAsUseMovementInActions(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsDisplayingEmoteIcon(const CScriptThing&, bool) const { abort(); }
    void EntitySetAsCollidableToThings(const CScriptThing&, bool) const { abort(); }
    void EntityEnableGravity(const CScriptThing&, bool) const { abort(); }
    void EntitySetLightAsOn(const CScriptThing&, bool) const { abort(); }
    void EntityFadeOut(const CScriptThing&, float) const { abort(); }
    void EntityFadeIn(const CScriptThing&, float) const { abort(); }
    void EntityBeginLoadingAnimation(const CScriptThing&, const CCharString&) const { abort(); }
    void EntityBeginLoadingBasicAnimations(const CScriptThing&) const { abort(); }
    bool EntityCastForcePush(const CScriptThing&, bool) const { abort(); }
    void EntityCastLightningAtTarget(const CScriptThing&, const CScriptThing&) const { abort(); }
    void BeginLoadingMesh(const CCharString&) const { abort(); }
    bool EntityWillTeleportToArea(const CScriptThing&, C3DVector, float, float) const { abort(); }
    void EntityStartScreamerSuperAttackThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntityEndScreamerSuperAttackThing(const CScriptThing&) const { abort(); }
    void SetHeroGuideToShowQuestCardsWhenSpokenTo(bool) { abort(); }
    void SetLightColour(const CScriptThing&, const CRGBColour&) const { abort(); }
    void CreatureGeneratorSetFamily(const CScriptThing&, const CCharString&) const { abort(); }
    void CreatureGeneratorTrigger(const CScriptThing&) const { abort(); }
    void CreatureGeneratorSetAlwaysCreateCreaturesOnTrigger(const CScriptThing&, bool) const { abort(); }
    bool CreatureGeneratorIsDepleted(const CScriptThing&) const { abort(); }
    bool CreatureGeneratorIsDestroyed(const CScriptThing&) const { abort(); }
    void CreatureGeneratorSetGeneratedCreatureScriptName(const CScriptThing&, const CCharString&) const { abort(); }
    void CreatureGeneratorSetNumTriggers(const CScriptThing&, long) const { abort(); }
    long CreatureGeneratorGetNumGeneratedCreatures(const CScriptThing&) const { abort(); }
    bool CreatureGeneratorAreAllCreaturesAlive(const CScriptThing&) const { abort(); }
    void CreatureGeneratorAddTriggerer(const CScriptThing&, const CScriptThing&) const { abort(); }
    void CreatureGeneratorRemoveTriggerer(const CScriptThing&, const CScriptThing&) const { abort(); }
    void SetCreatureGeneratorEnabled(const CScriptThing&, bool) const { abort(); }
    void SetCreatureGeneratorsEnabled(const CCharString&, bool) const { abort(); }
    void SetCreatureGeneratorsEnabledDuringScript(const CCharString&, bool) const { abort(); }
    void SetCreatureGeneratorsCreatureGroupAsEnabled(ECreatureGroup, bool) const { abort(); }
    bool IsCreatureGenerationEnabledForRegion(const CCharString&) const { abort(); }
    bool IsCreatureFlying(const CScriptThing&) const { abort(); }
    void SetTeleporterAsActive(const CScriptThing&, bool) const { abort(); }
    bool IsTeleporterActive(const CScriptThing&) const { abort(); }
    void SetTeleportingAsActive(bool) const { abort(); }
    bool IsTeleportingActive() const { abort(); }
    void SetRegionExitAsActive(const CScriptThing&, bool) const { abort(); }
    void SetRegionEntranceAsActive(const CScriptThing&, bool) const { abort(); }
    void SetRegionTextDisplayAsActive(bool) const { abort(); }
    void SetHeroSleepingAsEnabled(bool) const { abort(); }
    bool IsHeroSleepingEnabled() const { abort(); }
    void SetExperienceSpendingAsEnabled(bool) const { abort(); }
    void SetMoralityChangingAsEnabled(bool) const { abort(); }
    void SetSummonerDeathExplosionAffectsHero(bool) const { abort(); }
    CScriptThing GetNearestEnabledDiggingSpot(const CScriptThing&) const { abort(); }
    bool IsDiggingSpotEnabled(const CScriptThing&) const { abort(); }
    bool IsDiggingSpotHidden(const CScriptThing&) const { abort(); }
    void SetDiggingSpotAsHidden(const CScriptThing&, bool) const { abort(); }
    bool CheckForCameraMessage(const CCharString&) const { abort(); }
    void WaitForCameraMessage(const CCharString&) const { abort(); }
    void SetThingAsConscious(const CScriptThing&, bool, const CCharString&) const { abort(); }
    void SetFireToThing(const CScriptThing&) const { abort(); }
    void ExtinguishFiresOnThing(const CScriptThing&) const { abort(); }
    bool IsThingOnFire(const CScriptThing&) const { abort(); }
    void AddItemToContainer(const CScriptThing&, const CCharString&) const { abort(); }
    void RemoveItemFromContainer(const CScriptThing&, const CCharString&) const { abort(); }
    void EntitySetDeathContainerAsEnabled(const CScriptThing&, bool) const { abort(); }
    void GetItemDefNamesFromContainer(const CScriptThing&, std::vector<CCharString,std::allocator<CCharString> >&) const { abort(); }
    void SetCreatureBrain(const CScriptThing&, const CCharString&) const { abort(); }
    void EntitySetStategroupEnabled(const CScriptThing&, const CCharString&, bool) const { abort(); }
    void EntitySetAllStategroupsEnabled(const CScriptThing&, bool) const { abort(); }
    void EntitySetCombatEnabled(const CScriptThing&, bool) const { abort(); }
    void EntitySetSleepEnabled(const CScriptThing&, bool) const { abort(); }
    void EntitySetOpinionReactionsEnabled(const CScriptThing&, bool) const { abort(); }
    void EntitySetDeedReactionsEnabled(const CScriptThing&, bool) const { abort(); }
    void DebugGetAllTextEntriesForTargetedThing(std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long> >&) const { abort(); }
    void EntitySetThingAsEnemyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntityUnsetThingAsEnemyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntitySetThingAsAllyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntityUnsetThingAsAllyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntitySetInFaction(const CScriptThing&, const CCharString&) const { abort(); }
    void SetFactionAsAlliedToFaction(const CCharString&, const CCharString&) const { abort(); }
    void SetFactionAsNeutralToFaction(const CCharString&, const CCharString&) const { abort(); }
    void SetFactionAsEnemyToFaction(const CCharString&, const CCharString&) const { abort(); }
    bool AreEntitiesEnemies(const CScriptThing&, const CScriptThing&) const { abort(); }
    EOpinionAttitudeType GetNextInOpinionAttitudeGraph(EOpinionAttitudeType) const { abort(); }
    void GetOpinionAttitudeAsString(EOpinionAttitudeType, CCharString&) const { abort(); }
    EOpinionAttitudeType EntityGetOpinionAttitudeToPlayer(const CScriptThing&) const { abort(); }
    void EntityGetOpinionAttitudeToPlayerAsString(const CScriptThing&, CCharString&) const { abort(); }
    float EntityGetOpinionOfPlayer(const CScriptThing&, EOpinion) const { abort(); }
    void EntitySetOpinionReactionMask(const CScriptThing&, long) const { abort(); }
    void EntitySetOpinionReactionMask(const CScriptThing&, const CCharString&) const { abort(); }
    void EntitySetOpinionDeedMask(const CScriptThing&, long) const { abort(); }
    void EntitySetOpinionDeedMask(const CScriptThing&, const CCharString&) const { abort(); }
    void EntitySetOpinionDeedTypeEnabled(const CScriptThing&, EOpinionDeedType, bool) const { abort(); }
    void EntitySetOpinionAttitudeEnabled(const CScriptThing&, EOpinionAttitudeType, bool) const { abort(); }
    void EntitySetOpinionReactionEnabled(const CScriptThing&, EOpinionReactionType, bool) const { abort(); }
    void EntitySetPersonalityOverride(const CScriptThing&, const CCharString&) const { abort(); }
    void EntitySetPersonalityOverride(const CScriptThing&, long) const { abort(); }
    void EntityClearPersonalityOverride(const CScriptThing&) const { abort(); }
    void EntitySetAsOpinionSource(const CScriptThing&, const CCharString&) const { abort(); }
    void EntitySetAsOpinionSource(const CScriptThing&, long) const { abort(); }
    void EntityUnsetAsOpinionSource(const CScriptThing&, bool) const { abort(); }
    void OpinionSourceSetAsExclusive(const CScriptThing&, bool) const { abort(); }
    void OpinionSourceSetAsAttentionGrabbing(const CScriptThing&, bool) const { abort(); }
    void EntityPostOpinionDeedToAll(const CScriptThing&, EOpinionDeedType) const { abort(); }
    void EntityPostOpinionDeedToRecipient(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const { abort(); }
    void EntityPostOpinionDeedToRecipientVillage(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const { abort(); }
    long EntityPostOpinionDeedKeepSearchingForWitnesses(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const { abort(); }
    void RemoveOpinionDeedStillSearchingForWitnesses(const CScriptThing&, long) const { abort(); }
    bool IsDeedWitnessed(long) const { abort(); }
    bool CanThingBe_Seen_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    bool CanThingBe_NearlySeen_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    bool CanThingBe_Smelled_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    bool CanThingBe_Heard_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    bool IsThingAwareOfOtherThingInAnyWay(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntitySetAsAwareOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
    void EntitySetSoundRadius(const CScriptThing&, float) const { abort(); }
    void EntitySetSmellRadius(const CScriptThing&, float) const { abort(); }
    void EntitySetSightRadius(const CScriptThing&, float) const { abort(); }
    void EntitySetExtendedSightRadius(const CScriptThing&, float) const { abort(); }
    void EntitySetGiveUpChaseRadius(const CScriptThing&, float) const { abort(); }
    float EntityGetHearingRadius(const CScriptThing&) const { abort(); }
    bool ManuallyTriggerTrap(const CScriptThing&) const { abort(); }
    bool ManuallyResetTrap(const CScriptThing&) const { abort(); }
    void SetTimeOfDay(float) const { abort(); }
    long GetTimeOfDay() const { abort(); }
    void SetTimeAsStopped(bool, long&) const { abort(); }
    void FastForwardTimeTo(float, float) const { abort(); }
    bool IsTimeOfDayBetween(long, long) const { abort(); }
    long GetDayOfWeek() const { abort(); }
    long GetDayCount() const { abort(); }
    long GetWorldFrame() const { abort(); }
    long GetConstantFPS() const { abort(); }
    CCharString GetActiveQuestName() const { abort(); }
    void TransitionToTheme(const CCharString&, float) const { abort(); }
    void ResetToDefaultTheme(float) const { abort(); }
    void TransitionToThemeAllInternals(const CCharString&, float) const { abort(); }
    void ResetToDefaultThemeAllInternals(float) const { abort(); }
    void TransitionToThemeExternals(const CCharString&, float) const { abort(); }
    void ResetToDefaultThemeExternals(float) const { abort(); }
    void SetEnvironmentThemeWeightAllChannels(const CCharString&, float) const { abort(); }
    void SetEnvironmentThemeWeightAllInternals(const CCharString&, float) const { abort(); }
    void SetEnvironmentThemeWeightExternals(const CCharString&, float) const { abort(); }
    void SetSoundThemesAsEnabledForRegion(const CCharString&, bool) const { abort(); }
    void SetAllSoundsAsMuted(bool) const { abort(); }
    void* RadialBlurFadeTo(float, C3DVector, float, C3DVector, float, float, float) const { abort(); }
    void* RadialBlurFadeTo(float, float, float, float, float, float, float) const { abort(); }
    void RadialBlurFadeOut(float, void*) const { abort(); }
    bool IsRadialBlurFadeActive() const { abort(); }
    void CancelRadialBlurFade() const { abort(); }
    void RadialBlurSetCenterWorldPos(void*, const C3DVector&) const { abort(); }
    void* DisplacementMonochromeEffectColourFadeTo(float, const CRGBFloatColour&) const { abort(); }
    void DisplacementMonochromeEffectColourFadeOut(float, void*) const { abort(); }
    void* ScreenFilterFadeTo(float, float, float, float, float, const CRGBFloatColour&, const std::vector<CScreenFilterSThingByPass,std::allocator<CScreenFilterSThingByPass> >&) const { abort(); }
    void ScreenFilterFadeOut(float, void*) const { abort(); }
    void SetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing&, void*) const { abort(); }
    void UnSetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing&) const { abort(); }
    bool IsGiftRomantic(const CCharString&) const { abort(); }
    bool IsGiftFriendly(const CCharString&) const { abort(); }
    bool IsGiftOffensive(const CCharString&) const { abort(); }
    bool IsThingABed(const CScriptThing&) const { abort(); }
    bool IsThingAChest(const CScriptThing&) const { abort(); }
    bool IsThingADoor(const CScriptThing&) const { abort(); }
    bool IsThingSmashable(const CScriptThing&) const { abort(); }
    bool IsThingSearchable(const CScriptThing&) const { abort(); }
    void ApplyScriptBrush(const CCharString&) const { abort(); }
    void EnableDecals(bool) const { abort(); }
    unsigned long PlayCriteriaSoundOnThing(const CScriptThing&, const CCharString&) const { abort(); }
    unsigned long PlaySoundOnThing(const CScriptThing&, const CCharString&) const { abort(); }
    unsigned long PlaySoundAtPos(const C3DVector&, const CCharString&) const { abort(); }
    unsigned long Play2DSound(const CCharString&) const { abort(); }
    bool IsSoundPlaying(unsigned long) const { abort(); }
    void EnableSounds(bool) const { abort(); }
    void StopSound(unsigned long) const { abort(); }
    void OverrideMusic(EMusicSetType, bool, bool) const { abort(); }
    void StopOverrideMusic(bool) const { abort(); }
    void CacheMusicSet(EMusicSetType) const { abort(); }
    void EnableDangerMusic(bool) const { abort(); }
    bool IsDangerMusicEnabled() const { abort(); }
    void StartCountdownTimer(float) const { abort(); }
    float GetCountdownTimer() const { abort(); }
    void AutoSaveCheckPoint() const { abort(); }
    void AutoSaveQuestStart() const { abort(); }
    void AutoSave() const { abort(); }
    void SetSavingAsEnabled(bool) const { abort(); }
    bool IsSavingEnabled() const { abort(); }
    void SetSaveGameMarkerPos(const C3DVector&) const { abort(); }
    void ResetToFrontEnd() const { abort(); }
    void SetGuildSealRecallLocation(const C3DVector&, float) const { abort(); }
    C3DVector GetGuildSealRecallPos() const { abort(); }
    float GetGuildSealRecallAngleXY() const { abort(); }
    void SetReadableObjectText(const CScriptThing&, const CWideString&) const { abort(); }
    void SetReadableObjectTextTag(const CScriptThing&, const CCharString&) const { abort(); }
    CWideString GetFormattedString(const CCharString&, const std::vector<CWideString,std::allocator<CWideString> >&) const { abort(); }
    CWideString GetTextString(const CCharString&) const { abort(); }
    void AddRumourCategory(const CCharString&) const { abort(); }
    void AddNewRumourToCategory(const CCharString&, const CCharString&) const { abort(); }
    void RemoveRumourCategory(const CCharString&) const { abort(); }
    void SetCategoryActivity(const CCharString&, bool) const { abort(); }
    void AddGossipVillage(const CCharString&, const CCharString&) const { abort(); }
    void AddGossipFactionToCategory(const CCharString&, const CCharString&) const { abort(); }
    void SetIsGossipForPlayer(const CCharString&, bool) const { abort(); }
    void SetIsGossipForPlayer(CCharString, bool) { abort(); }
    void UpdateOnlineScore_Archery(float) const { abort(); }
    void UpdateOnlineScore_ChickenKick(float) const { abort(); }
    void UpdateOnlineScore_ChapelOrTemple(float) const { abort(); }
    void UpdateOnlineScore_FishingCompo(float) const { abort(); }
    void UpdateScore_FishingCompetition(float) const { abort(); }
    float GetBestTimePairs() const { abort(); }
    float GetBestTimeSorting() const { abort(); }
    long GetBestScoreBlackjack() const { abort(); }
    long GetBestScoreCoinGolfOakVale() const { abort(); }
    long GetBestScoreCoinGolfSnowSpire() const { abort(); }
    long GetBestScoreShoveHaPenny() const { abort(); }
    float GetBestTimeGuessTheAddition() const { abort(); }
    bool IsHeroInTavernGame() const { abort(); }
    long GetNumHousesOwned() const { abort(); }
    void StartSneaking() const { abort(); }
    long GetStealDuration(const CScriptThing&) const { abort(); }
    void SetUseableByHero(const CScriptThing&, bool) const { abort(); }
    void SetOwnedByHero(const CScriptThing&, bool) const { abort(); }
    void SetTavernTableAvailableForUse(const CScriptThing&, bool) const { abort(); }
    void SetIsThingTurncoatable(const CScriptThing&, bool) const { abort(); }
    void SetIsThingForcePushable(const CScriptThing&, bool) const { abort(); }
    void SetIsThingLightningable(const CScriptThing&, bool) const { abort(); }
    void SetIsThingEpicSpellable(const CScriptThing&, bool) const { abort(); }
    bool IsThingTurncoated(const CScriptThing&) const { abort(); }
    void AddCreatureScriptedMode(const CScriptThing&, const CCharString&) const { abort(); }
    void RemoveCreatureScriptedMode(const CScriptThing&) const { abort(); }
    void ForceShipsVisible() const { abort(); }
    bool GetSleepingPositionAndOrientationFromBed(const CScriptThing&, const CScriptThing&, C3DVector&, C3DVector&) { abort(); }
    void SetBedAvailability(const CScriptThing&, bool) { abort(); }
    void RepopulateVillage(const CScriptThing&) const { abort(); }
    void SmashAllWindowsWithinRadiusOfPoint(const C3DVector&, float) { abort(); }
    CScriptThing SetResidency(const CScriptThing&, bool) { abort(); }
    void SetThankingPhrase(CScriptThing, unsigned long) { abort(); }
    unsigned long GetThankingPhrase(CScriptThing) { abort(); }
    void ResetThankingPhrase(CScriptThing) { abort(); }
    void SetIgnoringPhrase(CScriptThing, unsigned long) { abort(); }
    unsigned long GetIgnoringPhrase(CScriptThing) { abort(); }
    void ResetIgnoringPhrase(CScriptThing) { abort(); }
    void SetWanderCentrePoint(CScriptThing, C3DVector) { abort(); }
    C3DVector GetWanderCentrePoint(CScriptThing) { abort(); }
    void ResetWanderCentrePoint(CScriptThing) { abort(); }
    void SetWanderMinDistance(CScriptThing, float) { abort(); }
    float GetWanderMinDistance(CScriptThing) { abort(); }
    void ResetWanderMinDistance(CScriptThing) { abort(); }
    void SetWanderMaxDistance(CScriptThing, float) { abort(); }
    float GetWanderMaxDistance(CScriptThing) { abort(); }
    void ResetWanderMaxDistance(CScriptThing) { abort(); }
    void SetGossipCounter(CScriptThing, long) { abort(); }
    long GetGossipCounter(CScriptThing) { abort(); }
    void ResetGossipCounter(CScriptThing) { abort(); }
    void SetMaxGossipPhrase(CScriptThing, long) { abort(); }
    long GetMaxGossipPhrase(CScriptThing) { abort(); }
    void ResetMaxGossipPhrase(CScriptThing) { abort(); }
    void SetWarningPhrase(CScriptThing, unsigned long) { abort(); }
    unsigned long GetWarningPhrase(CScriptThing) { abort(); }
    void ResetWarningPhrase(CScriptThing) { abort(); }
    void SetBeerRequestPhrase(CScriptThing, unsigned long) { abort(); }
    unsigned long GetBeerRequestPhrase(CScriptThing) { abort(); }
    void ResetBeerRequestPhrase(CScriptThing) { abort(); }
    void SetScriptingStateGroup(CScriptThing, EScriptingStateGroups) { abort(); }
    EScriptingStateGroups GetScriptingStateGroup(CScriptThing) { abort(); }
    void ResetScriptingStateGroup(CScriptThing) { abort(); }
    void SetMaxHeroReactionDistance(CScriptThing, float) { abort(); }
    float GetMaxHeroReactionDistance(CScriptThing) { abort(); }
    void ResetMaxHeroReactionDistance(CScriptThing) { abort(); }
    void SetActionFrequency(CScriptThing, long) { abort(); }
    long GetActionFrequency(CScriptThing) { abort(); }
    void ResetActionFrequency(CScriptThing) { abort(); }
    void SetActionFrequencyVariation(CScriptThing, float) { abort(); }
    float GetActionFrequencyVariation(CScriptThing) { abort(); }
    void ResetActionFrequencyVariation(CScriptThing) { abort(); }
    void SetAction(CScriptThing, CCharString) { abort(); }
    CCharString GetAction(CScriptThing) { abort(); }
    void ResetAction(CScriptThing) { abort(); }
    void SetFaceHeroForAction(CScriptThing, bool) { abort(); }
    bool GetFaceHeroForAction(CScriptThing) { abort(); }
    void ResetFaceHeroForAction(CScriptThing) { abort(); }
    void SetTargetName(CScriptThing, CCharString) { abort(); }
    CCharString GetTargetName(CScriptThing) { abort(); }
    void ResetTargetName(CScriptThing) { abort(); }
    void SetFollowDistance(CScriptThing, float) { abort(); }
    float GetFollowDistance(CScriptThing) { abort(); }
    void ResetFollowDistance(CScriptThing) { abort(); }
    void SetAttackHeroOnSight(CScriptThing, bool) { abort(); }
    bool GetAttackHeroOnSight(CScriptThing) { abort(); }
    void ResetAttackHeroOnSight(CScriptThing) { abort(); }
    void SetTimeToSpendHarassingHero(CScriptThing, long) { abort(); }
    long GetTimeToSpendHarassingHero(CScriptThing) { abort(); }
    void ResetTimeToSpendHarassingHero(CScriptThing) { abort(); }
    void SetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing, float) { abort(); }
    float GetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing) { abort(); }
    void ResetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing) { abort(); }
    void SetCombatNearbyBreakOffRange(CScriptThing, float) { abort(); }
    float GetCombatNearbyBreakOffRange(CScriptThing) { abort(); }
    void ResetCombatNearbyBreakOffRange(CScriptThing) { abort(); }
    void SetStealStealableItems(CScriptThing, bool) { abort(); }
    bool GetStealStealableItems(CScriptThing) { abort(); }
    void ResetStealStealableItems(CScriptThing) { abort(); }
    void SetRecoverStealableItems(CScriptThing, bool) { abort(); }
    bool GetRecoverStealableItems(CScriptThing) { abort(); }
    void ResetRecoverStealableItems(CScriptThing) { abort(); }
    void SetTakeStealableItemToRandomDestination(CScriptThing, bool) { abort(); }
    bool GetTakeStealableItemToRandomDestination(CScriptThing) { abort(); }
    void ResetTakeStealableItemToRandomDestination(CScriptThing) { abort(); }
    void SetKillSelfAndStealableItemAfterReachingDestination(CScriptThing, bool) { abort(); }
    bool GetKillSelfAndStealableItemAfterReachingDestination(CScriptThing) { abort(); }
    void ResetKillSelfAndStealableItemAfterReachingDestination(CScriptThing) { abort(); }
    void SetAllowedToFollow(CScriptThing, bool) { abort(); }
    bool GetAllowedToFollow(CScriptThing) { abort(); }
    void ResetAllowedToFollow(CScriptThing) { abort(); }
    void SetTableName(CScriptThing, CCharString) { abort(); }
    CCharString GetTableName(CScriptThing) { abort(); }
    void ResetTableName(CScriptThing) { abort(); }
    void SetSeatName(CScriptThing, CCharString) { abort(); }
    CCharString GetSeatName(CScriptThing) { abort(); }
    void ResetSeatName(CScriptThing) { abort(); }
    void SetDisableHeadLooking(CScriptThing, bool) { abort(); }
    bool GetDisableHeadLooking(CScriptThing) { abort(); }
    void ResetDisableHeadLooking(CScriptThing) { abort(); }
    void SetIsPushableByHero(CScriptThing, bool) { abort(); }
    bool GetIsPushableByHero(CScriptThing) { abort(); }
    void ResetIsPushableByHero(CScriptThing) { abort(); }
    void SetLookForFiniteTime(CScriptThing, bool) { abort(); }
    bool GetLookForFiniteTime(CScriptThing) { abort(); }
    void ResetLookForFiniteTime(CScriptThing) { abort(); }
    void SetAvoidRegionExits(CScriptThing, bool) { abort(); }
    bool GetAvoidRegionExits(CScriptThing) { abort(); }
    void ResetAvoidRegionExits(CScriptThing) { abort(); }
    void SetTargetingDistanceOffset(CScriptThing, float) { abort(); }
    float GetTargetingDistanceOffset(CScriptThing) { abort(); }
    void ResetTargetingDistanceOffset(CScriptThing) { abort(); }
    void SetPlayerUsingMeleeDummies(bool) { abort(); }
    bool GetPlayerUsingMeleeDummies() { abort(); }
    void SetPlayerUsingRangedDummies(bool) { abort(); }
    bool GetPlayerUsingRangedDummies() { abort(); }
    void SetPlayerUsingWillDummies(bool) { abort(); }
    bool GetPlayerUsingWillDummies() { abort(); }
    void SetCheapHeadLooking(bool) { abort(); }
    bool GetCheapHeadLooking() { abort(); }
    void SetQuitTavernGame(bool) { abort(); }
    bool GetQuitTavernGame() { abort(); }
    void SetPrizeTavernTable(bool) { abort(); }
    bool GetPrizeTavernTable() { abort(); }
    void SetBettingActive(bool) { abort(); }
    bool GetBettingActive() { abort(); }
    void SetBettingAccept(bool) { abort(); }
    bool GetBettingAccept() { abort(); }
    void SetBettingAmount(long) { abort(); }
    long GetBettingAmount() { abort(); }
    void SetCountBetMoneyDown(bool) { abort(); }
    bool GetCountBetMoneyDown() { abort(); }
    void SetSpotTheAdditionBeaten(bool) { abort(); }
    bool GetSpotTheAdditionBeaten() { abort(); }
    void SetGlobalTargetingDistanceOffset(float) { abort(); }
    float GetGlobalTargetingDistanceOffset() { abort(); }
    void SetTradingPriceMult(float) { abort(); }
    float GetTradingPriceMult() { abort(); }
    void SetBoastingEnabled(bool) { abort(); }
    bool GetBoastingEnabled() { abort(); }
    void SetActiveGossipCategories(CCharString, bool) { abort(); }
    bool* GetActiveGossipCategories(CCharString) { abort(); }
    const std::map<CCharString,bool,std::less<CCharString>,std::allocator<std::pair<CCharString const,bool> > >& GetActiveGossipCategories() { abort(); }
    int GetActiveGossipCategoriesSize() { abort(); }
    void ClearActiveGossipCategories() { abort(); }
    bool* GetIsGossipForPlayer(CCharString) { abort(); }
    const std::map<CCharString,bool,std::less<CCharString>,std::allocator<std::pair<CCharString const,bool> > >& GetIsGossipForPlayer() { abort(); }
    int GetIsGossipForPlayerSize() { abort(); }
    void ClearIsGossipForPlayer() { abort(); }
    void SetGossip(CCharString, CCharString, long) { abort(); }
    CCharString GetGossip(CCharString, long) { abort(); }
    const std::vector<CCharString,std::allocator<CCharString> >* GetGossip(CCharString) { abort(); }
    int GetGossipSize(CCharString) { abort(); }
    void ClearGossip(CCharString) { abort(); }
    void RemoveGossip(CCharString) { abort(); }
    void AddGossip(CCharString, CCharString) { abort(); }
    void AddGossip(CCharString) { abort(); }
    void SetGossipVillages(CCharString, CCharString, long) { abort(); }
    CCharString GetGossipVillages(CCharString, long) { abort(); }
    const std::vector<CCharString,std::allocator<CCharString> >* GetGossipVillages(CCharString) { abort(); }
    int GetGossipVillagesSize(CCharString) { abort(); }
    void ClearGossipVillages(CCharString) { abort(); }
    void RemoveGossipVillages(CCharString) { abort(); }
    void AddGossipVillages(CCharString, CCharString) { abort(); }
    void AddGossipVillages(CCharString) { abort(); }
    void SetGossipFactions(CCharString, CCharString, long) { abort(); }
    CCharString GetGossipFactions(CCharString, long) { abort(); }
    const std::vector<CCharString,std::allocator<CCharString> >* GetGossipFactions(CCharString) { abort(); }
    int GetGossipFactionsSize(CCharString) { abort(); }
    void ClearGossipFactions(CCharString) { abort(); }
    void RemoveGossipFactions(CCharString) { abort(); }
    void AddGossipFactions(CCharString, CCharString) { abort(); }
    void AddGossipFactions(CCharString) { abort(); }
};
CGameScriptInterfaceBase* pDSTGame;

CCharString CScriptThing::NullString; C3DVector CScriptThing::NullCoord;
NScript::CQ_BanditCampBossBattleScript::CQ_BanditCampBossBattleScript(CScriptDataBase* d,CGameScriptInterfaceBase& g):CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>(d,g){}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p){CHECK(this==owner&&seen.predicate++==0);seen.valid=p();}
bool CEntityScriptBase::IsActiveThreadTerminating()const{CHECK(this==owner);++seen.checks;return !seen.valid||seen.frame>=cfg.end_frame||seen.checks==cfg.cancel_check;}
bool CScriptThing::IsAlive()const{CHECK(is_thing(*this,0));++seen.checks_alive;return cfg.alive;}
bool CScriptThing::MsgIsTalkedToBy(const CCharString& n)const{check_hero_name(*this,n);return seen.frame<30&&(cfg.talk_bits&(1<<seen.frame))!=0;}
bool CScriptThing::MsgIsHitBy(const CCharString& n)const{check_hero_name(*this,n);return cfg.hit==1&&seen.frame==cfg.hit_frame;}
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& n)const{check_hero_name(*this,n);return cfg.hit>=2&&seen.frame==cfg.hit_frame;}
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& n)const{check_hero_name(*this,n);CHECK(a==HERO_ABILITY_HEAL_LIFE_SPELL);return cfg.hit==3;}
bool CScriptGameResourceObjectScriptedThingBase::IsValid() const {return !PImp.IsNull();}
void CScriptGameResourceObjectScriptedThingBase::Release(){CHECK(!PImp.IsNull());PImp.Reset(0);++seen.release_calls;}
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const {CHECK(!PImp.IsNull());return make_thing(0);}
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& h,const char* key,ETextGroupSelectionMethod group,bool a,bool b,bool c){
    CHECK(!PImp.IsNull()&&is_thing(h,1)&&group==GROUP_SELECT_NONE&&!a&&b&&!c&&seen.pauses==seen.unpauses+1);
    ++seen.speech_count;line(key);seen.task_end=seen.frame+cfg.speech_frames;
}
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask()const {CHECK(!PImp.IsNull());return seen.frame<seen.task_end;}
bool CScriptBase::IsActiveThreadTerminating(){abort();return true;}
void NScript::CQ_SecretPassageScript::MotherTortureThread(){abort();}
static void run(GateGame& game,Quest& parent,NScript::CQ_SunnyvaleMasterData& data,const Setup& options){
    ++scenario;cfg=options;memset(&seen,0,sizeof(seen));quest=&parent;
    parent.Gate3Open=cfg.open;
    CScriptThing me=make_thing(0);
    CCountedPointer<CEntityScriptBase> handle=GetGate3GuardAllocator()(parent,&data,me);
    owner=handle.Get();CHECK(owner&&owner->GetParentScript()==&parent);handle->Main();
    CHECK(seen.checks>0&&seen.predicate==1&&seen.checks_alive==1);
    CHECK(seen.actors==seen.actor_deletes&&seen.movies==seen.movie_deletes&&seen.movies==seen.pauses&&seen.pauses==seen.unpauses);
    CHECK(seen.timers==seen.timer_deletes&&seen.timers==seen.objectives);
    CHECK(seen.enemy<=1&&seen.enemy==seen.cleared&&seen.conversations==seen.people);
    CHECK(parent.Gate3Open==cfg.open);
    total_frames+=seen.frame;total_checks+=seen.checks;total_movies+=seen.movies;total_actors+=seen.actors;
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& hero,const CScriptThing& me,float d) {
    CHECK(is_thing(hero,1)&&is_thing(me,0)&&d==8.0f);
    return seen.frame>=cfg.near_at;
}
int main() {
    GateGame game;pDSTGame=&game;NScript::CQ_SunnyvaleMasterData data;Quest parent(&data,game);
    for(int i=0;i<5;++i)thing_keys[i].Reset(new CScriptThing);
    game.hero.PImp=thing_keys[1];
    for(int gate=0;gate<2;++gate)for(int hit=0;hit<4;++hit)for(int health=0;health<2;++health)for(int near=0;near<2;++near){
        Setup o;o.open=gate!=0;o.hit=hit;o.healthy=health!=0;o.near_at=near?0:90;
        run(game,parent,data,o);bool attack=hit==1||hit==2;
        CHECK(seen.enemy==int(attack)&&seen.cleared==int(attack));
        int chats=(!gate&&!attack)?2:0;
        CHECK(seen.movies==chats&&seen.speech_count==chats*health);
        CHECK(count_line("COMMENT_FIRST_CHAT")==int(chats!=0)*health&&count_line("COMMENT_SECOND_CHAT")==int(chats!=0)*health);
        int comments=(!gate&&near)?(attack?1:2):0;
        CHECK(seen.conversations==comments&&count_line("COMMENT_FIRST")==int(comments>0)&&count_line("COMMENT_SECOND")==int(comments>1));
        CHECK(seen.release_calls==chats+int(attack));
    }
    for(int route=0;route<10;++route){
        Setup o;
        if(route==1){o.open=true;}
        if(route==2){o.start_at=4;o.talk_bits=0;}
        if(route==3){o.start_at=99;o.end_frame=6;}
        if(route==4){o.alive=false;}
        if(route==5){o.speech_frames=30;}
        if(route==6){o.hit=2;o.hit_frame=5;}
        if(route==7){o.reacquire_at=10;}
        if(route==8){o.near_at=12;o.talk_bits=0;}
        if(route==9){o.healthy=false;}
        run(game,parent,data,o);int end=seen.checks;
        if(route==0)CHECK(seen.movies==2&&seen.conversations==2);
        if(route==1)CHECK(seen.timers==1&&!seen.movies&&!seen.conversations);
        if(route==2)CHECK(seen.starts==4&&seen.actors==1);
        if(route==3)CHECK(!seen.actors&&!seen.timers);
        if(route==4)CHECK(!seen.starts&&seen.frame==1);
        if(route==5)CHECK(seen.movies==1&&count_line("COMMENT_FIRST_CHAT")==1);
        if(route==6)CHECK(seen.enemy==1&&seen.movies==1);
        if(route==7)CHECK(seen.starts>seen.actors&&seen.movies==1);
        if(route==8)CHECK(seen.movies==0&&count_line("COMMENT_FIRST")==1&&!count_line("COMMENT_SECOND"));
        if(route==9)CHECK(!seen.speech_count&&seen.movies==2);
        for(int stop=1;stop<=end;++stop){o.cancel_check=stop;run(game,parent,data,o);CHECK(seen.checks==stop);}
    }
    CHECK(total_frames>1000&&total_checks>1000&&total_actors>100&&total_movies>40);
    game.hero.PImp.Reset(0);
    for(int i=0;i<5;++i){CHECK(thing_keys[i].GetReferenceCount()==1);thing_keys[i].Reset(0);}
    puts("00d07490_TEST PASS");return 0;
}
void CBaseObject::Validate() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
CScriptThing::CScriptThing(CScriptThing const& other) : PImp(other.PImp) {}
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(CScriptGameResourceObjectScriptedThingBase const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing &,EScriptEntityMoveType,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(CCharString const &,long,bool,bool,bool,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(CCharString const &,bool,bool,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(CCharString const &,bool,bool,bool,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(CScriptThing const &,CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::Converse(CScriptGameResourceObjectScriptedThingBase const &,char const *) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(CScriptThing const &,char const *,CCharString const &,CCharString const &,CCharString const &,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::Speak(CScriptThing const &,unsigned long,ETextGroupSelectionMethod,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(CScriptThing const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(CScriptThing const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::FollowThing(CScriptThing const &,float,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(CScriptThing const &,EScriptEntityMoveType,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(CScriptThing const &,float,EScriptEntityMoveType,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(C3DVector const &,float,EScriptEntityMoveType,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(CScriptThing const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(CScriptThing const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptBase::OnPersist(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void NScript::CQ_BanditCampBossBattleScript::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void NScript::CQ_BanditCampBossBattleScript::Main() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void NScript::CQ_BanditCampBossBattleScript::RegisterMain() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptBase::~CScriptBase() {}
void CEntityScriptBase::OnInterrupted() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CEntityScriptBase::OnPredicateFail() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CEntityScriptBase::OnPersist(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptBase* NScript::CQ_BanditCampBossBattleScript::CGate3Guard::GetParentScript() const {return &ParentClass;}
void NScript::CQ_BanditCampBossBattleScript::CGate3Guard::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CEntityScriptBase::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CEntityScriptBase::~CEntityScriptBase() {}
CScriptThing::CScriptThing() {}
CGameScriptInterfaceBase::~CGameScriptInterfaceBase() {}
void NScript::CQ_SunnyvaleMasterData::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void NScript::CQ_SunnyvaleMasterData::OnPersist(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
void CScriptBase::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptBase::Main() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptBase::RegisterMain() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptBase::CScriptBase() {}

bool CScriptThing::IsEqualTo(CScriptThing const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsNull() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsDead() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
long CScriptThing::GetScriptCounter() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::DecrementScriptCounter() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::IncrementScriptCounter() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::UpdateThingAttachment() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetToKillOnLevelUnload(bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetActivationTriggerStatus(bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::GetActivationTriggerStatus() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetAsUsable(bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsSummonedCreature() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsOpenDoor() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsBeingCarriedBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsUsable() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsUnconscious() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsKicked() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgOnMoralityChanged(long &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedFlourish() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> > &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgTalkedToAnyone() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitFriendWithBareHands() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgOpenedChest() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgReceivedInventoryItem() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgReceivedMoney(long &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsKnockedOutBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoHitMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(CCharString const &,float &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithWeapon(CCharString const &,CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithDecapitate(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithFlourish(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsUsedBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsKilledBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsTriggeredBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsAwareOfHero() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsSneaking() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned __int64 CScriptThing::GetPThingUniqueID() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CThing * CScriptThing::GetPThing() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
float CScriptThing::GetAngleXY() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString CScriptThing::GetHomeMapName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString CScriptThing::GetCurrentMapName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
C3DVector CScriptThing::GetHomePos() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
C3DVector const & CScriptThing::GetPos() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
C3DVector CScriptThing::GetFocalPos() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetDataString(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString CScriptThing::GetDataString() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString CScriptThing::GetDefName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString const & CScriptThing::GetName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CBaseClass::~CBaseClass() {}
CBaseClass::CBaseClass() {}


CScriptDef::CScriptDef() {}

CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CParentDefClassBase::GetPSubDefInfoMap() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::Validate(CValidateDefinitionInitBase const &,CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned long CScriptDef::GetSizeofClass() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptDef::Copy(CDefClassBase const *) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptDef::Transfer(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::PostTransfer() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CParentDefClassBase::IsParentDef() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo * CParentDefClassBase::GetPSubDefInfo(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo const * CParentDefClassBase::GetPSubDefInfo(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::RemoveSubDef(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::AddSubDef(CCharString const &,long,long) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::SetInstantiationName(CDefString) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefString CParentDefClassBase::GetInstantiationName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CResource::ResetDebugMemoryInUse() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned long CResource::GetDebugMemoryInUse() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CResource::OnResourceLoadAborted() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CResource::CanAbortResourceLoad(long) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CResource::OnResourceLoaded() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CResource::IsResourceLoaded() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned long CResource::GetUnloadableMemory() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CDefClassBase::UnloadResource() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CIVCountedPointeeBase::Delete() const { CHECK(IVRefCount==0);delete this; }
CParentDefClassBase::~CParentDefClassBase() {}

CResource::CResource() { IVRefCount=1; }

CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CDefClassBase::GetPSubDefInfoMap() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::InternalLoadBinary(CDataInputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CDefClassBase::IsParentDef() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo * CDefClassBase::GetPSubDefInfo(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo const * CDefClassBase::GetPSubDefInfo(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::RemoveSubDef(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::AddSubDef(CCharString const &,long,long) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::SetInstantiationName(CDefString) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefString CDefClassBase::GetInstantiationName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CResource::UnloadResource() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CResource::~CResource() {}

void CScriptThing::SetFriendsWithEverythingFlag(bool){abort();}