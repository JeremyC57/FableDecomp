// NScript::CQ_BreakSiegeScript::CKG_ChiefBreakSiege::Main() -- Break the Siege, the bandit chief: wait for the siege to start or end; take the chief under
// Leaf: ?Main@CKG_ChiefBreakSiege@CQ_BreakSiegeScript@NScript@@EAEXXZ
#include "fable_compiler.h"
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_BreakSiegeScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

void NScript::CQ_BreakSiegeScript::CKG_ChiefBreakSiege::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
#pragma inline_depth(0)
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth()
    CScriptGameResourceObjectScriptedThingBase seh_me;
    while (!ParentClass.HeroLetInTown && !ParentClass.EndCutsceneStarts) {
        Game.NewScriptFrame();
#pragma inline_depth(0)
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth()
    }
#pragma inline_depth(0)
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth()
    Game.Pause(1.0f);
    ParentClass.ChiefRefusesDemands = true;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
#pragma inline_depth(0)
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth()
    }
#pragma inline_depth(0)
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth()
    CScriptThing ChiefHutMarker = Game.GetThingWithScriptName("MB_ChiefHut");
    CScriptThing Prisoner = Game.GetThingWithScriptName("ImprisonedBanditLeader");
    while (IsDistanceBetweenThingsOver(Me, ChiefHutMarker, 2.0f) && !ParentClass.EndCutsceneStarts) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!seh_me.IsPerformingScriptTask()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            seh_me.MoveToPosition(ChiefHutMarker.GetPos(), 0.0f, (EScriptEntityMoveType)0, false, true);
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            seh_me.ClearCommands();
            Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
            long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);
            Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
            Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_018_CHIEF_STOP_BOTHERING_ME_10", false, Me, Game.GetHero());
            Game.Pause(3.0f);
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    while (!ParentClass.EndCutsceneStarts) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (Game.GetHero().IsAlive() && ParentClass.MissionFailed) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth(0)
        CScriptGameResourceObjectScriptedThingBase seh_hero;
#pragma inline_depth()
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
        Game.SheatheHeroWeapons();
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["CHIEF"] = seh_me;
        struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_BREAKSIEGE_DEFEAT", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
        seh_me.Release();
    } else if (ParentClass.MissionSucceeded) {
#pragma inline_depth(0)
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth()
#pragma inline_depth(0)
        CScriptGameResourceObjectScriptedThingBase seh_hero;
#pragma inline_depth()
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
        Game.SheatheHeroWeapons();
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["CHIEF"] = seh_me;
        struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_BREAKSIEGE_VICTORY", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
        seh_me.Release();
    }
    ParentClass.EndCutsceneDone = true;
    Game.EntitySetAsKillable(Me, false, false);
    Game.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
}
