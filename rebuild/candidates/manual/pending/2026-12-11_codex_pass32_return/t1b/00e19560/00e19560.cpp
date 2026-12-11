// Leaf: ?SpawnBalverines@CQ_WhiteBalverineWWScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3 /d2inlT67
// Inline-budget: the first scripted-thing constructor expands. The later one calls 007E72A0.
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptGameResourceObjectMovieBase;
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/C3DVector.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_animation_defaults.h"   // NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations 0x01375748
#include "engine/CQ_WhiteBalverineWWScript.h"

void NScript::CQ_WhiteBalverineWWScript::SpawnBalverines()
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
                    return _Fail_Val.Return();
                Marker = Game.GetThingWithScriptName("MK_WBW_FIRSTSPAWNB");
                UsedBackupSpawnPoint = true;
            }
            if (false) {} else {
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
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    Game.Pause(0.2f);
                    Game.EntitySetAttackThingImmediately(WhiteBalverine, Game.GetHero(), true, true);
                    Game.Pause(0.2f);
                    Game.PlaySoundOnThing(WhiteBalverine, "SND_LONGWOLFHOWL_01");
                    seh_WhiteBalverine.PlayAnimation("HOWL", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
                    while (!(!seh_WhiteBalverine.IsPerformingScriptTask())) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.CameraDefault();
                }
                if (seh_WhiteBalverine.IsValid())
                    seh_WhiteBalverine.Release();
            }
            Game.EntitySetAsDamageable(WhiteBalverine, true);
            if (!SummonCutsceneShown) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                CScriptGameResourceObjectScriptedThingBase seh_balv;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                CScriptThing CutsceneBalverine = Game.GetRandomThingWithScriptName("WBWW_SoldierBalverine");
                Game.StartScriptingEntity(CutsceneBalverine, seh_balv, SCRIPT_AI_PRIORITY_HIGHEST);
                if (UsedBackupSpawnPoint) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["BALV"] = seh_balv;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    RunCutsceneMacro("CS_WBW_FIRSTSPAWNB", mymap, 0, 0, false, true);
                    Game.Pause(0.1f);
                    Game.CameraDefault();
                } else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["BALV"] = seh_balv;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    RunCutsceneMacro("CS_WBW_FIRSTSPAWN", mymap, 0, 0, false, true);
                    Game.Pause(0.1f);
                    Game.CameraDefault();
                }
                SummonCutsceneShown = true;
            }
            ++RoundNumber;
            NextHealthBarrier -= HealthLossToTriggerSummon;
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
}

