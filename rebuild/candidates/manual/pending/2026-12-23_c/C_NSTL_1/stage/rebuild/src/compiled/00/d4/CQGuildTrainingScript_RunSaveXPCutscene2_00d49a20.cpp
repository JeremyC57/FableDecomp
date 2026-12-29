// CQ_GuildTrainingScript::RunSaveXPCutscene2() -- take the real guildmaster and the hero under scripted control, cast them as "GM" and "HERO" and play CS_GUILD_SAVEXP2 in a paused movie sequence with the movie camera fixed
// Leaf: ?RunSaveXPCutscene2@CQ_GuildTrainingScript@NScript@@QAEXXZ
// (Leaf line added by NF178, 2026-11-20: the symbol the HEAD object defines; the row had none.)
// Layout: only Game (+0x40, right after the 0x40-byte retail CScriptBase) is touched; no rebuild/include/engine header exists for the class.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D49A20, length 815 bytes. Twin of RunSaveXPCutscene 0x00D496F0 (the
//   manifest names both "RunSaveXPCutscene2"); they differ only in the cut-scene literal ("CS_GUILD_SAVEXP2" 0x012CE910
//   here, "CS_GUILD_SAVEXP" 0x012CE900 there).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, ~CScriptThing 0x004AA840 (out of line)
//   / ~CBaseClass 0x0099A2E0 / operator delete 0x00BFE9BC, CBaseObject ctor 0x0099A380 / dtor 0x0099A430, scripted-thing
//   handle IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0 (out of line) / operator= 0x008ABD10, cast map
//   ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E, movie PImp dtor 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D
//   (__fastcall), CScriptBase::IsActiveThreadTerminating 0x00CB7940; the game script interface slots 7, 8, 70, 72, 370,
//   371, 379.
// Shape: the CScriptThing model of the landed CV_ChapelOfEvilScript::WatchForWeaponUnsheathed 0x00E6A340 and the handle /
//   movie model of the landed CQS_ScytheInfoScript::PlayCutscene 0x00E2A900 (inline destructors; VC7.1 expands them at
//   the guildmaster loop's in-loop return and calls the out-of-line copies on the shared exit tail).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS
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
#include "engine/CQ_GuildTrainingScript.h"
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_GuildTrainingScript::RunSaveXPCutscene2()
{
    CScriptThing guildmaster = Game->GetThingWithScriptName("TheRealGuildmaster");
    CScriptGameResourceObjectScriptedThingBase gm;
    if (gm.IsValid())
        gm.Release();
    while (!Game->StartScriptingEntity(guildmaster, gm, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase hero;
    if (hero.IsValid())
        hero.Release();
    while (!Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
    cast["GM"] = gm;
    cast["HERO"] = hero;
    CScriptGameResourceObjectMovieBase movie;
    Game->StartMovieSequence("", movie);
    CGameScriptInterfaceBase* game = Game;
    game->PauseAllNonScriptedEntities(true);
    Game->FixMovieSequenceCamera(true);
    RunCutsceneMacro("CS_GUILD_SAVEXP2", cast, 0, 0, false, true);
    Game->FixMovieSequenceCamera(false);
    game->PauseAllNonScriptedEntities(false);
}
