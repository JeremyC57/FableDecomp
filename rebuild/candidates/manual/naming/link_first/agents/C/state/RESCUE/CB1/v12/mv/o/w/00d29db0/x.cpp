// NScript::CQ_EndGameScript::CMK_GHC_HERO3::Main() -- Gateway to Hook Coast, hero marker 3: fade in; once, pass the guildmaster's "find the abbey" message; unless the abbey
//   cut-scene already played, set the Hook Coast objective, wait until the hero is within 15 of Me, take the hero under scripted control and play CS_GATEWAY_ABBEY in a paused movie
//   sequence; then add log-book story entry 250, mark the cut-scene played, remove Me's mini-map marker and set the next objective
// Inline-budget: /Og- with `#pragma optimize("g", on)` and /d2vol8 -- VC7.1's second inliner, as in the landed 0x00D0FE80: the movie's counted release 0x006E7AB0 stays a call at 0x00D2A0B9
//   and the deleting destructor of the movie base expands it (87 bytes, home 0x006E7BD0). The build setting behind it is not known.
// Leaf: ?Main@CMK_GHC_HERO3@CQ_EndGameScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D29DB0, 963 bytes, thiscall.
// Name: Ego_r.pdb and FableWin.pdb. Slot 1 of the class table 0x012CBC90.
#include "fable_compiler.h"
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_EndGameScript.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
void FABLE_FASTCALL AddLogbookStoryEntry(long index);   // 0x00CBE87F

void NScript::CQ_EndGameScript::CMK_GHC_HERO3::Main()
{
    TRetVoid _Fail_Val;
    Game.FadeScreenIn();
    if (!ParentClass.MotherSpoken) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.HeroReceiveMessageFromGuildMaster("TEXT_QST_025_MOTHER_FIND_ABBEY_10", "", true, true);
        ParentClass.MotherSpoken = true;
    }
    if (!ParentClass.SeenAbbey) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_02", "HookCoast", "HookCoast");
        while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 15.0f)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        {
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            if (seh_hero.IsValid()) seh_hero.Release();
            while (!Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["HERO"] = seh_hero;
            // The one-member scope is inferred from the order of the cleanup; FableWin.pdb names the movie speech_movie.
            struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
            Game.StartMovieSequence("", speech.movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            RunCutsceneMacro("CS_GATEWAY_ABBEY", mymap, 0, 0, false, true);
        }
        AddLogbookStoryEntry(250);
        ParentClass.SeenAbbey = true;
        PMasterData->SeenAbbeyMotherAtGuild = true;
        Game.MiniMapRemoveMarker(Me);
        Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_03", "HeroGuildComplexInside", "HeroGuildComplexInside");
    }
}
