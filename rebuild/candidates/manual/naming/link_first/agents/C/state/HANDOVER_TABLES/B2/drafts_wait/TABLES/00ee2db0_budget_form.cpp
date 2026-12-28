#define FABLE_RETAIL_PRISON_EVENT_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "fable_assert.h"
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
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
#include "engine/CQ_SunnyvaleMasterData.h"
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
    struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
    Game.StartMovieSequence("", speech.movie);
    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
    Game.FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, cast, 0, &csargs, false, true);
    Game.FixMovieSequenceCamera(false);
    csargs.clear();
}
