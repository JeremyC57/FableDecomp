// NScript::CV_DemonDoorsScript::CDF_ShineLight::Main() -- demon-door face (shine a light): take scripted control of Me, make it persistent and immune, shut the nearest REGION_EXIT_POINT; each frame -- if the hero is within the trigger distance with the hand lamp lit, play the opening (teleport the hero to MK_DD, wide camera, opening line), fade the face out, open the door and reactivate the exit; else if the hero talks to the face, play the intro (hide the hero, close camera, intro line)
// Leaf: ?Main@CDF_ShineLight@CV_DemonDoorsScript@NScript@@EAEXXZ
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E6EA30, 1537 bytes (+ int3 padding), plain `ret`. Literals "CAM_DD_CLOSE" 0x012E8CA4,
//   "TEXT_QST_088_SHINE_LIGHT_INTRO" 0x012E8C84, "MK_DD" 0x012E8C7C, "CAM_DD_WIDE" 0x012E8C70, "TEXT_QST_088_SHINE_LIGHT_OPENING"
//   0x012E8C4C, "DD_ShineLight" 0x012E8C3C (sibling of the matched CDF_CombatMult::Main 0x00E6F710).
// Callees: CBaseIntelligentPointer ctor 0x0099A380 / dtor 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release 0x00CD2770 /
//   GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 / out-of-line dtor 0x007E74D0, movie handle
//   out-of-line dtor 0x006E7B80, CIsThingAlive (vtable 0x012C32F0, out-of-line dtor 0x00E241B0), CScriptThing copy 0x004ABE90 /
//   dtor 0x004AA840, RegisterFilter 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, operator delete 0x00BFE9BC, CCharString
//   0x0099EBF0 / 0x0099EAE0, CV_DemonDoorsScript::FadeOutFaceAndOpenDoor 0x00E6F040; GameCalls slots 7, 8, 70 GetHero,
//   81 GetNearestWithDefName, 72 GetThingWithScriptName, 185 IsHeroHandLampLit, 371 FixMovieSequenceCamera, 413 CameraUseCameraPoint, 472 EntityTeleportToThing, 511 EntitySetAsDrawable, IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), movie ctor 0x006E7B60 (out of line in the lamp arm), 264 GetHealth-sized float query, 370 StartMovieSequence,
//   379 PauseAllNonScriptedEntities, 477 SetThingPersistent, 516/517/526 damageable/killable/combo, 567 SetRegionExitAsActive;
//   CScriptThing slot 27 MsgIsTalkedToBy.
// Layout: Ego_r.pdb CDF_ShineLight (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CV_DemonDoorsScript),
//   PMasterData +0x18. CScriptDef DemonDoor_ShineLight_TriggerDistance at retail +0x1064. Handle hierarchy as the landed
//   CMeleeThunder::Main 0x00D58080.
// Shape: the CMeleeThunder handle model (implicit handle dtor expanded only at the first return, by VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md)).
// Naming wave 35: identity reg 00e6e3ca "DF_ShineLight" in 00e6e380; Alloc 00e6e960; vtable 012e8c20 slot 1; PDB ?Main@CDF_ShineLight@CV_DemonDoorsScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CDF_ShineLight::Main (wave3/labels_alloc.tsv); PDB ?Main@CDF_ShineLight@CV_DemonDoorsScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CDF_ShineLight@@QAEXXZ`; this source now defines the PDB member (outer stand-in CV_DemonDoorsScript moved into NScript); same bytes.
// Model: the counted pointer, the predicate, the two handles, the script base and the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_SCRIPT_FOR_MACRO   // the `for` macro of register_scripts.obj, engine/CEntityScriptBase.h
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CV_DemonDoorsScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
using NScript::CIsThingAlive;

// The endless loop is a `for` under the unit's macro, with the script language's check behind it: FableWin.exe tests a constant and jumps to that check at
//   the head of the loop (0x039C6285 to 0x039C6BF0). With this form VC7.1 calls ~CScriptGameResourceObjectMovieBase 0x006E7B80 (0x00E6EDEC, 0x00E6F00F) and
//   ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 (0x00E6F021) where Fable.exe does, without a control.
void NScript::CV_DemonDoorsScript::CDF_ShineLight::Main()
{
    CScriptGameResourceObjectScriptedThingBase face;
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (face.IsValid())
        face.Release();
    while (!Game->StartScriptingEntity(Me, face, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            {
                return;
            }
    }
    if (IsActiveThreadTerminating())
        {
            return;
        }
    Game->SetThingPersistent(Me, true);
    Game->EntitySetAsDamageable(Me, false);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    Game->EntitySetAsKillable(Me, false, false);
    CScriptThing exitPoint = Game->GetNearestWithDefName(Me, "REGION_EXIT_POINT");
    Game->SetRegionExitAsActive(exitPoint, false);
    for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            return;
        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), pGlobalScriptDef->DemonDoor_ShineLight_TriggerDistance) && Game->IsHeroHandLampLit()) {
            if (IsActiveThreadTerminating())
                {
                    return;
                }
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            Game->FixMovieSequenceCamera(true);
            Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("MK_DD"), false);
            Game->CameraUseCameraPoint(Game->GetThingWithScriptName("CAM_DD_WIDE"), Me, -1.0f, 0, -1);
            if (Game->GetHealth(face.GetScriptThing()) > 0.0f) {
                face.Speak(Game->GetHero(), "TEXT_QST_088_SHINE_LIGHT_OPENING", GROUP_SELECT_NONE, false, true, false);
                while (face.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
            }
            {
                CCharString door("DD_ShineLight");
                ParentClass.FadeOutFaceAndOpenDoor(Me, door);
            }
            Game->SetRegionExitAsActive(exitPoint, true);
            Game->FixMovieSequenceCamera(false);
            game->PauseAllNonScriptedEntities(false);
            return;
        } else if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                {
                    return;
                }
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            Game->FixMovieSequenceCamera(true);
            Game->EntitySetAsDrawable(Game->GetHero(), false);
            Game->CameraUseCameraPoint(Game->GetThingWithScriptName("CAM_DD_CLOSE"), Me, -1.0f, 0, -1);
            if (Game->GetHealth(face.GetScriptThing()) > 0.0f) {
                face.Speak(Game->GetHero(), "TEXT_QST_088_SHINE_LIGHT_INTRO", GROUP_SELECT_NONE, false, true, false);
                while (face.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    return;
                }
            }
            Game->EntitySetAsDrawable(Game->GetHero(), true);
            Game->FixMovieSequenceCamera(false);
            game->PauseAllNonScriptedEntities(false);
        }
    }
    if (IsActiveThreadTerminating())
        return;
}
