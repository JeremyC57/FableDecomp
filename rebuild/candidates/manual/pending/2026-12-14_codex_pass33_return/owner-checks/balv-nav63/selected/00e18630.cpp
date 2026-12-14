// White Balverine. Set up the three bindings, start the encounter and resolve the quest.
// Leaf: ?Main@CQ_WhiteBalverineWWScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3 /d2vol9 /Og-
// Inline-budget: 00E18630 expands the movie but calls its counted member at +5C8.
// Keep the subsequent scripted actor cleanups at 007E74D0. The separate movie
// lifetime is inferred from the editor speech_movie and pause guard.
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_PRISON_EVENT_PASS33
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#include "fable_assert.h"
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_EXPAND_ASSIGN_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#include "fable_compiler.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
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
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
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
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/EMusicSetType.h"
#include "engine/EHeroAbility.h"
#define FABLE_RETAIL_CQ_WHITEBALVERINEWWSCRIPT_CKG_CHIEF
#define FABLE_RETAIL_WHITE_BALVERINE_BINDINGS_PASS33
#include "engine/CQ_WhiteBalverineWWScript.h"

void NScript::CQ_WhiteBalverineWWScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WhiteBalverineWWScript>("KG_Chief", this, &CKG_Chief::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WhiteBalverineWWScript>("WBWW_WhiteBalverine", this, &CWBWW_WhiteBalverine::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WhiteBalverineWWScript>("WBWW_SoldierBalverine", this, &CWBWW_SoldierBalverine::Alloc, 1));
    PostAddScriptedEntities();
    Game.PostAddScriptedEntities();
    Game.SetCreatureGeneratorsEnabled("Witchwood4", false);
    while (!Game.IsLevelLoaded("WitchWood_7")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game.SetQuestCardObjective("Q_WhiteBalverineKnotholeGlade", "TEXT_QUEST_WHITE_BALVERINE_KNOTHOLE_GLADE_OBJECTIVE_07", "Witchwood4", "KnotholeGlade");
    CScriptThing Marker = Game.GetThingWithScriptName("MK_WBW_FIRSTSPAWNB");
    WhiteBalverine = Game.GetThingWithScriptName("WBWW_WhiteBalverine");
    Game.SetThingPersistent(WhiteBalverine, true);
    AddSpawnedFunction(new CSpawnedFunc<CQ_WhiteBalverineWWScript>("MonitorBalverine", 0, this, &CQ_WhiteBalverineWWScript::MonitorBalverine), CCharString(""));
    AddSpawnedFunction(new CSpawnedFunc<CQ_WhiteBalverineWWScript>("SpawnBalverines", 0, this, &CQ_WhiteBalverineWWScript::SpawnBalverines), CCharString(""));
    {
        CScriptGameResourceObjectScriptedThingBase seh_WhiteBalverine;
        Game.StartScriptingEntity(WhiteBalverine, seh_WhiteBalverine, SCRIPT_AI_PRIORITY_HIGHEST);
        {
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["BALV"] = seh_WhiteBalverine;
            struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
            Game.StartMovieSequence("", speech.movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            RunCutsceneMacro("CS_WBW_DRINK", mymap, 0, 0, false, true);
        }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    CScriptGameResourceObjectScriptedThingBase seh_WhiteBalverine;
    Game.StartScriptingEntity(WhiteBalverine, seh_WhiteBalverine, SCRIPT_AI_PRIORITY_HIGHEST);
    while (!(IsDistanceBetweenThingsUnder(Game.GetHero(), WhiteBalverine, 8.0f) || WhiteBalverine.MsgIsHitBy("SCRIPT_NAME_HERO") ||
             (WhiteBalverine.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !WhiteBalverine.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    if (seh_WhiteBalverine.IsValid())
        seh_WhiteBalverine.Release();
    Game.OverrideMusic(MUSIC_SET_BOSS, false, false);
    Game.GiveThingBestEnemyTarget(WhiteBalverine, Game.GetHero());
    while (!MissionFailed && !MissionSucceeded) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    if (MissionSucceeded) {
        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        MasterScriptData.WhiteBalverineFinished = true;
    } else {
        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.SetQuestAsFailed(Game.GetActiveQuestName(), true, L"", true);
    }
    Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
    Game.DisplayQuestInfo(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
