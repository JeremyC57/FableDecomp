#ifndef FABLE_ENGINE_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_H
#define FABLE_ENGINE_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_H
// Retail opt-in (chunk 853): NScript::CQ_TentacleKrakenBossFightScript, new header (no includer before chunk 853; the landed rows of this
// quest model the class locally).
// Layout: Ego_r.pdb CQ_TentacleKrakenBossFightScript (struct_layouts_egor.tsv, 108 bytes) at retail offsets PDB - 0x14 (retail CLevelScriptBase
// is 0x48; no STLport container in the class): MissionSucceeded +0x48, MissionFailed +0x49, KrakenAutoSaveCheckPoint +0x4a, TheKraken
// (CScriptThing) +0x4c; 0x58 bytes. Checked against retail: the landed DoMission 0x00DF4E00 reads +0x48..+0x4a, the landed ??_G 0x00DF5C60
// destroys the CScriptThing at +0x4c, PhaseOne 0x00DF5000 assigns +0x4c (PImp +0x50 / +0x54) and writes MasterScriptData.MotherDodgingKraken.
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData>.
// Methods (Ego_r.pdb ?<Name>@CQ_TentacleKrakenBossFightScript@NScript@@): Init 0x00DF4130, RegisterMain 0x00DF4150, OnPersist 0x00DF4210,
// Main 0x00DF4240 (landed rows), DoMission 0x00DF4E00, WatchForLeaving 0x00DF4F80, PhaseOne 0x00DF5000 (QAEXXZ).
// Nested entity scripts (landed Alloc rows): CKrakenMinion 0x00DF4520, CTheKraken 0x00DF4730, CM_Experience 0x00DF4820, forward-declared only.
#ifdef FABLE_RETAIL_NSCRIPT
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_TentacleKrakenBossFightScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_KRAKEN_ORIGINAL_CTOR_PASS31
    CQ_TentacleKrakenBossFightScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
        : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) {}
#endif
    virtual void RegisterMain();                                         // 0x00DF4150
    virtual void Main();                                                 // 0x00DF4240
    virtual void Init();                                                 // 0x00DF4130
    void DoMission();                                                    // 0x00DF4E00
    void WatchForLeaving();                                              // 0x00DF4F80
#ifdef FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_WATCHFORTERMINATION
    // Agent T1B1 (tier 1b): Ego_r.pdb + FableWin.pdb ?WatchForTermination@CQ_TentacleKrakenBossFightScript@NScript@@QAEXXZ. Declaration only.
    void WatchForTermination();                                           // 0x00DF4490
#endif
#ifdef FABLE_RETAIL_KRAKEN_PHASE_ONE_PASS31
    // Inferred: FableWin marks PhaseOne inline in register_scripts.obj.
    void PhaseOne()
    {
        TRetVoid _Fail_Val;
        CScriptThing StartMissionMarker = Game.GetThingWithScriptName("TKBF_MainChamberEntranceMarker");
        while (!IsDistanceBetweenThingsUnder(Game.GetHero(), StartMissionMarker, 10.0f)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_PRISON_ESCAPE_OBJECTIVE_05", "KrakenChamber", "");
        std::vector<CScriptThing> DoorBlockVec;
        CScriptThing TempParticle;
        CScriptThing TempDoor;
        std::vector<CScriptThing> EffectVec;
        Game.GetAllThingsWithScriptName("DoorBlock", DoorBlockVec);
        if (true) {
            for (long i = 0; i < DoorBlockVec.size(); ++i) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                TempDoor = Game.CreateObject("OBJECT_ACTIVATION_RECEPTOR_DOOR_TEST", DoorBlockVec[i].GetPos(), "InvisoDoor");
                TempParticle = Game.CreateEffect("HK_MAGIC_BARRIER", DoorBlockVec[i].GetPos(), "DoorBlock", 0.0f, false, false);
                Game.EntitySetFacingAngle(TempDoor, DoorBlockVec[i].GetAngleXY(), true);
                Game.EntitySetFacingAngle(TempParticle, DoorBlockVec[i].GetAngleXY(), true);
                Game.EntitySetAlpha(TempDoor, 0.0f, true);
                DoorBlockVec[i] = TempDoor;
                EffectVec.push_back(TempParticle);
            }
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        TheKraken = Game.GetThingWithScriptName("TheKraken");
        {
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            CScriptGameResourceObjectScriptedThingBase seh_Hero;
            Game.StartScriptingEntity(Game.GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            mymap["Hero"] = seh_Hero;
            RunCutsceneMacro("CS_KRAKEN_INTRO", mymap, 0, 0, false, true);
            Game.OverrideMusic(MUSIC_SET_BOSS, false, false);
        }
        Game.EntityTeleportToThing(Game.GetThingWithScriptName("MotherTorture"), Game.GetThingWithScriptName("MK_MOTHER_KRAKEN"), false);
        Game.MiniMapAddMarker(TheKraken, "HUD_ORB_QUEST_CORE");
        Game.AddQuestInfoBarHealth(TheKraken, CRGBColour(0, 0, 255, 255), "HUD_QUEST_ICON_KRAKEN", 1.0f);
        MasterScriptData.MotherDodgingKraken = true;
        Game.EntityFollowThing(Game.GetThingWithScriptName("MotherTorture"), Game.GetHero(), (float)pGlobalScriptDef->MotherFollowingHeroKrakenSafetyDistance, true);
        while (TheKraken.IsAlive()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (true) {
            for (long i = 0; i < DoorBlockVec.size(); ++i) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.RemoveThing(DoorBlockVec[i], true, true);
                Game.CreateEffect("HK_MAGIC_BARRIER_OFF", EffectVec[i].GetPos(), "DoorBlockOff", 0.0f, false, false);
                Game.RemoveThing(EffectVec[i], true, true);
            }
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        DoorBlockVec.clear();
        EffectVec.clear();
        MasterScriptData.MotherDodgingKraken = false;
        Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_PRISON_ESCAPE_OBJECTIVE_06", "Graveyard", "");
        CScriptThing exit_trigger = Game.GetThingWithScriptName("S_ExitTrigger");
        while (!IsDistanceBetweenThingsUnder(Game.GetHero(), exit_trigger, 6.0f)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.AddQuestRegion("Q_PrisonEscapeRescueMother", "Graveyard");
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.EntityTeleportToThing(Game.GetHero(), Game.GetThingWithScriptName("GraveyardFromPrisonRegionEntrance"), false);
    }
#else
    void PhaseOne();                                                     // 0x00DF5000
#endif
    bool MissionSucceeded;                                               // +0x48
    bool MissionFailed;                                                  // +0x49
    bool KrakenAutoSaveCheckPoint;                                       // +0x4a
    CScriptThing TheKraken;                                              // +0x4c
    class CKrakenMinion;                                                 // Alloc 0x00DF4520
#ifdef FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_CTHEKRAKEN
    // Alloc 0x00DF4730; vtable 0x012DE5AC. Ego_r.pdb: 0x1c bytes, ParentClass +0x14, PMasterData +0x18; access from the FableWin.pdb names.
    class CTheKraken : public CEntityScriptBase {
    public:
        CTheKraken(CQ_TentacleKrakenBossFightScript&, CScriptDataBase*, const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TentacleKrakenBossFightScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;                    // 0x00DF47D0
    private:
        virtual void Main();                                             // 0x00DF4BE0
        virtual void Init();                                             // 0x00DF47E0
        virtual void OnPredicateFail();                                  // 0x00DF47F0
    protected:
        CQ_TentacleKrakenBossFightScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    };
#else
    class CTheKraken;                                                    // Alloc 0x00DF4730
#endif
    class CM_Experience;                                                 // Alloc 0x00DF4820
};
}
FABLE_STATIC_ASSERT_AT(121, sizeof(NScript::CQ_TentacleKrakenBossFightScript) == 0x58);
#endif
#endif
