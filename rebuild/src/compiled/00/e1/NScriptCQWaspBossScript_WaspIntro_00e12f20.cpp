// public: void __thiscall NScript::CQ_WaspBossScript::WaspIntro(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E12F20.
// CQ_WaspBossScript::WaspIntro() -- starts the chase, casts the hero and the wasp victim (HERO, VICTIM) in CS_WASPBOSS_INTRO inside a paused movie sequence, then shows the active quest's start screen once
// Leaf: ?WaspIntro@CQ_WaspBossScript@NScript@@QAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA                // the copy of ReleaseData here equals 0x007E70E0
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33               // the copy of clear() here equals 0x00CD3699
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CQ_WASPBOSSSCRIPT_DOMISSION
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptBase.h"
#include "engine/NScript_CQ_WaspBossScript.h"
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_WaspBossScript::WaspIntro()
{
    StartChase = true;
    CScriptThing victim = Game->GetThingWithScriptName("WaspVictim");
    CScriptGameResourceObjectScriptedThingBase hero;
    CScriptGameResourceObjectScriptedThingBase victimHandle;
    Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    Game->StartScriptingEntity(victim, victimHandle, SCRIPT_AI_PRIORITY_HIGHEST);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    cast["HERO"] = hero;
    cast["VICTIM"] = victimHandle;
    CScriptGameResourceObjectMovieBase movie;
    Game->StartMovieSequence("", movie);
    CGameScriptInterfaceBase* game = Game;
    game->PauseAllNonScriptedEntities(true);
    RunCutsceneMacro("CS_WASPBOSS_INTRO", cast, 0, 0, false, true);
    if (!QuestStartScreened) {
        if (IsActiveThreadTerminating()) {
            game->PauseAllNonScriptedEntities(false);
            return;
        }
        Game->KickOffQuestStartScreen(Game->GetActiveQuestName(), true, false);
        QuestStartScreened = true;
    }
    game->PauseAllNonScriptedEntities(false);
}
