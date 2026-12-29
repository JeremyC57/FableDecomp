// CQ_OrchardFarmRaidScript::DoMultiplierCutscene() -- takes the hero into a paused movie sequence and plays the Whisper intro cut-scene that fits where he is (Greatwood Lake, the GWL marker or the lake path) and which side he took, then shows the combat-multiplier tutorial once
// Leaf: ?DoMultiplierCutscene@CQ_OrchardFarmRaidScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DD1AF0, 959 bytes, plain `ret`.
// Callees: as CutsceneScreamers 0x00E1CD40 (handle / cast map / movie / RunCutsceneMacro 0x00CBFB7D) plus
//   IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), ~CScriptThing 0x004AA840, the movie handle's implicit destructor
//   0x006E7B80 (out of line on seven exits); interface slots 7, 8, 12 IsRegionLoaded, 41 MsgIsTutorialClickedPast, 70,
//   72 GetThingWithScriptName, 118 DisplayTutorial, 370, 371 FixMovieSequenceCamera, 379.
// Layout (retail = Ego_r PDB -0x18): HeroTeam +0x78, ShownCombatMultiplierTutorial +0x89.
// Shape: one RunCutsceneMacro call per branch (VC7.1 tail-merges them into one string ctor + call); every exit unpauses
//   explicitly. The handle and map destructors are out of line everywhere; the movie's implicit one is inline at the end and
//   called on the seven early returns. Relocation targets checked (probe/rpair.py).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA                // the copy of ReleaseData here equals 0x007E70E0
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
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
#include "engine/CScriptBase.h"
#include "engine/fable_script_distance.h"
#include "engine/ETutorialCategory.h"
#include "engine/CQ_OrchardFarmRaidScript.h"

void NScript::CQ_OrchardFarmRaidScript::DoMultiplierCutscene()
{
    CScriptGameResourceObjectScriptedThingBase hero;
    Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    cast["HERO"] = hero;
    CScriptGameResourceObjectMovieBase movie;
    {
        CCharString sequence("");
        Game->StartMovieSequence(sequence, movie);
    }
    CGameScriptInterfaceBase* game = Game;
    game->PauseAllNonScriptedEntities(true);
    Game->FixMovieSequenceCamera(true);
    if (Game->IsRegionLoaded("GreatwoodLake") && HeroTeam == 0) {
        if (IsActiveThreadTerminating()) {
            game->PauseAllNonScriptedEntities(false);
            return;
        }
        RunCutsceneMacro("CS_ORCHARD_GOOD_WHISPERINTRO_GWLL", cast, 0, 0, false, true);
    } else {
        if (IsActiveThreadTerminating()) {
            game->PauseAllNonScriptedEntities(false);
            return;
        }
        if (IsDistanceBetweenThingsUnder(Game->GetThingWithScriptName("MK_OFI_GWL"), Game->GetHero(), 20.0f)) {
            if (IsActiveThreadTerminating()) {
                game->PauseAllNonScriptedEntities(false);
                return;
            }
            if (HeroTeam == 1) {
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
                RunCutsceneMacro("CS_ORCHARD_EVIL_WHISPERINTRO_GWL", cast, 0, 0, false, true);
            } else {
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
                RunCutsceneMacro("CS_ORCHARD_GOOD_WHISPERINTRO_GWL", cast, 0, 0, false, true);
            }
        } else {
            if (IsActiveThreadTerminating()) {
                game->PauseAllNonScriptedEntities(false);
                return;
            }
            if (HeroTeam == 1) {
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
                RunCutsceneMacro("CS_ORCHARD_EVIL_WHISPERINTRO_LOP", cast, 0, 0, false, true);
            } else {
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
                RunCutsceneMacro("CS_ORCHARD_GOOD_WHISPERINTRO_LOP", cast, 0, 0, false, true);
            }
        }
    }
    Game->FixMovieSequenceCamera(false);
    if (ShownCombatMultiplierTutorial == false) {
        if (IsActiveThreadTerminating()) {
            game->PauseAllNonScriptedEntities(false);
            return;
        }
        if (Game->DisplayTutorial(TUTORIAL_CATEGORY_COMBAT_MULTIPLIER)) {
            if (IsActiveThreadTerminating()) {
                game->PauseAllNonScriptedEntities(false);
                return;
            }
            while (!Game->MsgIsTutorialClickedPast()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
            }
            if (IsActiveThreadTerminating()) {
                game->PauseAllNonScriptedEntities(false);
                return;
            }
        }
        ShownCombatMultiplierTutorial = true;
    }
    game->PauseAllNonScriptedEntities(false);
}
