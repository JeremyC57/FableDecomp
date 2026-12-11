// Leaf: ?Main@CHTG_Prisoner@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// 00D71B30, 1453 bytes. Original FableWin Main+0x5CB calls CScriptThing::GetName.
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() {}
inline const CCharString& CScriptThing::GetName() const {
    if (PImp.IsNull()) return NullString;
    return PImp->GetName();
}
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CIsThingAlive.h"
using NScript::CIsThingAlive;
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_PASS32
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
void NScript::CQ_HangingTreeGoodScript::CHTG_Prisoner::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase prisoner;
    if (prisoner.IsValid())
        prisoner.Release();
    while (!Game.StartScriptingEntity(Me, prisoner, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing exitPoint;
    Game.EntitySetAsHavingBoundHands(Me, true);
    Game.SetIsThingForcePushable(Me, false);
    while (!ParentClass.PartySuccessfullySetUp) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (ParentClass.HTG_State != 7) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (ParentClass.HTG_State == 2) {
            if (IsActiveThreadTerminating())
                return;
            prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
            while (ParentClass.HTG_State == 2) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        } else if (ParentClass.HTG_State == 5) {
            if (IsActiveThreadTerminating())
                return;
            exitPoint = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
            GuardsCalledAfterMe = false;
            prisoner.ClearCommands();
            if (exitPoint.IsAlive() && exitPoint.GetName() != "NoQuestRoute") {
                if (IsActiveThreadTerminating())
                    return;
                while (ParentClass.HTG_State == 5) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                    if (!GuardsCalledAfterMe && !ReturningToParty
                        && IsDistanceBetweenThingsOver(Me, ParentClass.Leader, 12.0f)) {
                        long conversation = Game.AddNewConversation(ParentClass.Leader, false, false);
                        Game.AddPersonToConversation(conversation, Game.GetHero());
                        Game.AddLineToConversation(conversation, "TEXT_QST_030_GUARD_PRISONER_ESCAPING", false, ParentClass.Leader, Game.GetHero());
                        GuardsCalledAfterMe = true;
                    } else if (!prisoner.IsPerformingScriptTask()) {
                        prisoner.MoveToPosition(exitPoint.GetPos(), 0.0f, (EScriptEntityMoveType)0, false, true);
                        ParentClass.PrisonerEscaping = true;
                        ReturningToParty = false;
                    } else if (IsDistanceBetweenThingsUnder(Me, exitPoint, 1.5f)) {
                        FadeOutAndKillEntity(Me, 0.5f, true, true);
                        ParentClass.BanditsFlee = true;
                        Game.Pause(10.0f);
                        ParentClass.ReasonForFailing = "TEXT_QST_030_FAILURE_PRISONER_ESCAPED";
                        ParentClass.MissionFailed = true;
                    } else {
                        bool closeToHero = IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 3.0f);
                        if (closeToHero && !ReturningToParty) {
                            prisoner.ClearCommands();
                            prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
                            if (GuardsCalledAfterMe) {
                                long conversation = Game.AddNewConversation(Me, false, false);
                                Game.AddLineToConversation(conversation, "TEXT_QST_030_PRISONER_RETURNING", false, Me, Game.GetHero());
                                GuardsCalledAfterMe = false;
                            }
                            ReturningToParty = true;
                            ParentClass.PrisonerEscaping = false;
                        } else if (ReturningToParty && IsDistanceBetweenThingsOver(Me, Game.GetHero(), 4.0f)) {
                            prisoner.ClearCommands();
                            ReturningToParty = false;
                        }
                    }
                }
                if (IsActiveThreadTerminating())
                    return;
                prisoner.ClearCommands();
            }
        } else {
            if (IsActiveThreadTerminating())
                return;
            prisoner.ClearCommands();
            while (ParentClass.HTG_State != 2 && ParentClass.HTG_State != 7) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
    }
    if (IsActiveThreadTerminating())
        return;
    prisoner.ClearCommands();
    if (prisoner.IsValid())
        prisoner.Release();
    for (;;) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
}