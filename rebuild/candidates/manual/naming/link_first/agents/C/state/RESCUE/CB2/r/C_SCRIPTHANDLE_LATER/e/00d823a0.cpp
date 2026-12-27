// NScript::CQ_HeroSoulsBriarScript::PlayCutscene(CCharString name) -- play a Briar Rose cut-scene: take the hero under scripted control, cast him as HERO and the quest's Briar Rose handle as ROSE, then run the named cut-scene inside a paused movie sequence with the movie camera fixed, and clear the cut-scene arguments
// Leaf: ?PlayCutscene@CQ_HeroSoulsBriarScript@NScript@@QAEXVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D823A0, 667 bytes (`ret 4`; the by-value name is destroyed by the callee).
//   Catalog label CWomanToAttract::DoLeavingCutscene is propagated and wrong: the callers are CQ_HeroSoulsBriarScript::Main
//   0x00D80E40 and CBriarRose::Main 0x00D82640, `this` holds the CGameScriptInterface at +0x40 (a quest script, not an
//   entity script), and FableWin.pdb names ?PlayCutscene@CQ_HeroSoulsBriarScript@NScript@@QAEXVCCharString@@@Z.
// Callees: CBaseObject ctor/dtor/operator= 0x0099A380 / 0x0099A430 / 0x0099A3B0, CCharString 0x0099EBF0 / 0x0099EAE0, CRT
//   malloc 0x00BFEA0E / free 0x00BFEA14 (cast-map header), operator delete 0x00BFE9BC, cast map operator[] 0x00CD3D2E and
//   _M_erase 0x00CD344A, argument map clear 0x009AACE0, movie PImp dtor 0x006E7AB0, cut-scene runner 0x00CBFB7D (__fastcall);
//   CGameScriptInterface slots 8 StartScriptingEntity, 70 GetHero, 370 StartMovieSequence, 371 FixMovieSequenceCamera,
//   379 PauseAllNonScriptedEntities. Literals "HERO" 0x01255174, "ROSE" 0x012CC604, "" 0x0122D70E.
// Layout (retail = Ego_r.pdb - 0x14, 12-byte STLport maps): Game +0x40, PlayedBriarCS +0x48, seh_BriarRose +0x4c (PDB +0x60),
//   csargs +0x5c (PDB +0x70).
// Shape: the landed CQ_WaspBossScript::WaspIntro 0x00E12F20 model (local cast map with malloc'd header, implicit-literal
//   movie name, one named copy of Game for the pause pair); here the cast map's destructor is inline (free of the header).
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ (the cast map's tree clear() (home 0x00CD3699, a size copy)) is emitted here but not referenced; the copy is the one the landed 0x00D32630 emits (PK_DEBT).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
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
#include "engine/CQ_HeroSoulsBriarScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
template<> void std::map<CCharString, CCharString>::clear();   // 0x009AACE0

void NScript::CQ_HeroSoulsBriarScript::PlayCutscene(CCharString name)
{
    CScriptGameResourceObjectScriptedThingBase seh_hero;
    Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
    mymap["HERO"] = seh_hero;
    mymap["ROSE"] = seh_BriarRose;
    CScriptGameResourceObjectMovieBase speech_movie;
    Game->StartMovieSequence("", speech_movie);
    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
    Game->FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, mymap, 0, &csargs, false, true);
    Game->FixMovieSequenceCamera(false);
    csargs.clear();
}
