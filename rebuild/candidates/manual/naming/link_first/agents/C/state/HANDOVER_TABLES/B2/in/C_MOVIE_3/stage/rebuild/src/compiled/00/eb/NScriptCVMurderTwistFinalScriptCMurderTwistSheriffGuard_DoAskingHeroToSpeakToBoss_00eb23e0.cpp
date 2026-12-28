// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoAskingHeroToSpeakToBoss() -- a sheriff's guard sending the hero to the sheriff: talked to by the
//   hero -> paused movie sequence, a cycling greeting ("..._TASK_DECLINED" once the hero declined the task, else "..._GREETING",
//   + Name + NextLine 1..2) while alive; hit by the hero (or a special ability other than 14) without having been enflamed ->
//   paused cycling "attacked" line; NextLine advanced after each line
// Leaf: ?DoAskingHeroToSpeakToBoss@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 at
//   0x00EB25B8, 0x00EB2885, 0x00EB28AB and has it expanded at the exits with the release of PImp 0x006E7AB0 at 0x00EB25E8, 0x00EB262C, 0x00EB28D4; with a plain local variable VC7.1 does not give both.
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?DoAskingHeroToSpeakToBoss@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ (private, non-virtual: AAE) -- the entity class is nested in
//   NScript::CV_MurderTwistFinalScript (engine/CV_MurderTwistFinalScript.h declares it so); was a global `struct CMurderTwistSheriffGuard`
//   (?DoAskingHeroToSpeakToBoss@CMurderTwistSheriffGuard@@QAEXXZ).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB23E0, 1298 bytes (`ret`).
// Twin: CMurderTwistSheriffGuard::DoSayingThankYouToHero 0x00EB3740; same model.
// Data: "TEXT_QST_B07_GUARD_TASK_DECLINED" 0x012EFF4C, "TEXT_QST_B07_GUARD_GREETING" 0x012EFF30,
//   "TEXT_QST_B07_GUARD_ATTACKED" 0x012EFF14.
// Layout: CV_MurderTwistFinalScript retail TaskDeclined +0x50 (PDB +0x64).
// Shape: the greeting prefix is a block-scope CCharString built from a literal ternary before the movie (destroyed last on every
//   exit); each line text lives in an inner block left by goto on the terminate exits.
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

void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoAskingHeroToSpeakToBoss()
{
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating())
            return;
        CCharString prefix(ParentClass->TaskDeclined ? "TEXT_QST_B07_GUARD_TASK_DECLINED" : "TEXT_QST_B07_GUARD_GREETING");
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        Game.StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = Game;
        game.PauseAllNonScriptedEntities(true);
        if (NextLine > 2)
            NextLine = 1;
        {
            CCharString text = prefix + Name + GFIntToCharString(NextLine);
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
        game.PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
        if (0) {
terminatedInLoop:
            game.PauseAllNonScriptedEntities(false);
            EndMovieExpanded(speech_movie);
            return;
terminatedAfterLoop:
            game.PauseAllNonScriptedEntities(false);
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
        if (NextLine > 2)
            NextLine = 1;
        {
            CCharString text = "TEXT_QST_B07_GUARD_ATTACKED" + Name + GFIntToCharString(NextLine);
            if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game.GetHero(), text, GROUP_SELECT_NONE, false, true, false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        goto terminatedInLoop2;
                }
                if (IsActiveThreadTerminating())
                    goto terminatedAfterLoop2;
            }
            NextLine++;
        }
        game.PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
        if (0) {
terminatedInLoop2:
            game.PauseAllNonScriptedEntities(false);
            EndMovie(speech_movie);
            return;
terminatedAfterLoop2:
            game.PauseAllNonScriptedEntities(false);
            EndMovie(speech_movie);
            return;
        }
    }
}