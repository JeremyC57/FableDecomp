// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoGivingRewardToHero() -- the sheriff's reaction once the assassin is dead: talked to by the hero
//   -> paused movie sequence, "assassin killed" line while alive, 1000 gold, SheriffState 3; hit by the hero (or by any of his
//   special abilities except ability 14) -> wait for the enflame reaction, paused "hero sussed" line, SheriffState 2
// Leaf: ?DoGivingRewardToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Identity (naming wave 11): ?DoGivingRewardToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ (Ego_r.pdb / FableWin.pdb name lists); Ego_r.pdb / FableWin.pdb member order (DoBecomingSuspiciousOfHero 0x00EB10C0 < DoGivingRewardToHero < DoSayingWellDoneToHero 0x00EB19C0 < AttackHero 0x00EB1EC0); this body says TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED (the hero killed the assassin: the reward); invented DoRemindingHeroToKillSheriff
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB15C0, 1010 bytes (`ret`).
// Label: the catalog files 0x00EB15C0 under CMurderTwistAssassin, but the landed CMurderTwistSheriff::Main 0x00EAEF30 calls it
//   on the sheriff and it writes the parent quest's SheriffState (+0x48); the original method name is not in any PDB dump.
// Callees: CScriptThing slots 21 MsgIsHitBy / 27 MsgIsTalkedToBy / 41 MsgIsHitBySpecialAbilityFrom / 42
//   MsgIsHitByAnySpecialAbilityFrom (vtable 0x01238C8C), scripted-thing handle slots 12 GetScriptThing / 13 Speak / 26
//   IsPerformingScriptTask (vtable 0x0127094C), ~CScriptThing 0x004AA840, GameCalls slots 7 NewScriptFrame, 70 GetHero, 126
//   GiveHeroGold, 264 GetHealth, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities, IsActiveThreadTerminating 0x00F35B30,
//   CV_MurderTwistFinalScript::WaitForEnflameReactionIfNecessary 0x00EB0700, CBaseObject 0x0099A380 / ~ 0x0099A430, movie PImp
//   dtor 0x006E7AB0, movie dtor 0x006E7B80, CCharString 0x0099EBF0 / ~ 0x0099EAE0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED" 0x012EFE78,
//   "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED_HERO_SUSSED" 0x012EFE44.
// Shape: the movie object is the landed CMeetSisterMessenger::Main 0x00E292C0 destructor-less view: retail expands its
//   destructor at the first block's in-loop exit and both normal ends and calls the out-of-line copy elsewhere.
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

void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoGivingRewardToHero()
{
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating())
            return;
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        Game.StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = Game;
        game.PauseAllNonScriptedEntities(true);
        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED", GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) {
                    game.PauseAllNonScriptedEntities(false);
                    EndMovieExpanded(speech_movie);
                    return;
                }
            }
            if (IsActiveThreadTerminating()) {
                game.PauseAllNonScriptedEntities(false);
                EndMovie(speech_movie);
                return;
            }
        }
        Game.GiveHeroGold(1000);
        ParentClass->SheriffState = SHERIFF_STATE_3;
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
            MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED_HERO_SUSSED", GROUP_SELECT_NONE, false, true, false);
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