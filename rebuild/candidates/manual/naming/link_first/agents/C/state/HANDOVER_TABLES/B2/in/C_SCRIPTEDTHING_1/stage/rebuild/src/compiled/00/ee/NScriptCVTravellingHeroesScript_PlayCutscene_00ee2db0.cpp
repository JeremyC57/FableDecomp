// NScript::CV_TravellingHeroesScript::PlayCutscene(CCharString name) -- take the hero under scripted control, cast him with the rival, girl and boy handles, run the named cut-scene inside a paused movie sequence with the fixed camera, then clear the cut-scene arguments
// Leaf: ?PlayCutscene@CV_TravellingHeroesScript@NScript@@QAEXVCCharString@@@Z
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Inline-budget: `/Og-` with `#pragma optimize("g", on)` and `/d2vol9`, as in 0x00D0FE80. Measured 6 to 14: only 9 gives the function (8: 852 bytes, 10: 888); plain /O2 /Oy gives 938.
//   The marks behind PRISON_EVENT, ORCHARD_FARMER and FORCEINLINE_ASSIGN are needed, each measured with plain inline or without its switch; SCOPED_MOVIE is there for its body, its
//   mark is not needed. With them ~CCountedPointer<Movie> 0x006E7AB0 is a call here and expanded in the movie's deleting destructor 0x006E7BD0, as in Fable.exe.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE2DB0, 902 bytes (`ret 4`; the callee destroys the by-value name).
// Identity: the cast keys HERO, RIVAL, GIRL and BOY and the handles at +0x48, +0x58 and +0x68 are the members seh_Rival, seh_Girl and seh_Boy of this class.
// Callees: CBaseObject ctor / dtor / operator= 0x0099A380 / 0x0099A430 / 0x0099A3B0, CCharString 0x0099EBF0 / 0x0099EAE0, malloc 0x00BFEA0E and free 0x00BFEA14 (header of the cast
//   map), operator delete 0x00BFE9BC, the cast map's operator[] 0x00CD3D2E and _M_erase 0x00CD344A, the argument map's clear 0x009AACE0, ~CCountedPointer<Movie> 0x006E7AB0,
//   RunCutsceneMacro 0x00CBFB7D; CGameScriptInterface slots 8, 70, 370, 371, 379.
// Layout: Game +0x40, seh_Rival +0x48, seh_Girl +0x58, seh_Boy +0x68, csargs +0x80 (engine/CV_TravellingHeroesScript.h).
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
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER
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
#include "engine/CV_TravellingHeroesScript.h"

void NScript::CV_TravellingHeroesScript::PlayCutscene(CCharString name)
{
    CScriptGameResourceObjectScriptedThingBase hero;
    Game.StartScriptingEntity(Game.GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    cast["HERO"] = hero;
    cast["RIVAL"] = seh_Rival;
    cast["GIRL"] = seh_Girl;
    cast["BOY"] = seh_Boy;
    SpeechMovie speech;
    Game.StartMovieSequence("", speech.movie);
    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
    Game.FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, cast, 0, &csargs, false, true);
    Game.FixMovieSequenceCamera(false);
    csargs.clear();
}
