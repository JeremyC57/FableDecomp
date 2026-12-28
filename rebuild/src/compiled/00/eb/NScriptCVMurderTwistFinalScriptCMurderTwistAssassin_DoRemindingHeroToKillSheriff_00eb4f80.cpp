// NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::DoRemindingHeroToKillSheriff() -- the assassin waiting for the hero to kill the sheriff: talked to by the hero
//   -> paused movie sequence, a cycling "task incomplete" line (NextLine 1..2) while alive, NextLine advanced; hit by the hero (or
//   by any of his special abilities except ability 14) -> wait for the enflame reaction, paused "double crossed" line, AssassinState 2
// Leaf: ?DoRemindingHeroToKillSheriff@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 at
//   0x00EB5123, 0x00EB5387 and has it expanded at the exits with the release of PImp 0x006E7AB0 at 0x00EB515B, 0x00EB5358; with a plain local variable VC7.1 does not give both.
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?DoRemindingHeroToKillSheriff@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@AAEXXZ (private, non-virtual: AAE) -- the entity class is nested in
//   NScript::CV_MurderTwistFinalScript (engine/CV_MurderTwistFinalScript.h declares it so); was a global `struct CMurderTwistAssassin`
//   (?DoRemindingHeroToKillSheriff@CMurderTwistAssassin@@QAEXXZ).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB4F80, 1044 bytes (`ret`).
// Twin: the landed CMurderTwistSheriff::DoGivingRewardToHero 0x00EB15C0 (same callees, the same endings).
// Callees: as 0x00EB15C0, plus GFIntToCharString 0x0099F830 and operator+(const char*, const CCharString&) 0x0099F690 (both
//   __fastcall with the hidden result in ecx), CCharString::operator const char* 0x0099E4C0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_ASSASSIN_TASK_INCOMPLETE" 0x012F0344,
//   "TEXT_QST_B07_ASSASSIN_DOUBLE_CROSSED" 0x012F031C.
// Layout: PDB CMurderTwistAssassin: ParentClass +0x14, MyEntityHandle +0x1c, NextLine +0x2c; CV_MurderTwistFinalScript retail
//   AssassinState +0x4c (PDB +0x60, the whole PDB view sits 0x14 higher).
// Shape: the talk block's line text lives in an inner block that opens right after the movie declaration (so its lexical
//   scope covers the "" movie-name temporary, which therefore takes the next string slot) and closes after NextLine++; the
//   two terminate exits leave that block by goto to full exit copies (text destructor first, then the unpause and the
//   movie destroy, as retail; the in-loop copy cross-jumps into block 2's tail).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/fable_script_text.h"
#include <new>

// Fidelity: scaffolding, not retail. The function ends the movie object by hand. Fable.exe calls the complete destructor ~CScriptGameResourceObjectMovieBase
// 0x006E7B80 at some exits and expands it at the others, where it calls the release of PImp 0x006E7AB0. One helper for each; the calls in them stay calls.
typedef CScriptGameResourceObjectMovieBase MovieBase;
static FABLE_FORCEINLINE void EndMovie(MovieBase& movie)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    movie.MovieBase::~MovieBase();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
static FABLE_FORCEINLINE void ReleaseMovie(MovieBase& movie)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    movie.PImp.CCountedPointer<MovieBase>::~CCountedPointer();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
static FABLE_FORCEINLINE void EndMovieExpanded(MovieBase& movie)
{
    ReleaseMovie(movie);
    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
}

void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::DoRemindingHeroToKillSheriff()
{
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating())
            return;
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        CGameScriptInterfaceBase* game;
        {
            Game.StartMovieSequence("", speech_movie);
            game = &Game;
            game->PauseAllNonScriptedEntities(true);
            if (NextLine > 2)
                NextLine = 1;
            CCharString text = "TEXT_QST_B07_ASSASSIN_TASK_INCOMPLETE" + GFIntToCharString(NextLine);
            if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game.GetHero(), text, GROUP_SELECT_NONE, false, true, false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        goto terminatedInLoop;
                }
                if (IsActiveThreadTerminating())
                    goto terminatedAfterLoop;
            }
            NextLine++;
        }
        game->PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
        if (0) {
terminatedInLoop:
            game->PauseAllNonScriptedEntities(false);
            EndMovieExpanded(speech_movie);
            return;
terminatedAfterLoop:
            game->PauseAllNonScriptedEntities(false);
            EndMovie(speech_movie);
            return;
        }
    }
    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
        || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
        if (IsActiveThreadTerminating())
            return;
        ParentClass->WaitForEnflameReactionIfNecessary(Me);
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        Game.StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = Game;
        game.PauseAllNonScriptedEntities(true);
        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_ASSASSIN_DOUBLE_CROSSED", GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) {
                    game.PauseAllNonScriptedEntities(false);
                    EndMovie(speech_movie);
                    return;
                }
            }
            if (IsActiveThreadTerminating()) {
                game.PauseAllNonScriptedEntities(false);
                EndMovie(speech_movie);
                return;
            }
        }
        ParentClass->AssassinState = ASSASSIN_STATE_2;
        game.PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
    }
}