#ifndef FABLE_ENGINE_CQ_WHITEBALVERINEWWSCRIPT_H
#define FABLE_ENGINE_CQ_WHITEBALVERINEWWSCRIPT_H
// Retail opt-in (chunk 797): NScript::CQ_WhiteBalverineWWScript, new header (no includer before chunk 797).
// Layout: Ego_r.pdb CQ_WhiteBalverineWWScript (struct_layouts_egor.tsv, 112 bytes) at retail offsets PDB - 0x14 (retail CLevelScriptBase
// is 0x48; no STLport container in the class): MissionFailed +0x48, MissionSucceeded +0x49, WhiteBalverineAlive +0x4a,
// WhiteBalverineHealth +0x4c, WhiteBalverine (CScriptThing) +0x50; 0x5c bytes. Checked against retail: the landed ctor 0x00E18440 builds
// the CScriptThing at +0x50, Init 0x00E18480 clears +0x48..+0x4a, MonitorBalverine 0x00E18EB0 reads +0x4a / +0x50, Main 0x00E18630 reads
// +0x48 / +0x49 and assigns +0x50 (PImp +0x54 / +0x58).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> (Main writes MasterScriptData->WhiteBalverineFinished, +0xe1, the Ego_r PDB member).
// Methods (Ego_r.pdb ?<Name>@CQ_WhiteBalverineWWScript@NScript@@QAEXXZ unless noted): RegisterMain / Main / Init (UAEXXZ; vtable
// 0x012E0CE4 slots 1-3: 0x00E18570 / 0x00E18630 / 0x00E18480), MonitorBalverine 0x00E18EB0, SpawnBalverines 0x00E19560 (thread-name
// literals "MonitorBalverine" / "SpawnBalverines" next to each CSpawnedFunc in Main).
// Nested entity scripts (Ego_r.pdb ?Alloc@<Class>@CQ_WhiteBalverineWWScript@NScript@@SI...; binding name = class name less its `C`):
// CKG_Chief 0x00E192E0, CWBWW_WhiteBalverine 0x00E190A0, CWBWW_SoldierBalverine 0x00E191E0 (all landed Alloc rows), forward-declared only.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_WhiteBalverineWWScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_WhiteBalverineWWScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void RegisterMain();                                         // 0x00E18570
    virtual void Main();                                                 // 0x00E18630
    virtual void Init();                                                 // 0x00E18480
    void MonitorBalverine();                                             // 0x00E18EB0
#ifdef FABLE_RETAIL_WHITE_BALVERINE_SPAWN_PASS33
    // Inferred: FableWin module 23 marks SpawnBalverines inline (0x28030).
    // The howl owner and separate cancellation exits model cleanup boundaries.
    // Their original source spelling and the scope of the inline controls are unknown.
    void SpawnBalverines()
    {
        TRetVoid _Fail_Val;
        bool UsedBackupSpawnPoint = false;
        bool SummonCutsceneShown = false;
        Game.ModifyThingHealth(WhiteBalverine, 250.0f, false);
        long HealthLossToTriggerSummon = (long)(Game.GetHealth(WhiteBalverine) * 0.25f);
        long NextHealthBarrier = (long)(Game.GetHealth(WhiteBalverine) - HealthLossToTriggerSummon);
        long RoundNumber = 1;
        while (RoundNumber <= 3) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (Game.GetHealth(WhiteBalverine) < NextHealthBarrier) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                CScriptThing Marker = Game.GetThingWithScriptName("MK_WBW_FIRSTSPAWN");
                if (IsDistanceBetweenThingsUnder(Marker, Game.GetHero(), 10.0f)) {
                    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return;
                    Marker = Game.GetThingWithScriptName("MK_WBW_FIRSTSPAWNB");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    UsedBackupSpawnPoint = true;
                }
                {
                    for (long i = 0; i < RoundNumber; ++i) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptThing NewBalv = Game.CreateCreature("CREATURE_BALVERINE_01", Marker.GetPos(), "WBWW_SoldierBalverine", false);
                        Game.GiveThingBestEnemyTarget(NewBalv, Game.GetHero());
                        Game.Pause(0.2f);
                    }
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.EntitySetAsDamageable(WhiteBalverine, false);
                {
                    CScriptGameResourceObjectScriptedThingBase seh_WhiteBalverine;
                    Game.StartScriptingEntity(WhiteBalverine, seh_WhiteBalverine, SCRIPT_AI_PRIORITY_HIGHEST);
                    {
                        struct HowlMovie { CScriptGameResourceObjectMovieBase movie; } howl;
                        Game.StartMovieSequence("", howl.movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        Game.Pause(0.2f);
                        Game.EntitySetAttackThingImmediately(WhiteBalverine, Game.GetHero(), true, true);
                        Game.Pause(0.2f);
                        Game.PlaySoundOnThing(WhiteBalverine, "SND_LONGWOLFHOWL_01");
                        seh_WhiteBalverine.PlayAnimation("HOWL", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
                        while (seh_WhiteBalverine.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                goto cancelledDuringHowl;
                        }
                        if (IsActiveThreadTerminating())
                            goto cancelledAfterHowl;
                        Game.CameraDefault();
                    }
                    goto howlComplete;
                cancelledDuringHowl:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                cancelledAfterHowl:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                howlComplete:
                    if (seh_WhiteBalverine.IsValid())
                        seh_WhiteBalverine.Release();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.EntitySetAsDamageable(WhiteBalverine, true);
                if (!SummonCutsceneShown) {
                    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return;
                    CScriptGameResourceObjectScriptedThingBase seh_balv;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    CScriptThing CutsceneBalverine = Game.GetRandomThingWithScriptName("WBWW_SoldierBalverine");
                    Game.StartScriptingEntity(CutsceneBalverine, seh_balv, SCRIPT_AI_PRIORITY_HIGHEST);
                    if (UsedBackupSpawnPoint) {
                        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            return;
                        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                        mymap["BALV"] = seh_balv;
                        CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        Game.StartMovieSequence("", speech_movie);
                        {
                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                            RunCutsceneMacro("CS_WBW_FIRSTSPAWNB", mymap, 0, 0, false, true);
                            Game.Pause(0.1f);
                            Game.CameraDefault();
                        }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    else {
                        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                            return;
                        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                        mymap["BALV"] = seh_balv;
                        CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        Game.StartMovieSequence("", speech_movie);
                        {
                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                            RunCutsceneMacro("CS_WBW_FIRSTSPAWN", mymap, 0, 0, false, true);
                            Game.Pause(0.1f);
                            Game.CameraDefault();
                        }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    SummonCutsceneShown = true;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                ++RoundNumber;
                NextHealthBarrier -= HealthLossToTriggerSummon;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        if (IsActiveThreadTerminating())
            return;
    }
#else
    void SpawnBalverines();                                              // 0x00E19560
#endif
    bool MissionFailed;                                                  // +0x48
    bool MissionSucceeded;                                               // +0x49
    bool WhiteBalverineAlive;                                            // +0x4a
    long WhiteBalverineHealth;                                           // +0x4c
    CScriptThing WhiteBalverine;                                         // +0x50
    class CKG_Chief;                                                     // Alloc 0x00E192E0
    class CWBWW_WhiteBalverine;                                          // Alloc 0x00E190A0
    class CWBWW_SoldierBalverine;                                        // Alloc 0x00E191E0
};
}
FABLE_STATIC_ASSERT_AT(43, sizeof(NScript::CQ_WhiteBalverineWWScript) == 0x5c);

#ifdef FABLE_RETAIL_WHITE_BALVERINE_BINDINGS_PASS33
// Inferred active entity layouts from the 0x1C allocations in 00E190A0 and 00E191E0.
// 00E18630 takes both factory addresses. It does not construct either entity.
namespace NScript {
class CQ_WhiteBalverineWWScript::CWBWW_WhiteBalverine : public CEntityScriptBase {
public:
    CWBWW_WhiteBalverine(CQ_WhiteBalverineWWScript&, CScriptDataBase*, const CScriptThing&);
    virtual ~CWBWW_WhiteBalverine();
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_WhiteBalverineWWScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
protected:
    CQ_WhiteBalverineWWScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
};
FABLE_STATIC_ASSERT(sizeof(CQ_WhiteBalverineWWScript::CWBWW_WhiteBalverine) == 0x1c);
class CQ_WhiteBalverineWWScript::CWBWW_SoldierBalverine : public CEntityScriptBase {
public:
    CWBWW_SoldierBalverine(CQ_WhiteBalverineWWScript&, CScriptDataBase*, const CScriptThing&);
    virtual ~CWBWW_SoldierBalverine();
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_WhiteBalverineWWScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();
    virtual void OnPredicateFail();
protected:
    CQ_WhiteBalverineWWScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
};
FABLE_STATIC_ASSERT(sizeof(CQ_WhiteBalverineWWScript::CWBWW_SoldierBalverine) == 0x1c);
}
#endif

#ifdef FABLE_RETAIL_CQ_WHITEBALVERINEWWSCRIPT_CKG_CHIEF
// Retail opt-in (chunk 833): the CKG_Chief entity script (Ego_r.pdb CQ_WhiteBalverineWWScript::CKG_Chief, 32 bytes = the landed Alloc
// 0x00E192E0's new size: ParentClass +0x14, PMasterData +0x18, InitialChatted +0x1c; the landed Init 0x00E19390 clears +0x1c). Entity vtable
// 0x012E0E68 (read from retail .rdata): 0 scalar deleting dtor 0x00E193B0, 1 Main 0x00E19D80, 2 Init 0x00E19390, 3 GetParentScript 0x00E19380,
// 4 OnPersist / 5 OnPredicateFail inherited (CEntityScriptBase 0x00CDEBC0 / 0x00CDEBD0). Main / Init private (PDB EAEXXZ).
class CScriptDataBase;
namespace NScript {
class CQ_WhiteBalverineWWScript::CKG_Chief : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_WhiteBalverineWWScript&, CScriptDataBase*, const CScriptThing&); // 0x00E192E0
    virtual CScriptBase* GetParentScript() const;                        // 0x00E19380
private:
    virtual void Main();                                                 // 0x00E19D80
    virtual void Init();                                                 // 0x00E19390
protected:
    CQ_WhiteBalverineWWScript& ParentClass;                              // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool InitialChatted;                                                 // +0x1c
};
}
FABLE_STATIC_ASSERT_AT(65, sizeof(NScript::CQ_WhiteBalverineWWScript::CKG_Chief) == 0x20);
#endif
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_WHITEBALVERINEWWSCRIPT_H
