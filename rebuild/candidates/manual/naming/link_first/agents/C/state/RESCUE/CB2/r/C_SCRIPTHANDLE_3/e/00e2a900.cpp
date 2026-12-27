// CQS_ScytheInfoScript::PlayCutscene(CCharString name, bool inMovieSequence) -- play a scripted cut-scene: take the hero under scripted control and enter him in the cut-scene cast as the hero, fix the movie camera, run the cut-scene (inside a paused movie sequence when inMovieSequence), then release the camera and clear the argument and cast maps
// Leaf: ?PlayCutscene@CQS_ScytheInfoScript@NScript@@QAEXVCCharString@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E2A900, 499 bytes (`ret 8`; the by-value name is destroyed by the callee). Callees: CBaseObject
// ctor/dtor/operator= 0x0099A380 / 0x0099A430 / 0x0099A3B0, CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0, operator delete
// 0x00BFE9BC, the cast map's operator[] 0x00CD3D2E and clear 0x00CD3699, the argument map's clear 0x009AACE0, the movie PImp dtor
// 0x006E7AB0, the __fastcall cut-scene runner 0x00CBFB7D (descriptive name; ecx = name, edx = the cast map, then 0, &cs_args, 0, true);
// CGameScriptInterface (+0x40) slots 8 StartScriptingEntity, 70 GetHero, 370 StartMovieSequence, 371 FixMovieSequenceCamera, 379
// PauseAllNonScriptedEntities (ghidra_out/cgsi_slots_aligned.tsv). Vtables: ScriptedThingBase 0x0127094C, MovieBase 0x01260EF4,
// ScriptGameResourceObjectBase 0x0126008C. Literals: the cast key @ 0x01255174 (text not recovered; "HERO" is a placeholder,
// relocation-masked), "" 0x0122D70E.
// Layout (retail = Ego_r.pdb - 0x14, 12-byte STLport maps): Game +0x40, MissionSucceeded +0x48, cs_args +0x4c, cs_chars +0x58.
// Shape: the cast-map key converts IMPLICITLY (the temporary's address is re-taken for the push); CCountedPointer::operator= copies
// the source's Data/Info into locals before releasing (two frame words); the scripted-thing handle's destructor is inline (PImp
// release + base vptr store) while the movie handle's PImp dtor is out of line (as the landed CFireHeartHolder::Main 0x00DF2D30); the
// movie-sequence name is a block-local named string; Pause/unpause go through one named copy of Game.
// Pick-any: ?clear@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEXXZ (the cast map's clear() (home 0x00CD3699; here the jump to it)) is emitted here but not referenced; the copy is the one the landed 0x00CBFB7D emits (PK_DEBT).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCYTHE_INFO_PASS30
#define FABLE_RETAIL_SCYTHE_INFO_CUTSCENE_MEMBER_PASS32
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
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
#include "engine/CQS_ScytheInfoScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
template<> void std::map<CCharString, CCharString>::clear();   // 0x009AACE0

void NScript::CQS_ScytheInfoScript::PlayCutscene(CCharString name, bool inMovieSequence)
{
    CScriptGameResourceObjectScriptedThingBase seh_hero;
    Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
    cs_chars["HERO"] = seh_hero;
    Game->FixMovieSequenceCamera(true);
    if (inMovieSequence) {
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        RunCutsceneMacro(name, cs_chars, 0, &cs_args, false, true);
    } else
        RunCutsceneMacro(name, cs_chars, 0, &cs_args, false, true);
    Game->FixMovieSequenceCamera(false);
    cs_args.clear();
    cs_chars.clear();
}
