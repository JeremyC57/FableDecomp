// NScript::CQ_EndGameScript::CMazeJournal::Main() -- Gateway to Hook Coast maze journal: remove Me unless the maze is active; once, pause, pass the
// Leaf: ?Main@CMazeJournal@CQ_EndGameScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//   guildmaster's "mother in struggle" message, wait for the hero at MK_HCM_HERO1 and play CS_GATEWAY_MOTHER, then set
//   objective 04; then each time the hero uses Me: hide Me, give the maze journal, show its game info, complete the quest
//   and make the guild map usable
// Naming wave 35: identity reg 00d2770e "MazeJournal" in 00d27460; Alloc 00d29570; vtable 012cbcac slot 1; PDB ?Main@CMazeJournal@CQ_EndGameScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMazeJournal::Main (wave3/labels_alloc.tsv); PDB ?Main@CMazeJournal@CQ_EndGameScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMazeJournal@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
// Inline-budget: the small members are expanded at T400, as in the landed 0x00D29880 of the same file; the members with a switch below keep the calls retail has.
// Flags: /d2inlT400
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_EndGameScript.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
void FABLE_FASTCALL AddLogbookStoryEntry(long entry);                                                          // 0x00CBE87F
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

void NScript::CQ_EndGameScript::CMazeJournal::Main()
{
    TRetVoid _Fail_Val;
    if (!ParentClass.SeenAbbey) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.RemoveThing(Me, false, false);
        return;
    }
    if (!ParentClass.SeenMotherDisappear) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.Pause(2.0f);
        Game.HeroReceiveMessageFromGuildMaster("TEXT_QST_025_MOTHER_IN_STRUGGLE_10", "", true, true);
        CScriptThing marker = Game.GetThingWithScriptName("MK_HCM_HERO1");
        while (!IsDistanceBetweenThingsUnder(marker, Game.GetHero(), 5.0f)) {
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
            {
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                RunCutsceneMacro("CS_GATEWAY_MOTHER", mymap, 0, 0, false, true);
            }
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
        AddLogbookStoryEntry(260);
        Game.NewScriptFrame();
    }
}
