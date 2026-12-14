#ifndef FABLE_ENGINE_CQ_HOBBETOOTHCONTESTSCRIPT_H
#define FABLE_ENGINE_CQ_HOBBETOOTHCONTESTSCRIPT_H
// Retail opt-in (chunk 799): NScript::CQ_HobbeToothContestScript, new header (no includer before chunk 799).
// Layout: Ego_r.pdb CQ_HobbeToothContestScript (struct_layouts_egor.tsv, 124 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48): the four counters +0x48..+0x54, the six bools +0x58..+0x5d, WhisperCommentTimer +0x60,
// QuestStartScreenShown +0x64 -- the offsets Main 0x00D9A190 reads and writes (+0x4c / +0x50 compared, +0x58 / +0x59 / +0x5b /
// +0x5c / +0x64 stored, +0x5d tested). Retail methods (Ego_r.pdb ?<Name>@CQ_HobbeToothContestScript@NScript@@...): RegisterMain
// 0x00D9A0A0, OnPersist 0x00D9A160, Main 0x00D9A190 (slot 2), WatchForTermination 0x00D9B2F0 (spawned by Main under its
// thread-name literal), DisplayTimer 0x00D9B420, HeroKilledHobbe 0x00D9B8F0, WhisperKilledHobbe 0x00D9BB50.
// Nested entity scripts: the seven classes Main binds (Ego_r.pdb ?Alloc@<Class>@CQ_HobbeToothContestScript@NScript@@SI...; the
// binding-name literal is the class name less its `C`), forward-declared only (an includer completes the ones it needs).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> (MasterScriptData +0x44; Main sets its HobbeContestKillMoreHobbes +0x11B).
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_HobbeToothContestScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HobbeToothContestScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
    // Inferred from the FableWin register_scripts inline records for the parent and 00D9E190.
    CQ_HobbeToothContestScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
        : CLevelScriptBase<CQ_SunnyvaleMasterData>(data,game) {}
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    {
        return new CQ_HobbeToothContestScript(data,game);
    }
#elif defined(FABLE_TEST_ORCHARD_QUEST_PASS33)
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();                                         // 0x00D9A0A0
    virtual void Main();                                                 // 0x00D9A190
    virtual void Init();
    virtual void OnPersist(CPersistContext&);                            // 0x00D9A160
    void WatchForTermination();                                          // 0x00D9B2F0
    void DisplayTimer();                                                 // 0x00D9B420
    void HeroKilledHobbe();                                              // 0x00D9B8F0
    void WhisperKilledHobbe();                                           // 0x00D9BB50
    void CheckToSeeIfWhisperHit(CScriptThing);
    long NumberOfHobbesInTotal;                                          // +0x48
    long NumberOfHobbeTeethCollectedByHero;                              // +0x4c
    long NumberOfHobbeTeethCollectedByWhisper;                           // +0x50
    long NumberOfHobbeTeethNeeded;                                       // +0x54
    bool CS_IntroDone;                                                   // +0x58
    bool CS_OutroBegin;                                                  // +0x59
    bool DrinkingHobbesNotHit;                                           // +0x5a
    bool MissionSucceeded;                                               // +0x5b
    bool MissionFailed;                                                  // +0x5c
    bool WhisperOrFarmerHit;                                             // +0x5d
    CTimer WhisperCommentTimer;                                          // +0x60
    bool QuestStartScreenShown;                                          // +0x64
    class CQ_HobbeToothHobbe;                                            // Alloc 0x00D9B7C0
    class CDrinkingHobbe;                                                // Alloc 0x00D9BE30
    class CDrinkersReactMarker;                                          // Alloc 0x00D9C1D0
    class CHobbeBarrel;                                                  // Alloc 0x00D9C3C0
    class COrchardFarmFarmer;                                            // Alloc 0x00D9C560
    class CSpawnNewHobbe;                                                // Alloc 0x00D9CE80
    class CQ_HobbeToothWhisper;                                          // Alloc 0x00D9CF60
};
#ifdef FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
// Both original class layouts and the retail 28-byte entity allocation at 00D9C560.
class CQ_HobbeToothContestScript::COrchardFarmFarmer : public CEntityScriptBase {
public:
    typedef CQ_HobbeToothContestScript TParentClass;
#ifdef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
        CQ_HobbeToothContestScript& parent, CScriptDataBase* data, const CScriptThing& me)
    {
        return CCountedPointer<CEntityScriptBase>(new COrchardFarmFarmer(parent, data, me));
    }
#else
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeToothContestScript&, CScriptDataBase*, const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
    // Inferred from the original constructor signature and 00D9C560.
    COrchardFarmFarmer(CQ_HobbeToothContestScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game,me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
#else
    COrchardFarmFarmer(CQ_HobbeToothContestScript&, CScriptDataBase*, const CScriptThing&);
#endif
    virtual CScriptBase* GetParentScript() const;
    CQ_SunnyvaleMasterData* GetMasterData();
protected:
    CQ_HobbeToothContestScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
#ifdef FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
    // Inferred from the FableWin inline flag in register_scripts, module 23.
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        while (!ParentClass.CS_IntroDone) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
                 !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                ParentClass.WhisperOrFarmerHit = true;
                Game.EntitySetInFaction(Me, "FACTION_HERO");
            }
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectScriptedThingBase seh_me;
        if (seh_me.IsValid())
            seh_me.Release();
        while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.MiniMapRemoveMarker(Me);
        CTimer FarmerTimer;
        bool FarmerChat = false;
        while (!ParentClass.CS_OutroBegin) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                FarmerChat = true;
            }
            if (FarmerChat) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                FarmerChat = false;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                {
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_035_FARMER_CHAT", GROUP_SELECT_NONE, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating()) goto interrupted;
                    }
                }
                goto resumed;
    interrupted:
#pragma inline_depth(0)
                return;
#pragma inline_depth()
    resumed:
                ;
            }
            if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
                 !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.EntitySetInFaction(Me, "FACTION_HERO");
            }
            if (FarmerTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 5.5f)) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
                CTimer QuickTimer;
                QuickTimer = 2;
                while (!FarmerChat && QuickTimer.GetTime() > 0) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        FarmerChat = true;
                    }
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (!FarmerChat) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    switch (rand() % 3) {
                    case 0: seh_me.PlayAnimation("ST_OPINION_DISAPPROVAL_POINTING_AWAY_GET_OUT", false, false, false, true,
                             NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false); break;
                    case 1: seh_me.PlayAnimation("ST_OPINION_DISAPPROVAL_SHAKE_FIST", false, false, false, true,
                             NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false); break;
                    case 2: seh_me.PlayAnimation("ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE", false, false, false, true,
                             NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false); break;
                    }
                    FarmerTimer = 15;
                    long Conversation = Game.AddNewConversation(Me, false, false);
                    Game.AddPersonToConversation(Conversation, Game.GetHero());
                    Game.AddLineToConversation(Conversation, "TEXT_QST_035_FARMER_ASIDE", false, Me, Game.GetHero());
                }
            }
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (seh_me.IsValid())
            seh_me.Release();
    }
#else
    virtual void Main();
#endif
    virtual void Init();
};
FABLE_STATIC_ASSERT_AT(80, sizeof(CQ_HobbeToothContestScript::COrchardFarmFarmer) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_CSPAWNNEWHOBBE
// Retail opt-in (chunk 838): the nested entity script CSpawnNewHobbe (Ego_r.pdb, 0x1c: ParentClass +0x14, PMasterData +0x18,
// struct_layouts_egor.tsv; the landed Alloc 0x00D9CE80 allocates 0x1c). Methods: Ego_r.pdb ?Main@CSpawnNewHobbe@...@EAEXXZ (private
// virtual, vtable 0x012D6BB8 slot 1, 0x00D9DAF0), GetParentScript 0x00D9CF20 (slot 3), Alloc 0x00D9CE80.
class CQ_HobbeToothContestScript::CSpawnNewHobbe : public CEntityScriptBase {
public:
    typedef CQ_HobbeToothContestScript TParentClass;
    CSpawnNewHobbe(CQ_HobbeToothContestScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeToothContestScript&, CScriptDataBase*, const CScriptThing&); // 0x00D9CE80
    virtual CScriptBase* GetParentScript() const;                        // 0x00D9CF20
    CQ_SunnyvaleMasterData* GetMasterData();
protected:
    CQ_HobbeToothContestScript& ParentClass;                             // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    virtual void Main();                                                 // 0x00D9DAF0
};
#endif
}
FABLE_STATIC_ASSERT_AT(75, sizeof(NScript::CQ_HobbeToothContestScript) == 0x68);
#ifdef FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_CSPAWNNEWHOBBE
FABLE_STATIC_ASSERT_AT(77, sizeof(NScript::CQ_HobbeToothContestScript::CSpawnNewHobbe) == 0x1c);
#endif
#endif // FABLE_RETAIL_NSCRIPT
#ifdef FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
// Ego_r nested entity layout and both donor Init spellings.
namespace NScript {
class CQ_HobbeToothContestScript::CQ_HobbeToothWhisper : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_HobbeToothContestScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    C3DVector initial_position;
    virtual void Main();
    virtual void Init();
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_HobbeToothContestScript::CQ_HobbeToothWhisper) == 0x28);
#endif
#endif // FABLE_ENGINE_CQ_HOBBETOOTHCONTESTSCRIPT_H
