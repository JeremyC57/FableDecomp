// NScript::CCS_PlayCutsceneScript::Main() -- console cut-scene player: each script frame, wait for the console's play-cut-scene request; then take the hero under scripted control (priority 4), cast him as "Hero" and "HERO", run the cut-scene named by the console inside a paused movie sequence, release the hero and clear the request
// Leaf: ?Main@CCS_PlayCutsceneScript@NScript@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F01480, 734 bytes (736 with padding); PDB ?Main@CCS_PlayCutsceneScript@NScript@@UAEXXZ.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, malloc 0x00BFEA0E / free 0x00BFEA14 (the cast map's head node, inline
//   STLport ctor/dtor as the landed CRetailTree 0x00CDBF70 / 0x00CDBFB0 bodies), the map's recursive erase 0x00CD344A and
//   operator[] 0x00CD3D2E, CBaseObject ctor 0x0099A380 / dtor 0x0099A430 / operator= 0x0099A3B0, scripted-thing handle (vtable
//   0x0127094C) Release 0x00CD2770, movie handle (vtable 0x01260EF4) PImp dtor 0x006E7AB0, CCharString(const char*, long)
//   0x0099EBF0 / dtor 0x0099EAE0, operator delete 0x00BFE9BC, RunCutsceneMacro 0x00CBFB7D (__fastcall; PDB
//   ?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@...@PAV?$map@VCCharString@@_N...@PAV?$map@VCCharString@@V1@...@_N4@Z);
//   CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity (result dropped), 70 GetHero, 370 StartMovieSequence,
//   379 PauseAllNonScriptedEntities. Globals: the console's cut-scene name (CCharString) 0x0143E91C (Ego_r.pdb dynamic
//   initializer 'GlobalConsoleCutsceneName') and its play request (bool) 0x0143E8FC (descriptive name).
//   Literals "Hero" 0x012C4570, "HERO" 0x01255174, "" 0x0122D70E.
// Layout: engine/CCS_PlayCutsceneScript.h (Game +0x40); no member of the class itself is used here. The cast map is the retail 12-byte STLport tree {head, size, compare}, node 0x24 bytes.
// Shape: the landed CQS_ScytheInfoScript::PlayCutscene 0x00E2A900 model; the counted pointer's operator= reads the source's
//   Info before its Data (the other order swaps two loads in the second assignment).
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
#include "engine/CCS_PlayCutsceneScript.h"
extern CCharString GlobalConsoleCutsceneName;          // 0x0143E91C
extern bool GlobalConsolePlayCutscene;                 // 0x0143E8FC

void NScript::CCS_PlayCutsceneScript::Main()
{
    while (!IsActiveThreadTerminating()) {
        while (!GlobalConsolePlayCutscene) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            CScriptGameResourceObjectScriptedThingBase hero;
            Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
            cast["Hero"] = hero;
            cast["HERO"] = hero;
            {
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CGameScriptInterfaceBase* game = Game;
                game->PauseAllNonScriptedEntities(true);
                RunCutsceneMacro(GlobalConsoleCutsceneName, cast, 0, 0, true, true);
                game->PauseAllNonScriptedEntities(false);
            }
            hero.Release();
            GlobalConsolePlayCutscene = false;
        }
        Game->NewScriptFrame();
    }
}
