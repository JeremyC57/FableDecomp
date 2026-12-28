#define FABLE_RETAIL_PRISON_EVENT_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "fable_assert.h"
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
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
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQS_ScytheInfoScript.h"

extern template void std::map<CCharString, CCharString>::clear();   // 0x009AACE0

void NScript::CQS_ScytheInfoScript::PlayCutscene(CCharString name, bool inMovieSequence)
{
    CScriptGameResourceObjectScriptedThingBase hero;
    Game.StartScriptingEntity(Game.GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    cs_chars["HERO"] = hero;
    Game.FixMovieSequenceCamera(true);
    if (inMovieSequence) {
        struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        RunCutsceneMacro(name, cs_chars, 0, &cs_args, false, true);
    } else
        RunCutsceneMacro(name, cs_chars, 0, &cs_args, false, true);
    Game.FixMovieSequenceCamera(false);
    cs_args.clear();
    cs_chars.clear();
}
