// CV_TravellingHeroesScript::PlayCutscene(CCharString name) -- take the hero under scripted control, cast him with the rival, girl and boy handles, run the named cut-scene inside a paused movie sequence with the fixed camera, then clear the cut-scene arguments
// Leaf: ?PlayCutscene@CV_TravellingHeroesScript@NScript@@QAEXVCCharString@@@Z
// Label: (catalog says CV_ExposeMayorScript, propagated:
//   ExposeMayor's PlayCutscene takes (CCharString, bool, bool); this one is `ret 4`, its cast keys are HERO/RIVAL/GIRL/BOY and
//   it reads handles +0x48/+0x58/+0x68 and the argument map +0x80 = Ego_r CV_TravellingHeroesScript seh_Rival / seh_Girl /
//   seh_Boy / csargs at PDB 92/108/124/148.)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE2DB0, 0x384 bytes, `ret 4` (the by-value name is destroyed here).
// Callees: CBaseObject ctor / operator= / dtor 0x0099A380 / 0x0099A3B0 / 0x0099A430, CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   malloc 0x00BFEA0E / free 0x00BFEA14, operator delete 0x00BFE9BC, the cast map's operator[] 0x00CD3D2E / _M_erase 0x00CD344A,
//   the argument map's clear 0x009AACE0, the movie PImp dtor 0x006E7AB0, the __fastcall cut-scene runner 0x00CBFB7D; Game
//   slots 8 StartScriptingEntity, 70 GetHero, 370 StartMovieSequence, 371 FixMovieSequenceCamera, 379 PauseAllNonScriptedEntities.
// Shape: the landed CQ_WizardBattleScript::CutsceneScreamers 0x00E1CD40 with a __forceinline handle operator= (the implicit one
//   is emitted out of line once four assignments share the function).
// Layout (retail = Ego_r.pdb - 0x14): Game +0x40, seh_Rival +0x48, seh_Girl +0x58, seh_Boy +0x68, csargs +0x80.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ (the cast map's tree clear() (home 0x00CD3699, a size copy)) is emitted here but not referenced; the copy is the one the landed 0x00D32630 emits (PK_DEBT).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CV_TravellingHeroesScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
template<> void std::map<CCharString, CCharString>::clear();   // 0x009AACE0

void NScript::CV_TravellingHeroesScript::PlayCutscene(CCharString name)
{
    CScriptGameResourceObjectScriptedThingBase seh_hero;
    Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
    mymap["HERO"] = seh_hero;
    mymap["RIVAL"] = seh_Rival;
    mymap["GIRL"] = seh_Girl;
    mymap["BOY"] = seh_Boy;
    CScriptGameResourceObjectMovieBase speech_movie;
    Game->StartMovieSequence("", speech_movie);
    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
    Game->FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, mymap, 0, &csargs, false, true);
    Game->FixMovieSequenceCamera(false);
    csargs.clear();
}
