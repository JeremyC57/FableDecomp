// NScript::CQ_AmbushTradersScript::CAT_Sentry::Main() -- Arena sentry: find "AT_ConvoySpy"; each frame until the thread ends: when the phase ends take scripted control, walk to the nearest REGION_EXIT_POINT and fade out; once alerted (flag) or seen by the hero, attack (state group 0, the hero as best target unless the spy is fleeing), make the hero follow it and idle; when the spy comes within the def's range scare it; on the first frame the spy is scared, turn on the spy and the hero and ally the spy with every live guard
// Leaf: ?Main@CAT_Sentry@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F045E0, 1520 bytes; entity-script vtable slot 1 (Main).
// Callees: ~CScriptThing 0x004AA840, ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, IsActiveThreadTerminating
//   0x00F35B30, CBaseObject ctor 0x0099A380 / dtor 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release
//   0x00CD2770 / MoveToPosition 0x007E72F0 / dtor 0x007E74D0, CCharString 0x0099EBF0 / 0x0099EAE0,
//   IsDistanceBetweenThingsUnder 0x00CBE2FF, FadeOutAndKillEntity 0x00CBE716; GameCalls slots 7, 8, 70, 72, 81, 451,
//   480 SetEntityAsRegionFollowing, 496 EntitySetAsScared, 597, 599, 632 CanThingBe_Seen_ByOtherThing, 784.
// Data: "AT_ConvoySpy" 0x012F7CE8, "REGION_EXIT_POINT" 0x012CA510, zero vector 0x0143E8E0, script def 0x0143E90C.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18, Attacked +0x1c.
// Shape: the frame loop is `for (;;) { if (IsActiveThreadTerminating()) return; ... }` -- the first three exits expand the
//   locals' (implicit handle / __forceinline CScriptThing) destructors inline and share one tail; later exits sit under
//   in-body inline_depth(0). A `while (!IsActiveThreadTerminating())` loop places the shared tail at the first exit.
// Naming wave 35: identity reg 00f028a7 "AT_Sentry" in 00f024c0; Alloc 00f04510; vtable 012f7e30 slot 1; PDB ?Main@CAT_Sentry@CQ_AmbushTradersScript@NScript@@; refs=1; was under-qualified CAT_Sentry::Main (wave3/labels_alloc.tsv); PDB ?Main@CAT_Sentry@CQ_AmbushTradersScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CAT_Sentry@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_SENTRY_CLASS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/fable_script_def_global.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
void FABLE_FASTCALL FadeOutAndKillEntity(const CScriptThing& thing, float seconds, bool killAfterFade, bool killPersistent);   // 0x00CBE716

void NScript::CQ_AmbushTradersScript::CAT_Sentry::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    CScriptThing spy = Game.GetThingWithScriptName("AT_ConvoySpy");
    while (true) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (ParentClass.QuestFailed || ParentClass.QuestFinished) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptThing exitPoint = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
            if (exitPoint.IsAlive()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (seh_me.IsValid()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    seh_me.MoveToPosition(exitPoint.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
                }
                while (!IsDistanceBetweenThingsUnder(Me, exitPoint, 2.0f)) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                FadeOutAndKillEntity(Me, 1.0f, true, true);
            }
        }
        if (ParentClass.SentryAttackedByHero || Game.CanThingBe_Seen_ByOtherThing(Game.GetHero(), Me)) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.SetScriptingStateGroup(Me, (EScriptingStateGroups)0);
            if (!ParentClass.SpySeenBySentry) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
            }
            Game.SetEntityAsRegionFollowing(Game.GetHero(), Me, true);
            if (seh_me.IsValid()) seh_me.Release();
            while (true) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
        }
        if (IsDistanceBetweenThingsUnder(Me, spy, pGlobalScriptDef->AmbushTradersSpySentryProximity) && !ParentClass.SpySeenBySentry) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            ParentClass.SpySeenBySentry = true;
            Game.EntitySetAsScared(spy, true);
        }
        if (!SentrySeenSpy && ParentClass.SpySeenBySentry) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.EntitySetThingAsEnemyOfThing(Me, spy);
            Game.EntitySetThingAsEnemyOfThing(spy, Me);
            Game.EntitySetThingAsEnemyOfThing(Me, Game.GetHero());
            Game.EntitySetThingAsEnemyOfThing(Game.GetHero(), Me);
            Game.GiveThingBestEnemyTarget(Me, spy);
            for (unsigned long i = 0; i < ParentClass.AllBandits.size(); ++i) {
                if (ParentClass.AllBandits[i].IsAlive()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    Game.EntitySetThingAsAllyOfThing(spy, ParentClass.AllBandits[i]);
                    Game.EntitySetThingAsAllyOfThing(ParentClass.AllBandits[i], spy);
                }
            }
            SentrySeenSpy = true;
        }
        Game.NewScriptFrame();
    }
}
