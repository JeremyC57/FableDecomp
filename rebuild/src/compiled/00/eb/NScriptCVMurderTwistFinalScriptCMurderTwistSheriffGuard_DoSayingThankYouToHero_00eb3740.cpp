// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoSayingThankYouToHero() -- a sheriff's guard after the assassin is dealt with: talked to by the hero
//   -> paused movie sequence, a cycling per-guard "grateful" line ("..._SHERIFF" + Name + NextLine 1..2) while alive, NextLine
//   advanced; hit by the hero (or by a special ability other than 14) without having been enflamed -> paused "attacked" line,
//   SheriffState 2
// Leaf: ?DoSayingThankYouToHero@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 at
//   0x00EB38F9, 0x00EB3B4E and has it expanded at the exits with the release of PImp 0x006E7AB0 at 0x00EB3931, 0x00EB3B76; with a plain local variable VC7.1 does not give both.
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?DoSayingThankYouToHero@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ (private, non-virtual: AAE) -- the entity class is nested in
//   NScript::CV_MurderTwistFinalScript (engine/CV_MurderTwistFinalScript.h declares it so); was a global `struct CMurderTwistSheriffGuard`
//   (?DoSayingThankYouToHero@CMurderTwistSheriffGuard@@QAEXXZ).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB3740, 1108 bytes (`ret`).
// Twin: CMurderTwistAssassin::DoRemindingHeroToKillSheriff 0x00EB4F80 and the landed CMurderTwistSheriff
//   ::DoGivingRewardToHero 0x00EB15C0; same model.
// Callees: as 0x00EB4F80, plus operator+(const CCharString&, const CCharString&) 0x0099F570 and
//   CV_MurderTwistFinalScript::HasHeroEnflamedEntity 0x00EB07D0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF" 0x012F0098,
//   "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF_ATTACKED" 0x012F0068.
// Layout: PDB CMurderTwistSheriffGuard: ParentClass +0x14, MyEntityHandle +0x1c, NextLine +0x2c, ID +0x30, Name +0x34.
// Shape: as 0x00EB4F80: the line text lives in an inner block opened right after the movie declaration and left by goto on
//   the terminate exits; the hit test ANDs !HasHeroEnflamedEntity onto the landed hit condition.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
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

void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoSayingThankYouToHero()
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
            CCharString text = "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF" + Name + GFIntToCharString(NextLine);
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
    if ((Me.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))
        && !ParentClass->HasHeroEnflamedEntity(Me)) {
        if (IsActiveThreadTerminating())
            return;
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        Game.StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = Game;
        game.PauseAllNonScriptedEntities(true);
        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF_ATTACKED" + Name, GROUP_SELECT_NONE, false, true, false);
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
        ParentClass->SheriffState = SHERIFF_STATE_2;
        game.PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
    }
}