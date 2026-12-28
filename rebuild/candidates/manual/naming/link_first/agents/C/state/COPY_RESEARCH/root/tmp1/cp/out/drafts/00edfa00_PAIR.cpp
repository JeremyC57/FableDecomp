// NScript::CV_TravellingHeroesScript::CTH_ThunderGirl::Main() -- Thunder's girl in the travelling-heroes village visit: alive filter on Me, keep Me persistent (removed once the gameflow is past 900), take scripted control through the quest's girl handle, stand at TH_ThunderGirlMarker2 looking at Thunder; until Thunder's scene starts, chat to the hero inside a paused movie sequence whenever he talks to Me; after the scene walk to MK_TH_EXIT and vanish once the hero is 10 units away and Me is off screen
// Leaf: ?Main@CTH_ThunderGirl@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 at
//   0x00EDFF27 and has it expanded at the exits with the release of PImp 0x006E7AB0 at 0x00EDFDB6, 0x00EDFEF0; the predicate's constructor through FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY,
//   as in the landed CTH_Whisper::Main 0x00EE3140: it is expanded and calls the copy of CScriptThing 0x004ABE90, which SetIsPushableByHero's argument has expanded.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EDFA00, 1387 bytes (+ int3 padding); entity-script vtable 0x012F4208 slot 1 (Main);
//   PDB ?Main@CTH_ThunderGirl@CV_TravellingHeroesScript@NScript@@EAEXXZ (factory 0x00EDF910, 0x1c bytes; the catalog labels this row CTH_ThunderBoy::Main -- the +0x58 handle is seh_Girl).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, ~CBaseClass 0x0099A2E0, ~CIsThingAlive 0x00E241B0 (predicate
//   vtable 0x012C32F0), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer 0x0099A380 /
//   0x0099A430, handle IsValid 0x00CD23B9 / Release 0x00CD2770, movie handle dtor 0x006E7B80 (its counted-pointer member
//   dtor 0x006E7AB0), CCharString 0x0099EBF0 / 0x0099EAE0, operator delete 0x00BFE9BC, IsDistanceBetweenThingsOver 0x00CBE3EA
//   (__fastcall); CScriptThing slots 6 GetPos, 27 MsgIsTalkedToBy; scripted-thing handle slots 5 MoveToThing, 12 GetScriptThing,
//   13 Speak, 26 IsPerformingScriptTask; GameCalls slots 7, 8, 70, 72, 108, 264, 370, 379, 421, 472, 475, 477, 498, 529, 844, 847.
// Strings: "TH_Thunder" 0x012F416C, "TH_ThunderGirlMarker2" 0x012F4244, "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E,
//   "TEXT_QST_B14_THUNDER_GIRLCHAT" 0x012F4224, "MK_TH_EXIT" 0x012F41C4.
// Layout: Ego_r.pdb CTH_ThunderGirl (0x1c): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18
//   (CQ_SunnyvaleMasterData: PostSavePosition +4). CV_TravellingHeroesScript sits 0x14 below the Ego_r.pdb offsets: seh_Girl
//   +0x58, ThunderKidsTalking +0x78, ThunderSceneStarted +0x79, ThunderSceneDone +0x7a.
// Shape: the handle is reached through ParentClass, by a reference where its control is given up. Twin: CTH_ThunderBoy::Main 0x00EDF3A0 (seh_Boy +0x68).
// Identity: slot 1 of the class table 0x012F4208, which the class's own Alloc 0x00EDF910 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
#include "fable_compiler.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_CTH_THUNDERGIRL_OVERRIDES
#include "engine/CV_TravellingHeroesScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/fable_script_distance.h"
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

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const NScript::CIsThingAlive& other) { return new NScript::CIsThingAlive(other); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_TravellingHeroesScript::CTH_ThunderGirl::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    Game.SetThingPersistent(Me, true);
    CQ_SunnyvaleMasterData* master = PMasterData;
    if (master->PostSavePosition > 900) {
        if (IsActiveThreadTerminating()) return;
        Game.RemoveThing(Me, false, true);
    }
    Game.EntitySetAsUseMovementInActions(Me, false);
    Game.SetIsPushableByHero(Me, false);
    {
        CScriptGameResourceObjectScriptedThingBase& handle = ParentClass.seh_Girl;
        if (handle.IsValid()) handle.Release();
    }
    while (!Game.StartScriptingEntity(Me, ParentClass.seh_Girl, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    CScriptThing thunder = Game.GetThingWithScriptName("TH_Thunder");
    Game.EntityTeleportToThing(Me, Game.GetThingWithScriptName("TH_ThunderGirlMarker2"), false);
    Game.EntityForceToLookAtThing(Me, thunder);
    Game.SetLookForFiniteTime(Me, false);
    while (!ParentClass.ThunderSceneStarted) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return;
            ParentClass.ThunderKidsTalking = true;
            unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
            MovieBase& speech_movie = *new (movie_storage) MovieBase;
            Game.StartMovieSequence("", speech_movie);
            CGameScriptInterfaceBase& game = Game;
            game.PauseAllNonScriptedEntities(true);
            if (Game.GetHealth(ParentClass.seh_Girl.GetScriptThing()) > 0.0f) {
                ParentClass.seh_Girl.Speak(Game.GetHero(), "TEXT_QST_B14_THUNDER_GIRLCHAT", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                while (ParentClass.seh_Girl.IsPerformingScriptTask()) {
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
            Game.EntitySetFacingAngleTowardsThing(Me, thunder, false);
            ParentClass.ThunderKidsTalking = false;
            game.PauseAllNonScriptedEntities(false);
            EndMovieExpanded(speech_movie);
        }
    }
    if (IsActiveThreadTerminating()) return;
    while (!ParentClass.ThunderSceneDone) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    ParentClass.seh_Girl.MoveToThing(Game.GetThingWithScriptName("MK_TH_EXIT"), 1.0f, (EScriptEntityMoveType)1, false, true, false, true);
    for (;;) {
        if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), 10.0f) && !Game.IsCameraPosOnScreen(Me.GetPos())) {
            if (IsActiveThreadTerminating()) return;
            Game.RemoveThing(Me, false, true);
            return;
        }
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_TravellingHeroesScript::CTH_ThunderGirl& other) { return new NScript::CV_TravellingHeroesScript::CTH_ThunderGirl(other); }
}
