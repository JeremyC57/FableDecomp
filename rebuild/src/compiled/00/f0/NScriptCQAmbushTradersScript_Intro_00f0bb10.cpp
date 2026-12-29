// Leaf: ?Intro@CQ_AmbushTradersScript@NScript@@QAEXXZ
// CQ_AmbushTradersScript::Intro() -- the Gibbet Hill ambush intro: take the four bandit allies and the hero under scripted control, cast them as BAN1..BAN4 and HERO and play CS_GIBBETHILL_AMBUSH_INTRO (with the quest's cut-scene flag map) in a paused movie sequence with the camera fixed, release all five and set BanditIntroDone
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F0BB10, length 1579 bytes.
// Callees: CBaseObject ctor/dtor/operator= 0x0099A380 / 0x0099A430 / 0x0099A3B0, CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, CRT malloc 0x00BFEA0E / free 0x00BFEA14 (cast-map header), operator delete 0x00BFE9BC, cast map
//   operator[] 0x00CD3D2E and _M_erase 0x00CD344A, scripted-thing handle IsValid 0x00CD23B9 / Release 0x00CD2770, movie
//   PImp dtor 0x006E7AB0, cut-scene runner 0x00CBFB7D (__fastcall); the game script interface (+0x40) slots 8
//   StartScriptingEntity, 70 GetHero, 370 StartMovieSequence, 371 FixMovieSequenceCamera, 379 PauseAllNonScriptedEntities.
// Strings: "HERO" 0x01255174, "BAN1" 0x012D1F04, "BAN2" 0x012D1EFC, "BAN3" 0x012D1EF4, "BAN4" 0x012D241C,
//   "CS_GIBBETHILL_AMBUSH_INTRO" 0x012F828C, "" 0x0122D70E.
// Layout (retail = Ego_r.pdb - 0x14, -4 per preceding 12-byte STLport vector): BanditIntroDone +0x4d, AllBandits +0xa8,
//   CSFlagMap +0x1b8.
// Shape: cast/movie model of the landed CQ_HeroSoulsBriarScript::PlayCutscene 0x00D823A0 (cast map with an inline
//   destructor, implicit-literal movie name, one named copy of Game for the pause pair); here every
//   handle destructor is inline.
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
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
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
inline CScriptThing::~CScriptThing() {}

namespace NScript {
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
class CQ_AmbushTradersScript : public CScriptBase {
public:
    CGameScriptInterface* Game;                         // +0x40
    void*                 PMasterData;                  // +0x44
    unsigned char         _pad48[0x4d - 0x48];
    bool                  BanditIntroDone;              // +0x4d
    unsigned char         _pad4e[0xa8 - 0x4e];
    std::vector<CScriptThing>  AllBandits;                   // +0xa8
    unsigned char         _padb4[0x1b8 - 0xb4];
    std::map<CCharString, bool> CSFlagMap;                    // +0x1b8
    void Intro();
};

}
void NScript::CQ_AmbushTradersScript::Intro()
{
    CScriptGameResourceObjectScriptedThingBase bandit1;
    CScriptGameResourceObjectScriptedThingBase bandit2;
    CScriptGameResourceObjectScriptedThingBase bandit3;
    CScriptGameResourceObjectScriptedThingBase bandit4;
    Game->StartScriptingEntity(AllBandits[0], bandit1, SCRIPT_AI_PRIORITY_HIGHEST);
    Game->StartScriptingEntity(AllBandits[1], bandit2, SCRIPT_AI_PRIORITY_HIGHEST);
    Game->StartScriptingEntity(AllBandits[2], bandit3, SCRIPT_AI_PRIORITY_HIGHEST);
    Game->StartScriptingEntity(AllBandits[3], bandit4, SCRIPT_AI_PRIORITY_HIGHEST);
    CScriptGameResourceObjectScriptedThingBase hero;
    Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
    {
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = hero;
        cast["BAN1"] = bandit1;
        cast["BAN2"] = bandit2;
        cast["BAN3"] = bandit3;
        cast["BAN4"] = bandit4;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CGameScriptInterface* game = Game;
        game->PauseAllNonScriptedEntities(true);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_GIBBETHILL_AMBUSH_INTRO", cast, &CSFlagMap, 0, false, true);
        Game->FixMovieSequenceCamera(false);
        game->PauseAllNonScriptedEntities(false);
    }
    if (bandit1.IsValid())
        bandit1.Release();
    if (bandit2.IsValid())
        bandit2.Release();
    if (bandit3.IsValid())
        bandit3.Release();
    if (bandit4.IsValid())
        bandit4.Release();
    if (hero.IsValid())
        hero.Release();
    BanditIntroDone = true;
}
