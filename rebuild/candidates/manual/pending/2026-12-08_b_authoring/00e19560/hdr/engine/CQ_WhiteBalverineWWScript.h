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
#ifdef FABLE_RETAIL_CQ_WHITEBALVERINEWWSCRIPT_SPAWNBALVERINES_INLINE
    // Retail opt-in (B12A run 18, row 0x00E19560; EXTRA_RULES 2026-11-27 R1): the body is in the class. FableWin.pdb register_scripts.obj:
    // SpawnBalverines S_FRAMEPROC `has eh | marked inline`, line table in q_whitebalverineww.hpp. Needs the row's includes (CScriptGameResource*,
    // CWideScreenMagicPauseEntities, fable_script_cutscene/distance, STLport map, script animation defaults) before this header.
    // Inferred: in class (FableWin marks it inline). 0x00E19560.
    void SpawnBalverines()
    {
        bool use_marker_b = false;
        bool first_spawn_done = false;
        Game->ModifyThingHealth(WhiteBalverine, 250.0f, false);
        long quarter = (long)(Game->GetHealth(WhiteBalverine) * 0.25f);
        long threshold = (long)(Game->GetHealth(WhiteBalverine) - quarter);
        for (long round = 1; round <= 3; ) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            if (Game->GetHealth(WhiteBalverine) < threshold) {
                if (IsActiveThreadTerminating())
                    return;
                CScriptThing spawn_marker = Game->GetThingWithScriptName("MK_WBW_FIRSTSPAWN");
                if (IsDistanceBetweenThingsUnder(spawn_marker, Game->GetHero(), 10.0f)) {
                    if (IsActiveThreadTerminating())
                        return;
                    spawn_marker = Game->GetThingWithScriptName("MK_WBW_FIRSTSPAWNB");
                    use_marker_b = true;
                }
                for (long i = 0; i < round; ++i) {
                    if (IsActiveThreadTerminating())
                        return;
                    CScriptThing balverine = Game->CreateCreature("CREATURE_BALVERINE_01", spawn_marker.GetPos(), "WBWW_SoldierBalverine", false);
                    Game->GiveThingBestEnemyTarget(balverine, Game->GetHero());
                    Game->Pause(0.2f);
                }
                if (IsActiveThreadTerminating())
                    return;
                Game->EntitySetAsDamageable(WhiteBalverine, false);
                {
                    CScriptGameResourceObjectScriptedThingBase seh_balverine;
                    Game->StartScriptingEntity(WhiteBalverine, seh_balverine, SCRIPT_AI_PRIORITY_HIGHEST);
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game->StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                        Game->Pause(0.2f);
                        Game->EntitySetAttackThingImmediately(WhiteBalverine, Game->GetHero(), true, true);
                        Game->Pause(0.2f);
                        Game->PlaySoundOnThing(WhiteBalverine, "SND_LONGWOLFHOWL_01");
                        seh_balverine.PlayAnimation("HOWL", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
                        while (seh_balverine.IsPerformingScriptTask()) {
                            Game->NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return;
                        }
                        if (IsActiveThreadTerminating())
                            return;
                        Game->CameraDefault();
                    }
                    if (seh_balverine.IsValid())
                        seh_balverine.Release();
                }
                Game->EntitySetAsDamageable(WhiteBalverine, true);
                if (!first_spawn_done) {
                    if (IsActiveThreadTerminating())
                        return;
                    CScriptGameResourceObjectScriptedThingBase seh_soldier;
                    CScriptThing soldier = Game->GetRandomThingWithScriptName("WBWW_SoldierBalverine");
                    Game->StartScriptingEntity(soldier, seh_soldier, SCRIPT_AI_PRIORITY_HIGHEST);
                    if (use_marker_b) {
                        if (IsActiveThreadTerminating())
                            return;
                        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                        mymap["BALV"] = seh_soldier;
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game->StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                        RunCutsceneMacro("CS_WBW_FIRSTSPAWNB", mymap, 0, 0, false, true);
                        Game->Pause(0.1f);
                        Game->CameraDefault();
                    } else {
                        if (IsActiveThreadTerminating())
                            return;
                        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                        mymap["BALV"] = seh_soldier;
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game->StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                        RunCutsceneMacro("CS_WBW_FIRSTSPAWN", mymap, 0, 0, false, true);
                        Game->Pause(0.1f);
                        Game->CameraDefault();
                    }
                    first_spawn_done = true;
                }
                ++round;
                threshold -= quarter;
            }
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
