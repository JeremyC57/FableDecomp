// NScript::CV_BanditTollScript::CBlockingBandit::Main() -- bandit-toll blocking bandit: register the alive filter, take Me under scripted control, look up M_BanditEscapePoint, then every frame: once the bandits flee, walk Me back to the escape point and fade it out; when the bandits are angered and Me is alive and aware of the hero, join FACTION_BANDITS and follow the hero; once the toll is paid, walk Me (once) back to M_BanditCampCentrePos and release it
// Inline-budget: #pragma inline_depth(0) -- two `return`s (the waits for a script task). Fable.exe calls the implicit ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 at every exit; the class table
//   needs the body in sight (??_G 0x007E7520, 87 bytes, has it expanded). Without the pragma Main expands the call there (1625 v 1413 bytes).
// Leaf: ?Main@CBlockingBandit@CV_BanditTollScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E49980, length 1424 bytes, plain `ret`.
// Callees: CIsThingAlive filter (vtable 0x012C32F0, out-of-line dtor 0x00E241B0), the scripted-thing handle (vtable
//   0x0127094C) IsValid 0x00CD23B9 / Release 0x00CD2770 / MoveToPosition 0x007E72F0 / FollowThing 0x007E7320 /
//   IsPerformingScriptTask 0x007E7450 / GetScriptThing 0x007E7490 / dtor 0x007E74D0, IsDistanceFromThingToPositionOver
//   0x00CBE45C and FadeOutAndKillEntity 0x00CBE716 (`__fastcall`). CGameScriptInterface slots 7, 8, 70, 72
//   GetThingWithScriptName, 601 EntitySetInFaction, 636 IsThingAwareOfOtherThingInAnyWay; CScriptThing slot 75 IsAlive.
// Literals: "M_BanditEscapePoint" 0x012E4DA4, "M_BanditCampCentrePos" 0x012E4DF0, "FACTION_BANDITS" 0x0125FE68.
// Layout: Ego_r.pdb CBlockingBandit (28 bytes): entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CV_BanditTollScript, retail = PDB - 0x14: BanditsAngered +0x48, TollPaid +0x49, BanditsFlee +0x4f), PMasterData
//   +0x18. pGlobalScriptDef: the toll bandit's close-to-exit distance +0x43c and fade time +0x440 (PDB +0x470/+0x474
//   TollBanditCloseToExit / TollBanditTimeToFade; the retail def is 0x34 smaller ahead of them, as in the landed
//   CSafeTrader::Main 0x00E4A280).
// Naming wave 35: identity reg 00e47c21 "BlockingBandit" in 00e479b0; Alloc 00e49850; vtable 012e4edc slot 1; PDB ?Main@CBlockingBandit@CV_BanditTollScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBlockingBandit::Main (wave3/labels_alloc.tsv); PDB ?Main@CBlockingBandit@CV_BanditTollScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBlockingBandit@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CV_BanditTollScript moved into NScript); same bytes.
// Model: the local classes are replaced by the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CV_BanditTollScript.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27  // declares IsDistanceFromThingToPositionOver 0x00CBE45C
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }   // text of 0x004AA980
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }

void NScript::CV_BanditTollScript::CBlockingBandit::Main()
{
    {
        NScript::CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    bool returnedToCamp = false;
    CScriptThing escapePoint = Game->GetThingWithScriptName("M_BanditEscapePoint");
    while (!IsActiveThreadTerminating()) {
        if (ParentClass.BanditsFlee) {
            if (IsActiveThreadTerminating())
                return;
            if (scripted.IsValid())
                scripted.Release();
            while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)4)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            float closeToExit = pGlobalScriptDef->TollBanditCloseToExit;
            C3DVector exitPos = escapePoint.GetPos();
            while (IsDistanceFromThingToPositionOver(scripted.GetScriptThing(), exitPos, closeToExit + 2.0f)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
                scripted.MoveToPosition(exitPos, closeToExit, (EScriptEntityMoveType)1, false, true);
                while (scripted.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            FadeOutAndKillEntity(Me, pGlobalScriptDef->TollBanditTimeToFade, true, true);
        }
        if (ParentClass.BanditsAngered && Me.IsAlive() && Game->IsThingAwareOfOtherThingInAnyWay(Game->GetHero(), Me)) {
            if (IsActiveThreadTerminating())
                return;
            if (scripted.IsValid())
                scripted.Release();
            while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)3)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetInFaction(Me, "FACTION_BANDITS");
            scripted.FollowThing(Game->GetHero(), 1.0f, true);
        }
        if (ParentClass.TollPaid && !returnedToCamp) {
            if (IsActiveThreadTerminating())
                return;
            CScriptThing campCentre = Game->GetThingWithScriptName("M_BanditCampCentrePos");
            C3DVector campPos = campCentre.GetPos();
            while (IsDistanceFromThingToPositionOver(scripted.GetScriptThing(), campPos, 4.0f)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
                scripted.MoveToPosition(campPos, 2.0f, (EScriptEntityMoveType)0, false, true);
                while (scripted.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            scripted.Release();
            returnedToCamp = true;
        }
        Game->NewScriptFrame();
    }
}
