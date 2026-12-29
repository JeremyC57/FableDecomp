// CQ_WizardBattleScript::CutsceneScreamers() -- takes the hero under scripted control, casts him as "Hero" and plays CS_HOOK_COAST_SCREAMERS inside a paused movie sequence; the first time through it also kicks off the Q_WizardBattle quest start screen
// Leaf: ?CutsceneScreamers@CQ_WizardBattleScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1CD40, 653 bytes, plain `ret`.
// Callees: CBaseObject ctor / operator= / dtor 0x0099A380 / 0x0099A3B0 / 0x0099A430, CCharString 0x0099EBF0 / 0x0099EAE0,
//   CRT malloc 0x00BFEA0E / free 0x00BFEA14, operator delete 0x00BFE9BC, the cast map's operator[] 0x00CD3D2E, _M_erase
//   0x00CD344A and destructor 0x00CDBFB0 (out of line on the terminating exit), the handle destructor 0x007E74D0 (same), the
//   movie PImp destructor 0x006E7AB0, the __fastcall cut-scene runner 0x00CBFB7D (as landed in 0x00DC21F0),
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; through the quest's interface (+0x40): StartScriptingEntity (8),
//   GetHero (70), KickOffQuestStartScreen (309), StartMovieSequence (370), PauseAllNonScriptedEntities (379).
// Layout (retail = Ego_r PDB -0x14): QuestStartScreenShown +0x4e. Cast map = std::map of stlport/fable_map.h (12 bytes, 0x24-byte nodes).
// Shape: the PlayCutscene recipe (landed 0x00E2A900) as straight-line code. Both resource handles keep IMPLICIT destructors
//   (retail resets no vptr of its own: 0x007E74D0 stores only 0x0126008C). VC7.1 then inlines the hero handle's at the normal
//   exit and calls it on the terminating return, exactly as retail. The map's destructor is plain inline (a heuristic decision
//   that matches retail's split). The movie handle is a plain local; its implicit destructor is expanded on both exits. Relocation targets were checked symbol by symbol (probe/rpair.py): the ctor stores 0x0127094C / 0x01260EF4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA                // the copy of ReleaseData here equals 0x007E70E0
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33               // the copy of clear() here equals 0x00CD3699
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
#include "engine/CQ_WizardBattleScript.h"

void NScript::CQ_WizardBattleScript::CutsceneScreamers()
{
    CScriptGameResourceObjectScriptedThingBase hero;
    Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    cast["Hero"] = hero;
    CScriptGameResourceObjectMovieBase movie;
    {
        CCharString sequence("");
        Game->StartMovieSequence(sequence, movie);
    }
    CGameScriptInterfaceBase* game = Game;
    game->PauseAllNonScriptedEntities(true);
    RunCutsceneMacro("CS_HOOK_COAST_SCREAMERS", cast, 0, 0, false, true);
    if (QuestStartScreenShown == false) {
        if (IsActiveThreadTerminating()) {
            game->PauseAllNonScriptedEntities(false);
            return;
        }
        Game->KickOffQuestStartScreen("Q_WizardBattle", true, false);
        QuestStartScreenShown = true;
    }
    game->PauseAllNonScriptedEntities(false);
}
