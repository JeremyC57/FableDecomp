// Leaf: ?ArenaIntroduction@CQ_CinemaTestScript@NScript@@QAEXXZ
// CQ_CinemaTestScript::ArenaIntroduction() -- take the hero under scripted control (priority 4), cast him as "Hero" and play the ARENA_HOH_INTRO cut-scene in a movie sequence
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Layout: only Game (+0x40, right after the 0x40-byte retail CScriptBase) is touched; engine/CQ_CinemaTestScript.h does not declare this function, so the class is written here.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F02210, length 586 bytes; called from 0x00F021F9 (CQ_CinemaTestScript::PhaseOne).
// Callees: CBaseObject ctor 0x0099A380 / dtor 0x0099A430 / operator= 0x0099A3B0, malloc 0x00BFEA0E / free 0x00BFEA14 (the
//   cast map's head node, inline), the map's recursive erase 0x00CD344A and operator[] 0x00CD3D2E, operator delete
//   0x00BFE9BC, movie PImp dtor 0x006E7AB0, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   RunCutsceneMacro 0x00CBFB7D (__fastcall); through the interface (+0x40): StartScriptingEntity (8), GetHero (70),
//   StartMovieSequence (370).
// Strings: "Hero" 0x012C4570, "" 0x0122D70E, "ARENA_HOH_INTRO" 0x012F7370.
// Shape: the landed NScript::CCS_PlayCutsceneScript::Main 0x00F01480 cast-map / handle / movie model (all inline); a
//   second scripted-thing handle is constructed and never used.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA                // the copy of ReleaseData here equals 0x007E70E0
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33               // the copy of clear() here equals 0x00CD3699
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptBase.h"

namespace NScript {
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
class CQ_CinemaTestScript : public CScriptBase {
public:
    CGameScriptInterface* Game;                        // +0x40
    void*                 Data;                        // +0x44
    void ArenaIntroduction();
};
}
void NScript::CQ_CinemaTestScript::ArenaIntroduction()
{
    CScriptGameResourceObjectScriptedThingBase hero;
    CScriptGameResourceObjectScriptedThingBase unused;
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    cast["Hero"] = hero;
    CScriptGameResourceObjectMovieBase movie;
    Game->StartMovieSequence("", movie);
    RunCutsceneMacro("ARENA_HOH_INTRO", cast, 0, 0, false, true);
}
