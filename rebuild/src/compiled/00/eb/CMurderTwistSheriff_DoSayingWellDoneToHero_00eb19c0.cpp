// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoSayingWellDoneToHero() -- the pleased sheriff: talked to by the hero -> paused movie sequence, the "pleased" line (first time,
//   then HasSaidWellDoneToHero) or that line numbered 1..2 (NextLine); hit by the hero (or a special ability other than 14) ->
//   wait for the enflame reaction, "pleased, attacked" line, SheriffState 2
// Leaf: ?DoSayingWellDoneToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 at
//   0x00EB1B89, 0x00EB1BB0 and has it expanded at the exits with the release of PImp 0x006E7AB0 at 0x00EB1C99, 0x00EB1E9C; with a plain local variable VC7.1 does not give both.
// Identity (naming wave 11): ?DoSayingWellDoneToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ (Ego_r.pdb / FableWin.pdb name lists); Ego_r.pdb / FableWin.pdb member order (DoGivingRewardToHero 0x00EB15C0 < DoSayingWellDoneToHero < AttackHero 0x00EB1EC0); this body says TEXT_QST_B07_SHERIFF_PLEASED; invented DoSuspicious
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB19C0, 1274 bytes (`ret`).
// Twin: the landed CMurderTwistSheriff::DoGivingRewardToHero 0x00EB15C0 (same model); 0x00EB10C0 and 0x00EB19C0 differ
//   only in the flag (+0x36 HasExpressedSuspicionToHero / +0x37 HasSaidWellDoneToHero) and the three line strings.
// Callees: as 0x00EB15C0, plus GFIntToCharString 0x0099F830, operator+(const char*, const CCharString&) 0x0099F690,
//   CCharString::operator const char* 0x0099E4C0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_SHERIFF_PLEASED", "TEXT_QST_B07_SHERIFF_PLEASED_ATTACKED".
// Layout: PDB CMurderTwistSheriff: ParentClass +0x14, MyEntityHandle +0x1c, NextLine +0x30, flags +0x34..+0x37.
// Shape: talk block: first time the single line and the flag set, afterwards a cycling line (NextLine 1..2); the cycling
//   text lives in an inner block inside its arm, left by goto on the terminate exits (text destructor before the unpause).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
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

void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoSayingWellDoneToHero()
{
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating())
            return;
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        Game.StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = Game;
        game.PauseAllNonScriptedEntities(true);
        if (HasSaidWellDoneToHero) {
            if (IsActiveThreadTerminating()) {
                game.PauseAllNonScriptedEntities(false);
                EndMovieExpanded(speech_movie);
                return;
            }
            if (NextLine > 2)
                NextLine = 1;
            {
                CCharString text = "TEXT_QST_B07_SHERIFF_PLEASED" + GFIntToCharString(NextLine);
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
            if (0) {
terminatedInLoop:
                game.PauseAllNonScriptedEntities(false);
                EndMovie(speech_movie);
                return;
terminatedAfterLoop:
                game.PauseAllNonScriptedEntities(false);
                EndMovie(speech_movie);
                return;
            }
        } else {
            if (IsActiveThreadTerminating()) {
                game.PauseAllNonScriptedEntities(false);
                EndMovieExpanded(speech_movie);
                return;
            }
            if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_SHERIFF_PLEASED", GROUP_SELECT_NONE, false, true, false);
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
            HasSaidWellDoneToHero = true;
        }
        game.PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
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
            MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_SHERIFF_PLEASED_ATTACKED", GROUP_SELECT_NONE, false, true, false);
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