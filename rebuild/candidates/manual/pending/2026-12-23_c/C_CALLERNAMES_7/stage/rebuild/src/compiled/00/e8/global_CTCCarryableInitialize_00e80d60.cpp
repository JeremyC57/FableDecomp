// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::PlayCutscene(CCharString name) -- cast the hero and the organiser and run the named cut-scene with the movie camera fixed
// Leaf: ?PlayCutscene@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E80D60, thiscall, `ret 4`.
// Identity: both PDBs, Ego_r.pdb 0x00EE0BD0 and FableWin.pdb 0x039EBDD0; the landed 0x00E80F10 and 0x00E81B40 call it.
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, the cast map operator[] 0x00CD3D2E and _M_erase 0x00CD344A, RunCutsceneMacro 0x00CBFB7D, the argument map's clear 0x009AACE0.
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ (the cast map's tree clear() (home 0x00CD3699, a size copy)) is emitted here but not referenced; the copy is the one the landed 0x00D32630 emits (PK_DEBT).
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);     // 0x00BFEA0E
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
void operator delete(void* p);                          // 0x00BFE9BC
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#define FABLE_RETAIL_FISH_ORGANISER_CUTSCENE_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY            // operator[] 0x00CD3D2E
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY          // _M_erase 0x00CD344A
enum EScriptAIPriority { };
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/NScript_CV_FishingCompetitionScript.h"
extern template void std::map<CCharString, CCharString>::clear();   // 0x009AACE0
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> CCutsceneCastMap;
typedef std::map<CCharString, bool> CCutsceneFlagMap;
typedef std::map<CCharString, CCharString> CCutsceneArgMap;
void __fastcall RunCutsceneMacro(const CCharString& name, CCutsceneCastMap& cast, CCutsceneFlagMap* flags, CCutsceneArgMap* args, bool a5, bool a6);   // 0x00CBFB7D

void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::PlayCutscene(CCharString name)
{
    CCutsceneCastMap cast;
    cast["HERO"] = seh_Hero;
    cast["FISH"] = seh_Organiser;
    Game->FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, cast, 0, &csargs, false, true);
    Game->FixMovieSequenceCamera(false);
    csargs.clear();
}
