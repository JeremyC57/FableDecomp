// NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Main() -- the Break Siege guard holding the bandit leader: take scripted control, heal fully, make Me unkillable and the bandit leader's ally, then until the leader is freed or the end cutscene is done answer a talk ("_STAY_BACK"), a hit (plain, or any special ability but 14: "_ON_HIT" and ally with the hero) and a "follow" expression ("_WONT_FOLLOW") with a TEXT_QST_018_<data> conversation line; then make Me killable, release him and remove him once the end cutscene is done
// Leaf: ?Main@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D1E3E0, 1584 bytes, plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, RegisterFilter 0x00F35B10, IsActiveThreadTerminating 0x00F35B30,
//   CBaseIntelligentPointer ctor 0x0099A380, scripted-thing handle IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0,
//   CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / dtor 0x0099EAE0, operator+ 0x0099F690 / 0x0099F600, the CBasicString
//   compare 0x00411570 (__fastcall); GameCalls slots 7, 8, 70, 72, 108, 264, 265, 364-366, 475, 517, 526, 599; CScriptThing slots 3,
//   21, 27, 29 MsgExpressionPerformedTo, 41, 42.
// Layout: Ego_r.pdb CGuardHoldingBandit (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_BreakSiegeScript,
//   retail = PDB - 0x14: BanditLeaderFree +0x4c, EndCutsceneDone +0x54), PMasterData +0x18. CCharString == as the landed
//   CQ_REscortTraderScript::WatchForExpressionFollow 0x00E1FCF0.
// Naming wave 35: identity reg 00d1d42a "GuardHoldingBandit" in 00d1d100; Alloc 00d1e230; vtable 012caf54 slot 1; PDB ?Main@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGuardHoldingBandit::Main (wave3/labels_alloc.tsv); PDB ?Main@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGuardHoldingBandit@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_BreakSiegeScript moved into NScript); same bytes.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EHeroAbility.h"
#include "engine/CQ_BreakSiegeScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingConscious.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

void NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Main()
{
    {
        CIsThingConscious filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase guard;
    if (guard.IsValid())
        guard.Release();
    while (!Game->StartScriptingEntity(Me, guard, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->ModifyThingHealth(Me, 1.0f - Game->GetHealth(Me), false);
    Game->EntitySetAsKillable(Me, false, false);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    CCharString expression;
    CScriptThing bandit = Game->GetThingWithScriptName("ImprisonedBanditLeader");
    Game->EntitySetThingAsAllyOfThing(Me, bandit);
    Game->EntitySetThingAsAllyOfThing(bandit, Me);
    while (!ParentClass.BanditLeaderFree && !ParentClass.EndCutsceneDone) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, "TEXT_QST_018_" + Me.GetDataString() + "_STAY_BACK", false, Me, Game->GetHero());
        }
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, "TEXT_QST_018_" + Me.GetDataString() + "_ON_HIT", false, Me, Game->GetHero());
            Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
            Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
        }
        if (Me.MsgExpressionPerformedTo(expression)) {
            if (IsActiveThreadTerminating())
                return;
            if (expression == "EXPRESSION_FOLLOW") {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                long conversation = Game->AddNewConversation(Me, false, false);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddLineToConversation(conversation, "TEXT_QST_018_" + Me.GetDataString() + "_WONT_FOLLOW", false, Me, Game->GetHero());
            }
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetAsKillable(Me, false, true);
    if (guard.IsValid())
        guard.Release();
    while (!ParentClass.EndCutsceneDone) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveThing(Me, false, true);
}
