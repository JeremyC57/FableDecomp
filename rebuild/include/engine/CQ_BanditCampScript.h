#ifndef FABLE_ENGINE_CQ_BANDITCAMPSCRIPT_H
#define FABLE_ENGINE_CQ_BANDITCAMPSCRIPT_H
// Retail opt-in (chunk 806): NScript::CQ_BanditCampScript, new header (no includer before chunk 806; the landed
// CGate1GuardInner::Main 0x00D02B80 keeps its local model).
// Layout: Ego_r.pdb CQ_BanditCampScript (struct_layouts_egor.tsv, 100 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48; no STLport container in the class): AttackedOuterGateGuards +0x48, Gate1Open +0x49, BoastBegun +0x4a,
// MissionSucceeded +0x4b, MissionFailed +0x4c, ActivatedBanditRaid +0x4d, sizeof 0x50 (Alloc 0x00D03580 allocates 0x50). Checked
// against retail: CGate1GuardOuter::Main 0x00D01630 reads AttackedOuterGateGuards / Gate1Open and writes both; the landed
// CGate1GuardInner::Main reads the same two offsets.
// Methods: Ego_r.pdb / FableWin.pdb ?<Name>@CQ_BanditCampScript@NScript@@ (catalog addresses).
// Nested CGate1GuardOuter (Ego_r.pdb, 32 bytes): CEntityScriptBase (0x14), ParentClass +0x14, PMasterData +0x18, AIState +0x1c.
// Entity vtable 0x012C8604: 0 sdd 0x00D01570, 1 Main 0x00D01630, 2 Init 0x00D01590, 3 GetParentScript 0x00D01560; Alloc 0x00D014C0
// (allocates 0x20). CGate1GuardInner (32 bytes, same base fields): vtable 0x012C8850, Alloc 0x00D02A70, Main 0x00D02B80, Init
// 0x00D02B20, GetParentScript 0x00D02B10. Main / Init are private (PDB EAEXXZ).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> (the entity scripts' PMasterData is CQ_SunnyvaleMasterData*).
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
class CPersistContext;
class CScriptDataBase;
class CGameScriptInterfaceBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_BanditCampScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_BANDIT_GATE_ONE_QUEST_CTOR_PASS31
    CQ_BanditCampScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00D03580
    virtual void RegisterMain();                                         // 0x00D009D0
    virtual void Main();                                                 // 0x00D00AF0
    virtual void Init();                                                 // 0x00D006D0
    virtual void OnPersist(CPersistContext&);                            // 0x00D00A90
    void CheckAnyBanditsKilled();                                        // 0x00D032F0
    void WatchForCostume();                                              // 0x00D00FD0
    void WatchForEndOfScript();
    void WatchForTermination();                                          // 0x00D01290
    bool AttackedOuterGateGuards;                                        // +0x48
    bool Gate1Open;                                                      // +0x49
    bool BoastBegun;                                                     // +0x4a
    bool MissionSucceeded;                                               // +0x4b
    bool MissionFailed;                                                  // +0x4c
    bool ActivatedBanditRaid;                                            // +0x4d
    class CGate1GuardInner;                                              // Alloc 0x00D02A70
    class CGate1GuardOuter : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_BANDIT_GATE_ONE_FACTORY_PASS31
        CGate1GuardOuter(CQ_BanditCampScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampScript& parent, CScriptDataBase* data, const CScriptThing& me)
        { return CCountedPointer<CEntityScriptBase>(new CGate1GuardOuter(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampScript&, CScriptDataBase*, const CScriptThing&); // 0x00D014C0
#endif
        virtual CScriptBase* GetParentScript() const;                    // 0x00D01560
    private:
#ifdef FABLE_RETAIL_BANDIT_GATE_ONE_BODY_PASS31
        // Inferred: register_scripts.obj marks Gate1GuardOuter Main inline in the original bandit quest header.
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
            CScriptThing Gate1GuardInner = Game.GetThingWithScriptName("Gate1GuardInner");
            CTimer MoanTimer;
            MoanTimer = 0;
            bool TalkedTo = false;
            bool FailedOnce = false;
            for (;; Game.NewScriptFrame()) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (!ParentClass.Gate1Open) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (MoanTimer.GetTime() <= 0) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
                        long Conversation = Game.AddNewConversation(Me, false, false);
                        Game.AddPersonToConversation(Conversation, Game.GetHero());
                        if (!TalkedTo) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            TalkedTo = true;
                            Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT1_CALL_OVER_FIRST",
                                                       false, Me, Game.GetHero());
                        } else {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT1_CALL_OVER_SECOND",
                                                       false, Me, Game.GetHero());
                        }
                        MoanTimer = 10;
                    }
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (!Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_SHIRT_BANDITCAMP") &&
                            !Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_TROUSERS_BANDITCAMP") &&
                            !Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_HAT_BANDITCAMP") &&
                            !Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_BOOTS_BANDITCAMP") &&
                            !Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_GLOVES_BANDITCAMP")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_NO_DISGUISE",
                                             GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            FailedOnce = true;
                        } else if (!Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_SHIRT_BANDITCAMP")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_NO_SHIRT", GROUP_SELECT_NONE,
                                             false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            FailedOnce = true;
                        } else if (!Game.IsWearingClothingItem(Game.GetHero(),
                                                               "OBJECT_HERO_TROUSERS_BANDITCAMP")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_NO_TROUSERS",
                                             GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            FailedOnce = true;
                        } else if (!Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_HAT_BANDITCAMP")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_NO_HAT", GROUP_SELECT_NONE,
                                             false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            FailedOnce = true;
                        } else if (!Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_BOOTS_BANDITCAMP")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_NO_BOOTS", GROUP_SELECT_NONE,
                                             false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            FailedOnce = true;
                        } else if (!Game.IsWearingClothingItem(Game.GetHero(), "OBJECT_HERO_GLOVES_BANDITCAMP")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_NO_GLOVES", GROUP_SELECT_NONE,
                                             false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            FailedOnce = true;
                        } else {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (FailedOnce == true) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                    seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_TRIED_AND_IN",
                                                 GROUP_SELECT_NONE, false, true, false);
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
                                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                    seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_STRAIGHT_IN",
                                                 GROUP_SELECT_NONE, false, true, false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                            }
                            CScriptThing village =
                                Game.GetNearestWithDefName(Game.GetHero(), "VILLAGE_BANDIT_CAMP_MAIN");
                            if (Game.IsSleepingTime(village)) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                    seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_BANDITS_SLEEPING",
                                                 GROUP_SELECT_NONE, false, true, false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                            }
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_GATE_OPEN", GROUP_SELECT_NONE,
                                             false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Game.OpenDoor(Game.GetThingWithScriptName("Gate1"));
                            Game.SetQuestCardObjective(Game.GetActiveQuestName(),
                                                       "TEXT_QUEST_BANDIT_CAMP_OBJECTIVE_05", "BanditCampBoss",
                                                       "BanditCampEntrance");
                            ParentClass.Gate1Open = true;
                            Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_MEDIUM);
                            Game.ClearThingHasInformation(Me);
                        }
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
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT1_ASIDE", GROUP_SELECT_NONE, false,
                                         true, false);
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
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                    (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
                     !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (Game.GetHealth(Me) > 0.0f) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);
                        Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                        Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_009_BANDIT1_ATTACKED_NEW",
                                                   false, Me, Game.GetHero());
                    }
                    ParentClass.AttackedOuterGateGuards = true;
                    Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                    Game.ClearThingHasInformation(Me);
                    if (seh_me.IsValid())
                        seh_me.Release();
                    while (true) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (ParentClass.AttackedOuterGateGuards) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                    if (seh_me.IsValid())
                        seh_me.Release();
                    while (true) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
#else
        virtual void Main();                                             // 0x00D01630
#endif
        virtual void Init();                                             // 0x00D01590
    protected:
        CQ_BanditCampScript& ParentClass;                                // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
        long AIState;                                                    // +0x1c
    };
};
}
FABLE_STATIC_ASSERT_AT(60, sizeof(NScript::CQ_BanditCampScript) == 0x50);
FABLE_STATIC_ASSERT_AT(61, sizeof(NScript::CQ_BanditCampScript::CGate1GuardOuter) == 0x20);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_BANDITCAMPSCRIPT_H
