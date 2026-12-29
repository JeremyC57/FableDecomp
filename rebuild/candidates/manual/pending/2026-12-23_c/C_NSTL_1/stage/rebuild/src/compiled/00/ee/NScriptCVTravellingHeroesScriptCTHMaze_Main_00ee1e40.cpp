// NScript::CV_TravellingHeroesScript::CTH_Maze::Main() -- Maze (the rival hero) after his scene: alive filter on Me, keep Me persistent (removed if the maze cutscene already ran), wait for the maze cutscene, and if another CREATURE_RIVAL_HERO_MAZE exists teleport it onto Me and remove Me; otherwise take scripted control and, while the hero stays within 20 units, answer his talk (or his hits) with an after-scene line inside a paused movie sequence; remove Me once he walks away
// Leaf: ?Main@CTH_Maze@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE1E40, 1602 bytes (+ int3 padding); entity-script vtable slot 1 (Main);
//   PDB ?Main@CTH_Maze@CV_TravellingHeroesScript@NScript@@EAEXXZ.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840 / operator== 0x008AAE20, ~vector<CScriptThing> 0x008AC970,
//   ~CIsThingAlive 0x00E241B0 (predicate vtable 0x012C32F0), SetPredicate 0x00F35B10, IsActiveThreadTerminating
//   0x00F35B30, CBaseObject 0x0099A380 / 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release
//   0x00CD2770 / GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 / dtor 0x007E74D0, movie
//   handle out-of-line ctor 0x006E7B60 / dtor 0x006E7B80 (counted-pointer member dtor 0x006E7AB0), CCharString 0x0099EBF0 /
//   0x0099EAE0, IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall); CScriptThing slots 21, 27, 41, 42; CGameScriptInterface slots 7,
//   8, 70, 80 GetAllThingsWithDefName, 108, 264, 370, 379, 472, 477.
// Strings: "CREATURE_RIVAL_HERO_MAZE" 0x012CE65C, "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E,
//   "TEXT_QST_B14_MAZE_AFTERSCENE_TALK" 0x012F44E8, "TEXT_QST_B14_MAZE_AFTERSCENE_HIT" 0x012F44C4.
// Layout: Ego_r.pdb CTH_Maze (0x1c): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
//   CV_TravellingHeroesScript sits 0x14 below the Ego_r.pdb offsets: MazeCutsceneDone +0x7b.
// Shape: the CTH_ThunderBoy row 0x00EDF3A0 (same TU) with a local scripted-thing handle (its virtual calls devirtualised);
//   the talk and hit blocks each run a paused movie sequence (VC7.1 expands the movie ctor/dtor inline only in the first).
// Identity: slot 1 of the class table 0x012F4278, which the class's own Alloc 0x00EE0060 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
// Model: the local classes are replaced by the shared headers; std::vector<CScriptThing> is STLport's. ~CCountedPointer<MovieBase> 0x006E7AB0 is declared only: Fable.exe calls it here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CV_TravellingHeroesScript.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "stlport/fable_containers.h"
class CScriptGameResourceObjectMovieBase;
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EHeroAbility.h"
inline CScriptThing::~CScriptThing() { }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }

void NScript::CV_TravellingHeroesScript::CTH_Maze::Main()
{
    {
        NScript::CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    Game->SetThingPersistent(Me, true);
    if (ParentClass.MazeCutsceneDone) {
        if (IsActiveThreadTerminating()) return;
        Game->RemoveThing(Me, false, true);
    }
    while (!ParentClass.MazeCutsceneDone) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    std::vector<CScriptThing> mazes;
    Game->GetAllThingsWithDefName("CREATURE_RIVAL_HERO_MAZE", mazes);
    if (mazes.size() > 1) {
        if (IsActiveThreadTerminating()) return;
        if (mazes[0] == Me) {
            if (IsActiveThreadTerminating()) return;
            Game->EntityTeleportToThing(mazes[1], Me, false);
        }
        else {
            if (IsActiveThreadTerminating()) return;
            Game->EntityTeleportToThing(mazes[0], Me, false);
        }
        Game->RemoveThing(Me, false, true);
    }
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    while (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 20.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            if (Game->GetHealth(scripted.GetScriptThing()) > 0.0f) {
                scripted.Speak(Game->GetHero(), "TEXT_QST_B14_MAZE_AFTERSCENE_TALK", GROUP_SELECT_NONE, false, true, false);
                while (scripted.IsPerformingScriptTask()) {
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
            game->PauseAllNonScriptedEntities(false);
        }
        else {
            bool hitByHero = Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                          || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                              && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"));
            if (hitByHero) {
                if (IsActiveThreadTerminating()) return;
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CGameScriptInterfaceBase* game = Game;
                game->PauseAllNonScriptedEntities(true);
                if (Game->GetHealth(scripted.GetScriptThing()) > 0.0f) {
                    scripted.Speak(Game->GetHero(), "TEXT_QST_B14_MAZE_AFTERSCENE_HIT", GROUP_SELECT_NONE, false, true, false);
                    while (scripted.IsPerformingScriptTask()) {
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
                game->PauseAllNonScriptedEntities(false);
            }
        }
    }
    if (IsActiveThreadTerminating()) return;
    Game->RemoveThing(Me, false, true);
}
