// NScript::CQ_HeroSoulsBriarScript::PlayCutscene(CCharString name) -- play a Briar Rose cut-scene: take the hero under scripted control, cast him as HERO and the quest's Briar Rose handle as ROSE, then run the named cut-scene inside a paused movie sequence with the movie camera fixed, and clear the cut-scene arguments
// Leaf: ?PlayCutscene@CQ_HeroSoulsBriarScript@NScript@@QAEXVCCharString@@@Z
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Inline-budget: `/Og-` with `#pragma optimize("g", on)` and `/d2vol9`, as in 0x00D0FE80. Measured 5 to 14: only 9 gives the function (8: 619 bytes, 10: 655); plain /O2 /Oy gives 705.
//   The marks behind PRISON_EVENT, ORCHARD_FARMER and FORCEINLINE_ASSIGN are needed, each measured with plain inline or without its switch; SCOPED_MOVIE is there for its body, its
//   mark is not needed. With them ~CCountedPointer<Movie> 0x006E7AB0 is a call here and expanded in the movie's deleting destructor 0x006E7BD0, as in Fable.exe.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D823A0, 669 bytes (`ret 4`; the callee destroys the by-value name).
// Identity: FableWin.pdb has this name; the callers are CQ_HeroSoulsBriarScript::Main 0x00D80E40 and CBriarRose::Main 0x00D82640.
// Callees: CBaseObject ctor / dtor / operator= 0x0099A380 / 0x0099A430 / 0x0099A3B0, CCharString 0x0099EBF0 / 0x0099EAE0, malloc 0x00BFEA0E and free 0x00BFEA14 (header of the cast
//   map), operator delete 0x00BFE9BC, the cast map's operator[] 0x00CD3D2E and _M_erase 0x00CD344A, the argument map's clear 0x009AACE0, ~CCountedPointer<Movie> 0x006E7AB0,
//   RunCutsceneMacro 0x00CBFB7D; CGameScriptInterface slots 8, 70, 370, 371, 379. Texts "HERO" 0x01255174, "ROSE" 0x012CC604, "" 0x0122D70E.
// Layout: Game +0x40, seh_BriarRose +0x4C, csargs +0x5C (engine/CQ_HeroSoulsBriarScript.h).
// Shape: the movie handle stands in a scope of its own (SpeechMovie, inferred from the cleanup, as in 0x00D0FE80): its destructor is expanded, the release of its pointer is called.
#define FABLE_RETAIL_PRISON_EVENT_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP_CLEAR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/EScriptAIPriority.h"
#include "engine/CQ_HeroSoulsBriarScript.h"

void NScript::CQ_HeroSoulsBriarScript::PlayCutscene(CCharString name)
{
    CScriptGameResourceObjectScriptedThingBase hero;
    Game.StartScriptingEntity(Game.GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    cast["HERO"] = hero;
    cast["ROSE"] = seh_BriarRose;
    SpeechMovie speech;
    Game.StartMovieSequence("", speech.movie);
    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
    Game.FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, cast, 0, &csargs, false, true);
    Game.FixMovieSequenceCamera(false);
    csargs.clear();
}
