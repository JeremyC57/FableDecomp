// NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman::Main() -- the Oakvale affair woman's entity thread: predicate "conscious", take
//   scripting control, then each frame walk back home when away, answer a hit by the hero (a bad deed) or a talk (busy line) inside a speech
//   movie with the entities paused, play the kiss / hug reactions the parent requests, and run off and vanish once her wife comes near
// Leaf: ?Main@CNOVI_AffairWoman@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DB1F00, 2714 bytes, thiscall. Identity (two sources): Ego_r.pdb and FableWin.pdb PUBLIC32
//   ?Main@CNOVI_AffairWoman@CQ_NewOakValeIntroScript@NScript@@EAEXXZ.
// Inferred: `if (false) {} else for (;; Game.NewScriptFrame())` is the constant-false prefix and frame increment FableWin's line records
//   show at +0x221 / +0x22C (Codex pass 32 PROBES).
// Text: Codex pass 32 unit (pending/2026-12-11_codex_pass32_return/t1b/00db1f00), read as text, with one change: the opt-in
//   FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR is dropped (Main unchanged; the object's
//   ??_GCScriptGameResourceObjectScriptedThingBase copy then reads EQ at 0x007E7520 instead of NEQ). No scaffolding helper.
// Pick-any: the object's ??_GCIsThingConscious@NScript@@UAEPAXI@Z copy (46 bytes: calls ~CPredicateBase where retail stores the base
//   vptr; stored in the row's CIsThingConscious vftable, retail slot 2 = 0x00CDDB10, 45 bytes) differs from retail and is identical (bytes,
//   relocations, selection) to the copies landed 0x00E799F0 and 0x00DB3FA0 emit (2026-11-24 decision; T3 0x00CDDB10 line). No text
//   measured gives the 45-byte copy with Main unchanged (kit logs/PROBES_COPY.txt).
// Revisit: inline-depth -- byte-exact with one #pragma inline_depth(1) region round the row-local FABLE_FORCEINLINE ~CIsThingConscious
//   (see Inline-budget below); redo if a pragma-free form turns up (docs/pipeline/INLINE_DEPTH_REVISIT.md)
// Inline-budget: the predicate constructor expands, and its destructor calls
// the CScriptThing destructor when releasing the full-expression temporary.
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BARRELMAN_THERESA
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptEntityMoveType.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_distance.h"
#undef FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_animation_defaults.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingConscious.h"
#include "engine/TRetVoid.h"

inline CScriptThing::~CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingConscious(thing); }
}
// Inline-budget: keep the native member call at the predicate temporary and the full out-of-line destructor.
inline void NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingConscious(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing AffairWife = Game.GetThingWithScriptName("NOVI_AffairWife");
    CScriptThing AffairMan = Game.GetThingWithScriptName("NOVI_AffairMan");
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (IsDistanceFromThingToPositionOver(Me, Me.GetHomePos(), 0.1f)) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            float local_range = 0.0f;
            C3DVector local_position = Me.GetHomePos();
            EScriptEntityMoveType local_movetype = ENTITY_MOVE_WALK;
            while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
            (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            ParentClass.TalkingToWoman = true;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game.GetHero(), "TEXT_QST_048_AFFAIRWOMAN_ON_HIT", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            ParentClass.AddBadDeed(CQ_NewOakValeIntroScript::BD_VIOLENCE);
            ParentClass.TalkingToWoman = false;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            ParentClass.TalkingToWoman = true;
            seh_me.ClearAllActions();
            seh_me.ClearCommands();
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.EntitySetFacingAngleTowardsThing(AffairMan, Game.GetHero(), false);
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game.GetHero(), "TEXT_QST_048_AFFAIRWOMAN_BUSY", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            Game.EntitySetFacingAngleTowardsThing(AffairMan, Me, false);
            ParentClass.TalkingToWoman = false;
        }
        if (ParentClass.ReceiveKiss && !seh_me.IsPerformingScriptTask()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            seh_me.PlayAnimation("RECEIVE_KISS", false, true, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            ParentClass.ReceiveKiss = false;
        }
        if (ParentClass.ReceiveHug && !seh_me.IsPerformingScriptTask()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            seh_me.PlayAnimation("RECEIVE_HUG", false, true, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            ParentClass.ReceiveHug = false;
        }
        if (IsDistanceBetweenThingsUnder(Me, AffairWife, 5.0f)) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptThing RunOffPos = Game.GetThingWithScriptName("AffairWomanRunOffPoint");
            Game.EntitySetAsUseMovementInActions(Me, true);
            Game.SetIsPushableByHero(Me, true);
            {
                float local_range = 0.0f;
                C3DVector local_position = RunOffPos.GetPos();
                EScriptEntityMoveType local_movetype = ENTITY_MOVE_RUN;
                while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (seh_me.IsValid()) seh_me.Release();
            while (Game.IsCameraPosOnScreen(Me.GetPos())) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.RemoveThing(Me, false, true);
            return;
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman& other) { return new NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman(other); }
}
