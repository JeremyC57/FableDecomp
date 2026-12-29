// NScript::CQS_ScytheInfoScript::CScytheNearOracle::Main() -- Scythe waiting by the Oracle: take Me under scripted control, add the quest-core minimap marker and face the MK_OW_SCYTHE3 marker; then every frame: when the hero comes within 20 units and the 2-second timer has run out, face the hero; within 12 units, play CS_ORACLE_AWAKENS inside a paused movie sequence (Me cast as "SCYTHE"), flag the parent and remove Me; when the hero hits Me, speak the on-hit line and make Me and the hero allies
// Leaf: ?Main@CScytheNearOracle@CQS_ScytheInfoScript@NScript@@EAEXXZ
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E2A320, 1503 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Literals "HUD_ORB_QUEST_CORE" 0x01258AB0, "MK_OW_SCYTHE3" 0x012C7D28, "" 0x0122D70E, "SCYTHE" 0x012CC544,
//   "CS_ORACLE_AWAKENS" 0x012E2414, "SCRIPT_NAME_HERO" 0x0125D1C8, "TEXT_QST_B03_SCYTHE_ON_HIT_RETURNED" 0x012E23F0.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, ~CIsThingAlive 0x00E241B0, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseObject 0x0099A380 / 0x0099A430, handle IsValid 0x00CD23B9 /
//   Release 0x00CD2770 / GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 / operator=
//   0x008ABD10 / dtor 0x007E74D0, movie handle dtor 0x006E7B80 (counted-pointer member dtor 0x006E7AB0), CTimer dtor 0x00CD4470,
//   cast map operator[] 0x00CD3D2E, CQS_ScytheInfoScript::PlayCutscene 0x00E2A900, IsDistanceBetweenThingsUnder 0x00CBE2FF;
//   CGameScriptInterface slots 7, 8, 70, 72, 87-90 timers (through pDSTGame 0x0143E8F8), 108, 264, 350, 352, 370, 379, 475, 599.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQS_ScytheInfoScript: oracle-awakened flag +0x48,
//   cutscene cast map +0x58).
// Shape: the CEndScythe (0x00D79D50) handle model; __forceinline CTimer ctor/dtor/accessors keep the timer index in ebp (home
//   slot) across the loop, inline_depth(0) at the two returns of the hit block keeps the movie and CTimer destructors out of line there as retail does,
//   and the main loop is `for (;; Game->NewScriptFrame())` under the `for` macro, with a second check behind it; no region is needed at the end of the hit block.
// Naming wave 35: identity reg 00e29bcc "ScytheNearOracle" in 00e29b20; Alloc 00e2a020; vtable 012e23b8 slot 1; PDB ?Main@CScytheNearOracle@CQS_ScytheInfoScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CScytheNearOracle::Main (wave3/labels_alloc.tsv); PDB ?Main@CScytheNearOracle@CQS_ScytheInfoScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CScytheNearOracle@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQS_ScytheInfoScript moved into NScript); same bytes.
// Model: the local classes are replaced by the shared headers; the members are MissionSucceeded +0x48 and cs_chars +0x58 (Ego_r.pdb). ~CCountedPointer<MovieBase> 0x006E7AB0 is declared only: Fable.exe calls it here.
// Inline-budget: FABLE_FORCEINLINE on the four CTimer members -- the timer index stays in ebp as in Fable.exe (with the header's plain inline bodies 1437 v 1503 bytes); #pragma inline_depth(0) at the two returns of the hit block (without either of them Main differs).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_SCYTHE_INFO_CUTSCENE_MEMBER_PASS32
// The cast map is the retail STLport 4.6 map<CCharString, CScriptGameResourceObjectScriptedThingBase> (Ego_r.pdb cs_chars; 12 bytes) from the shared header.
// Fidelity: scaffolding, not retail (declared only): FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY and _MAP_INDEX_DECL_ONLY leave the cast map's _M_erase and operator[] declared but not
//   defined, so this file refers to the owner rows 0x00CD344A and 0x00CD3D2E instead of writing its own pick-any copies (NF354; brief NF352: every such use is marked).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CTimer.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
FABLE_FORCEINLINE CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
FABLE_FORCEINLINE CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define FABLE_RETAIL_SCYTHE_INFO_PASS30       // the full class; behind engine/CTimer.h, whose plain inline timer bodies it would switch on
#include "engine/CQS_ScytheInfoScript.h"
#include "engine/fable_script_distance.h"
class CScriptGameResourceObjectMovieBase;
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EHeroAbility.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }

#define for if (0) {} else for   // the script units of FableWin.exe are built with it
void NScript::CQS_ScytheInfoScript::CScytheNearOracle::Main()
{
    {
        NScript::CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase face;
    if (face.IsValid())
        face.Release();
    while (!Game->StartScriptingEntity(Me, face, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->MiniMapAddMarker(Me, "HUD_ORB_QUEST_CORE");
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetThingWithScriptName("MK_OW_SCYTHE3"), false);
    CTimer timer;
    for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            return;
        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 20.0f) && timer.GetTime() == 0) {
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
            timer = 2;
        }
        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 12.0f)) {
            if (IsActiveThreadTerminating())
                return;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            Game->MiniMapRemoveMarker(Me);
            ParentClass.cs_chars["SCYTHE"] = face;
            ParentClass.PlayCutscene("CS_ORACLE_AWAKENS", false);
            ParentClass.MissionSucceeded = true;
            Game->RemoveThing(Me, false, true);
            game->PauseAllNonScriptedEntities(false);
        }
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            if (Game->GetHealth(face.GetScriptThing()) > 0.0f) {
                face.Speak(Game->GetHero(), "TEXT_QST_B03_SCYTHE_ON_HIT_RETURNED", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                while (face.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
#pragma inline_depth(0)
                        return;
#pragma inline_depth()
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                }
            }
            Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
            Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
            game->PauseAllNonScriptedEntities(false);
        }
    }
    if (IsActiveThreadTerminating())
        return;
}
#undef for
