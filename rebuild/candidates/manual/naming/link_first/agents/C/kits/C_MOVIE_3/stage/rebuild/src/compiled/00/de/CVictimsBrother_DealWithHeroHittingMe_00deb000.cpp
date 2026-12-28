// CVictimsBrother::DealWithHeroHittingMe() -- count the hero's hit on the evil brother; after the first hit he just says "run away", on the first hit (while alive) a paused movie plays his "on hit" line and he and the hero become allies
// Leaf: ?DealWithHeroHittingMe@CVictimsBrother@CQ_RansomVictimScript@NScript@@AAEXXZ
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 at
//   0x00DEB1F0, 0x00DEB20D and has it expanded at the exits with the release of PImp 0x006E7AB0 at 0x00DEB25E; with a plain local variable VC7.1 does not give both.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DEB000, 0x27C bytes, plain `ret`.
// Callees: IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject 0x0099A380 / ~ 0x0099A430,
//   movie PImp dtor 0x006E7AB0, movie dtor 0x006E7B80 (out of line at the in-loop and after-loop exits), ~CScriptThing
//   0x004AA840; Game slots 7, 70 GetHero, 264 GetHealth, 364 AddNewConversation, 365 AddPersonToConversation, 366
//   AddLineToConversation, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities, 599 EntitySetThingAsAllyOfThing; the
//   brother handle's slots 12 GetScriptThing / 13 Speak / 26 IsPerformingScriptTask. 0.0f 0x0122DEDC.
// Shape: the landed CMurderTwistSheriff::DoGivingRewardToHero 0x00EB15C0 (movie object, cached `game` pointer).
// Layout (retail = Ego_r.pdb - 0x14): ParentClass +0x14; CQ_RansomVictimScript HitEvilBrotherAndProtection +0x58,
//   seh_Brother +0x9c.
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
#include "engine/CQ_RansomVictimScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"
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

void NScript::CQ_RansomVictimScript::CVictimsBrother::DealWithHeroHittingMe()
{
    TRetVoid _Fail_Val;
    ++ParentClass.HitEvilBrotherAndProtection;
    if (ParentClass.HitEvilBrotherAndProtection > 1) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        long conversation = Game.AddNewConversation(Me, false, false);
        Game.AddPersonToConversation(conversation, Game.GetHero());
        Game.AddLineToConversation(conversation, "TEXT_QST_B06_BROTHER_ON_RUN_AWAY_10", false, Me, Game.GetHero());
    } else if (Game.GetHealth(Me) > 0.0f) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        Game.StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = Game;
        game.PauseAllNonScriptedEntities(true);
        if (Game.GetHealth(ParentClass.seh_Brother.GetScriptThing()) > 0.0f) {
            ParentClass.seh_Brother.Speak(Game.GetHero(), "TEXT_QST_B06_BROTHER_ON_HIT", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
            while (ParentClass.seh_Brother.IsPerformingScriptTask()) {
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
        Game.EntitySetThingAsAllyOfThing(Me, Game.GetHero());
        Game.EntitySetThingAsAllyOfThing(Game.GetHero(), Me);
        game.PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
    }
}
