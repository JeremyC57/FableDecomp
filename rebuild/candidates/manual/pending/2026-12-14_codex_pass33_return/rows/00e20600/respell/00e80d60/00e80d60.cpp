// Leaf: ?PlayCutscene@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXVCCharString@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: both assignments and both handle releases expand.
#define FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CCountedPointer.h"
#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_cutscene.h"
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#define FABLE_RETAIL_FISH_ORGANISER_CUTSCENE_PASS33
#include "engine/NScript_CV_FishingCompetitionScript.h"

template<> void std::map<CCharString, CCharString>::clear();
void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::PlayCutscene(CCharString name)
{
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> actors;
    actors["HERO"] = seh_Hero;
    actors["FISH"] = seh_Organiser;
    Game.FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, actors, 0, &csargs, false, true);
    Game.FixMovieSequenceCamera(false);
    csargs.clear();
}
