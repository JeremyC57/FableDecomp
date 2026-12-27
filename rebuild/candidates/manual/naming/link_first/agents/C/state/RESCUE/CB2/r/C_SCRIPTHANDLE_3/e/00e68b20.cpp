// NScript::CV_ChickenKickingScript::PlayCutscene(CCharString name) -- play a chicken-kicking cut-scene with the hero, the chicken and the organiser
// Leaf: ?PlayCutscene@CV_ChickenKickingScript@NScript@@QAEXVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E68B20, 666 bytes, thiscall, `ret 4` (callee-destroyed by-value CCharString), no EH frame.
// Identity (proven): Ego_r.pdb names ?PlayCutscene@CV_ChickenKickingScript@NScript@@QAEXVCCharString@@@Z; called from
//   CChickenMaster::Main 0x00E64FB0 (entity vtable 0x012E747C); csargs / seh_Chicken / seh_ChickenMaster match Ego_r offsets.
//   Catalog label Game_InitializeArena is wrong.
// Callees: CBaseObject() 0x0099A380 / operator= 0x0099A3B0 / ~CBaseObject 0x0099A430, CCharString 0x0099EBF0 / 0x0099EAE0,
//   map<CCharString, CScriptGameResourceObjectScriptedThingBase>::operator[] 0x00CD3D2E / _M_erase 0x00CD344A,
//   map<CCharString, CCharString>::clear 0x009AACE0, RunCutsceneMacro 0x00CBFB7D, malloc 0x00BFEA0E / free 0x00BFEA14 /
//   operator delete 0x00BFE9BC; CGameScriptInterface slots 70 GetHero, 8 StartScriptingEntity, 371 FixMovieSequenceCamera.
// Data: vtables CScriptGameResourceObjectBase 0x0126008C, ScriptedThingBase 0x0127094C; "HERO" 0x01255174, "CHICKEN" 0x012E7E94,
//   "ORGANISER" 0x012E7E88.
// Layout (retail = Ego_r.pdb - 0x14): csargs +0x64 (12-byte STLport map), seh_Chicken +0x70, seh_ChickenMaster +0x80.
// Shape: as 0x00DA2CA0 without the movie / pause, passing &csargs and clearing it afterwards.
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
#include "engine/NScript_CV_ChickenKickingScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
template<> void std::map<CCharString, CCharString>::clear();   // 0x009AACE0

void NScript::CV_ChickenKickingScript::PlayCutscene(CCharString name)
{
    CScriptGameResourceObjectScriptedThingBase seh_hero;
    Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
    mymap["HERO"] = seh_hero;
    mymap["CHICKEN"] = seh_Chicken;
    mymap["ORGANISER"] = seh_ChickenMaster;
    Game->FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, mymap, 0, &csargs, false, true);
    Game->FixMovieSequenceCamera(false);
    csargs.clear();
}
