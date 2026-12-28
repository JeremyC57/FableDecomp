// NScript::CQS_ScytheInfoScript::PlayCutscene(CCharString name, bool inMovieSequence) -- play a scripted cut-scene: take the hero under scripted control and enter him in the cast, fix the movie camera, run the cut-scene (inside a paused movie sequence when inMovieSequence), then release the camera and clear the argument and cast maps
// Leaf: ?PlayCutscene@CQS_ScytheInfoScript@NScript@@QAEXVCCharString@@_N@Z
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Inline-budget: `/Og-` with `#pragma optimize("g", on)` and `/d2vol9`, as in 0x00D0FE80. Measured 3 to 14: only 9 gives the function (8: 445 bytes, 10: 482); plain /O2 /Oy gives 537.
//   The marks behind ORCHARD_FARMER and FORCEINLINE_ASSIGN are needed, each measured with plain inline or without its switch; SCOPED_MOVIE is there for its body, its
//   mark is not needed. With them ~CCountedPointer<Movie> 0x006E7AB0 is a call here and expanded in the movie's deleting destructor 0x006E7BD0, as in Fable.exe.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E2A900, 499 bytes (`ret 8`; the callee destroys the by-value name).
// Callees: CBaseObject ctor / dtor / operator= 0x0099A380 / 0x0099A430 / 0x0099A3B0, CCharString 0x0099EBF0 / 0x0099EAE0, operator delete 0x00BFE9BC, the cast map's operator[]
//   0x00CD3D2E and clear 0x00CD3699, the argument map's clear 0x009AACE0, ~CCountedPointer<Movie> 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D; CGameScriptInterface slots 8, 70, 370,
//   371, 379. Texts "HERO" 0x01255174, "" 0x0122D70E.
// Layout: Game +0x40, cs_args +0x4C, cs_chars +0x58 (engine/CQS_ScytheInfoScript.h).
// Shape: the movie handle stands in a scope of its own (SpeechMovie, inferred from the cleanup, as in 0x00D0FE80): its destructor is expanded, the release of its pointer is called.
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCYTHE_INFO_PASS30
#define FABLE_RETAIL_SCYTHE_INFO_CUTSCENE_MEMBER_PASS32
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
#include "engine/CQS_ScytheInfoScript.h"

extern template void std::map<CCharString, CCharString>::clear();   // 0x009AACE0

void NScript::CQS_ScytheInfoScript::PlayCutscene(CCharString name, bool inMovieSequence)
{
    CScriptGameResourceObjectScriptedThingBase hero;
    Game.StartScriptingEntity(Game.GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    cs_chars["HERO"] = hero;
    Game.FixMovieSequenceCamera(true);
    if (inMovieSequence) {
        SpeechMovie speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        RunCutsceneMacro(name, cs_chars, 0, &cs_args, false, true);
    } else
        RunCutsceneMacro(name, cs_chars, 0, &cs_args, false, true);
    Game.FixMovieSequenceCamera(false);
    cs_args.clear();
    cs_chars.clear();
}
