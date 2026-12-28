// NScript::CPersonalScript_AardvarkScript::Main() -- the DEMON test script: take the thing scripted "DEMON" under scripted control, start a paused movie sequence, wait a second, and if the demon is still alive have it speak "Smack my bitch up" to the hero and wait until it finishes; then wait two seconds, unpause, end the movie and release the demon
// Leaf: ?Main@CPersonalScript_AardvarkScript@NScript@@UAEXXZ
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 at
//   0x00EFC74B and has it expanded at the exits with the release of PImp 0x006E7AB0 at 0x00EFC761, 0x00EFC798; the same pragma round two returns: there Fable.exe calls the destructors of the handle 0x007E74D0
//   and of the thing 0x004AA840, which it has expanded at the return in the first loop.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EFC500, 721 bytes (+ int3 padding), plain `ret`.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0,
//   CBaseObject ctor 0x0099A380 / dtor 0x0099A430, the scripted-thing handle (Speak 0x007E7390, IsPerformingScriptTask
//   0x007E7450, GetScriptThing 0x007E7490, Release 0x00CD2770, out-of-line dtor 0x007E74D0), CScriptThing out-of-line dtor
//   0x004AA840 / ~CBaseClass 0x0099A2E0, movie PImp dtor 0x006E7AB0 and implicit dtor 0x006E7B80, operator delete
//   0x00BFE9BC; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName,
//   264 GetHealth, 370 StartMovieSequence, 376 Pause, 379 PauseAllNonScriptedEntities. Strings "DEMON" 0x012F6CD0,
//   "" 0x0122D70E, "Smack my bitch up" 0x012F6CBC; 0.0f 0x0122DEDC.
// Layout: CScriptBase keeps the game interface at +0x40; the class is the script's own, with Main as its slot 2.
// Shape: the handle and the demon are local variables; only the movie object is ended by hand.
// Identity: slot 2 of the class table 0x012F6CA8, which the class's own constructor 0x00EFC4C0 stores; virtual and public in Ego_r.pdb and FableWin.pdb.
#include "fable_compiler.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/ETextGroupSelectionMethod.h"
#include <new>
namespace NScript {
class CPersonalScript_AardvarkScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void Main();
};
}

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

void NScript::CPersonalScript_AardvarkScript::Main()
{
    CScriptThing demon = Game.GetThingWithScriptName("DEMON");
    CScriptGameResourceObjectScriptedThingBase handle;
    while (!Game.StartScriptingEntity(demon, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    {
        unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
        MovieBase& speech_movie = *new (movie_storage) MovieBase;
        Game.StartMovieSequence("", speech_movie);
        CGameScriptInterfaceBase& game = Game;
        game.PauseAllNonScriptedEntities(true);
        Game.Pause(1.0f);
        if (Game.GetHealth(handle.GetScriptThing()) > 0.0f) {
            handle.Speak(Game.GetHero(), "Smack my bitch up", GROUP_SELECT_NONE, false, true, false);
            while (handle.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) {
                    game.PauseAllNonScriptedEntities(false);
                    EndMovieExpanded(speech_movie);
                    goto done;
                }
            }
            if (IsActiveThreadTerminating()) {
                game.PauseAllNonScriptedEntities(false);
                EndMovie(speech_movie);
                goto done;
            }
        }
        Game.Pause(2.0f);
        game.PauseAllNonScriptedEntities(false);
        EndMovieExpanded(speech_movie);
        handle.Release();
    }
done:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
