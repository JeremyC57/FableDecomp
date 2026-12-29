// CQ_OakValeBanditRaidScript::Main() -- wait for the bandit-camp path, set the objective, make the raid gate persistent, play the gate-start cut-scene with the hero cast, show the start screen, bind the raid bandits and restart marker, add the raid rumours and music, populate the level, spawn the level/gate/whistling watchers, show the raid tutorial once and idle until the thread ends
// Leaf: ?Main@CQ_OakValeBanditRaidScript@NScript@@UAEXXZ
// Naming wave 30 (family cst): the local non-virtual CScriptThing stand-in (??1CScriptThing@@QAE@XZ) is replaced by engine/CScriptThing.h's retail
//   class: ~CScriptThing 0x004AA840 is virtual (RTTI CScriptThing : CBaseClass; Ego_r.pdb / FableWin.pdb ??1CScriptThing@@UAE@XZ)
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DBF2D0, 1785 bytes (int3 padded to 1792).
// Callees: CCharString 0x0099EBF0 / 0x0099EC30 / ~ 0x0099EAE0, ~CScriptThing 0x004AA840, IsActiveThreadTerminating 0x00CB7940,
//   scripted-thing handle (CBaseObject 0x0099A380, vtable 0x0127094C, IsValid 0x00CD23B9, Release 0x00CD2770, operator=
//   0x008ABD10, dtor 0x007E74D0), movie handle (vtable 0x01260EF4, PImp dtor 0x006E7AB0, ~CBaseObject 0x0099A430), cast map
//   0x00CDBF70 / 0x00CDBFB0 / operator[] 0x00CD3D2E, RunCutsceneMacro 0x00CBFB7D (__fastcall), operator new 0x00BFEA1A,
//   AddEntityScriptBinding 0x00CB8230 (binding vtable 0x012D9EC0; allocators 0x00DBFDD0 / 0x00DC0090),
//   PostAddScriptedEntities 0x00CB8930, CSpawnedFuncBase 0x00CDD450 (spawn vtable 0x012D9E2C), AddSpawnedFunction 0x00CB7E50,
//   PopulateLevel 0x00DC0300; threads WatchForLevelChanges 0x00DC0FF0, WatchForGateTimer 0x00DC08C0, WatchForWhistling
//   0x00DBF9E0; CGameScriptInterface slots 7, 8, 12, 41, 64, 70, 72, 118, 296, 309, 370, 379, 477, 696, 717, 718, 720.
// Shape: the cut-scene block of the landed CQ_HeroSoulsBriarScript::PlayCutscene 0x00D823A0 (inline movie dtor, out-of-line
//   handle dtor) with the out-of-line cast map; the idle tail is `for(;;){NewScriptFrame(); if(IsActiveThreadTerminating()) return;}` with a trailing terminate check after the tutorial wait (VC tail-merges it into the loop test); the five frame waits are written out (retail unrolls them).
// Model: shared headers only. ScriptedThingBase and MovieBase keep their implicit destructors, so the class table's ??_G 0x007E7520 and
//   ~ScriptedThingBase 0x007E74D0 are the homes' bytes. ~CCountedPointer<MovieBase> 0x006E7AB0 is called in retail: declared only.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CENTITYSCRIPTBINDING_FORCEINLINE_CTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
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
#include "engine/CEntityScriptBase.h"
#include "engine/ETutorialCategory.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFunc.h"
#include "engine/EMusicSetType.h"
#include "engine/CQ_OakValeBanditRaidScript.h"

void NScript::CQ_OakValeBanditRaidScript::Main()
{
    while (!Game->IsRegionLoaded("BanditCampPathEntrance")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetQuestCardObjective("Q_BanditCamp", "TEXT_QUEST_BANDIT_CAMP_OBJECTIVE_02", "", "OakBay");
    CScriptThing gate = Game->GetThingWithScriptName("OakValeBanditRaidGate");
    Game->SetThingPersistent(gate, true);
    {
        CScriptGameResourceObjectScriptedThingBase hero;
        if (hero.IsValid())
            hero.Release();
        while (!Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = hero;
        {
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            RunCutsceneMacro("CS_BANDITRAID_GATESTART", cast, 0, 0, false, true);
            game->PauseAllNonScriptedEntities(false);
        }
    }
    Game->KickOffQuestStartScreen("Q_BanditCamp", true, false);
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_OakValeBanditRaidScript>("OakValeBanditRaidBandit", this, &COakValeBanditRaidBandit::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_OakValeBanditRaidScript>("M_RestartMarker", this, &CM_RestartMarker::Alloc, 0));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
    Game->AddRumourCategory("OAKVALE_BANDITRAID");
    Game->AddNewRumourToCategory("OAKVALE_BANDITRAID", "TEXT_SCR_BANDITRAID");
    Game->SetCategoryActivity("OAKVALE_BANDITRAID", true);
    Game->OverrideMusic(MUSIC_SET_NULL, false, false);
    PopulateLevel();
    AddSpawnedFunction(new CSpawnedFunc<CQ_OakValeBanditRaidScript>("WatchForLevelChanges", 0, this, &NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges), CCharString(""));
    AddSpawnedFunction(new CSpawnedFunc<CQ_OakValeBanditRaidScript>("WatchForGateTimer", 0, this, &NScript::CQ_OakValeBanditRaidScript::WatchForGateTimer), CCharString(""));
    AddSpawnedFunction(new CSpawnedFunc<CQ_OakValeBanditRaidScript>("WatchForWhistling", 0, this, &NScript::CQ_OakValeBanditRaidScript::WatchForWhistling), CCharString(""));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (Game->DisplayTutorial(TUTORIAL_CATEGORY_SNEAK)) {
        if (IsActiveThreadTerminating())
            return;
        while (!Game->MsgIsTutorialClickedPast()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
    for (;;) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
}
