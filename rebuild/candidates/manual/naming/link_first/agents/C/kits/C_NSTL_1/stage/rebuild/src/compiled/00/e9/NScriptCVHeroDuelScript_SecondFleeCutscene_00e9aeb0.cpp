// CV_HeroDuelScript::SecondFleeCutscene() -- hide the health bar, drop Thunder's minimap marker, take Thunder and then the hero under scripted control, play CS_GIBBETHILL_HERODUEL_FLEE with both cast inside a paused movie sequence, then restore Thunder's cutscene behaviour and flag that he entered the cave first
// Leaf: ?SecondFleeCutscene@CV_HeroDuelScript@NScript@@QAEXXZ
// (Leaf line added by NF178, 2026-11-20: the symbol the HEAD object defines; the row had none.)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E9AEB0, 0x387 bytes, plain `ret`.
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject 0x0099A380 / ~ 0x0099A430, the handle's IsValid 0x00CD23B9 /
//   Release 0x00CD2770 / operator= 0x008ABD10 / out-of-line dtor 0x007E74D0, the cast map's ctor 0x00CDBF70 / operator[]
//   0x00CD3D2E / dtor 0x00CDBFB0, the movie PImp dtor 0x006E7AB0, the __fastcall cut-scene runner 0x00CBFB7D, operator delete
//   0x00BFE9BC, ~CScriptThing 0x004AA840, IsActiveThreadTerminating 0x00CB7940; Game slots 7, 8 StartScriptingEntity, 70
//   GetHero, 72 GetThingWithScriptName, 352 MiniMapRemoveMarker, 370 StartMovieSequence, 371 FixMovieSequenceCamera, 379
//   PauseAllNonScriptedEntities, 512 EntitySetCutsceneBehaviour.
// Shape: the landed CQ_WizardBattleScript::CutsceneScreamers 0x00E1CD40 (cast map, movie, cached `game`) plus the
//   CMeleeThunder::Main 0x00D58080 handle (IsValid/Release, implicit dtor); the handles live in an inner block, and only
//   the first wait loop's exit expands their destructors.
// Layout (retail = Ego_r.pdb - 0x14): Game +0x40, OkToShowHealthBar +0x4e, ThunderEnteredCaveFirst +0x4f.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31   // ~CCountedPointer<MovieBase> declared only: 0x006E7AB0, called out of line
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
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
#include "engine/ECutsceneBehaviour.h"
#include "engine/NScript_CV_HeroDuelScript.h"
inline CScriptThing::~CScriptThing() {}

void NScript::CV_HeroDuelScript::SecondFleeCutscene()
{
    OkToShowHealthBar = false;
    CScriptThing thunder = Game->GetThingWithScriptName("Thunder");
    Game->MiniMapRemoveMarker(thunder);
    {
        CScriptGameResourceObjectScriptedThingBase thunderHandle;
        if (thunderHandle.IsValid())
            thunderHandle.Release();
        while (!Game->StartScriptingEntity(thunder, thunderHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetCutsceneBehaviour(thunder, CUTSCENE_BEHAVIOUR_NOT_PAUSED);
        CScriptGameResourceObjectScriptedThingBase heroHandle;
        if (heroHandle.IsValid())
            heroHandle.Release();
        while (!Game->StartScriptingEntity(Game->GetHero(), heroHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = heroHandle;
            cast["THUNDER"] = thunderHandle;
            CScriptGameResourceObjectMovieBase movie;
            {
                CCharString sequence("");
                Game->StartMovieSequence(sequence, movie);
            }
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_GIBBETHILL_HERODUEL_FLEE", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            game->PauseAllNonScriptedEntities(false);
        }
    }
    Game->EntitySetCutsceneBehaviour(thunder, CUTSCENE_BEHAVIOUR_PAUSED);
    ThunderEnteredCaveFirst = true;
    OkToShowHealthBar = true;
    return;
}
