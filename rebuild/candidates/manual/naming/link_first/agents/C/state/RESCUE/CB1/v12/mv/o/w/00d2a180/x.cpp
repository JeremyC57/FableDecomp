// NScript::CQ_EndGameScript::CMazeJournal::Main() -- Gateway to Hook Coast, Maze's journal: remove Me unless the abbey was seen; once, pause, pass the guildmaster's "mother in struggle"
//   message, wait for the hero at MK_HCM_HERO1 and play CS_GATEWAY_MOTHER, then set objective 04; then each time the hero uses Me: hide Me, give the journal, show its game info,
//   complete the quest and make the guild map usable
// Inline-budget: /Og- with `#pragma optimize("g", on)` and /d2vol8 -- VC7.1's second inliner, as in the landed 0x00D0FE80: the movie's counted release 0x006E7AB0 stays a call at @@CALL@@
//   and the deleting destructor of the movie base expands it (87 bytes, home 0x006E7BD0). The build setting behind it is not known.
// Leaf: ?Main@CMazeJournal@CQ_EndGameScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D2A180, 1592 bytes, thiscall.
// Name: Ego_r.pdb and FableWin.pdb. Slot 1 of the class table 0x012CBCAC.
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

void NScript::CQ_EndGameScript::CMazeJournal::Main()
{
    TRetVoid _Fail_Val;
    if (!ParentClass.SeenAbbey) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.RemoveThing(Me, false, false);
    } else {
        if (!ParentClass.SeenMotherDisappear) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.Pause(2.0f);
            Game.HeroReceiveMessageFromGuildMaster("TEXT_QST_025_MOTHER_IN_STRUGGLE_10", "", true, true);
            CScriptThing Marker = Game.GetThingWithScriptName("MK_HCM_HERO1");
            while (!IsDistanceBetweenThingsUnder(Marker, Game.GetHero(), 5.0f)) {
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
            RunCutsceneMacro("CS_GATEWAY_MOTHER", mymap, 0, 0, false, true);
            }
            ParentClass.SeenMotherDisappear = true;
            Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_04", "HeroGuildComplexInside", "HeroGuildComplexInside");
        }
        while (!IsActiveThreadTerminating()) {
            while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.EntitySetAsDrawable(Me, false);
            Game.GiveHeroObject("OBJECT_MAZE_JOURNAL", -1, false);
            while (!Game.IsObjectInThingsPossession("OBJECT_MAZE_JOURNAL", Game.GetHero())) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.DisplayGameInfo("TEXT_OBJECT_BOOKS_MAZE_JOURNAL");
            while (!Game.MsgIsGameInfoClickedPast()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.SetQuestAsCompleted(Game.GetActiveQuestName(), true, false, false);
            Game.SetThingAsUsable(Game.GetThingWithScriptName("MainGuildMap"), true);
            Game.SetHeroGuideToShowQuestCardsWhenSpokenTo(true);
            Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
            AddLogbookStoryEntry(0x104);
            Game.NewScriptFrame();
        }
    }
}
