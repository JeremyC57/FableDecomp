#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKPCURRENTACTION_GET
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#include "engine/fable_ai_action_enums.h"
#include "unit.cpp"
#include "engine/CTCPhysicsBase.h"
#include "engine/C2DVector.h"
#include "engine/CTCStealth.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"

static inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CAIStateGroup_SummonerCharge::Update()
{
    if (!IsTargetAlive(PTarget)) {
        Terminate();
        return;
    }
    CTCStealth* stealth;
    if (PTarget->GetTC(&stealth))
        stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_COMBAT);
    if (!GetCreature().SetCurrentAction(CCreatureAction_SummonerCharge(GetCreature(), *PTarget))) {
        Terminate();
        return;
    }
    CWorld* world = &GetWorld();
    long fps = CMainGameComponent::GetConstantFPS();
    const CSummonerDef* def = PDef.Get();
    NextFrameToCharge = (long)((float)world->GetFrame() + (float)fps * def->ChargeSecondsToWaitBeforeReuse);
    bool reached = false;
    bool done = false;
    long actionID = GetCreature().PeekPCurrentAction()->GetActionID();
    do {
        float reach = GetCreature().GetPhysicsTC()->Radius + PDef->ChargeRangeAttackInterrupt;
        const CCreatureActionBase* action = GetCreature().PeekPCurrentAction();
        if (IsTargetAlive(PTarget)) {
            if (action == 0 || action->IsFinished()) {
                reached = true;
                done = true;
            } else if (action->GetActionID() != actionID) {
                done = true;
            } else {
                CThingAICreature& creature = GetCreature();
                const CThing* target = PTarget.Get();
                const C3DVector& from = creature.GetPos();
                const C3DVector& to = target->GetPos();
                float distanceSquared = C2DVector(to.X - from.X, to.Y - from.Y).GetSquaredMagnitude();
                if (distanceSquared < reach * reach) {
                    reached = true;
                    done = true;
                }
            }
        } else {
            done = true;
        }
        if (AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS) {
            Terminate();
            return;
        }
    } while (!done);
    if (reached) {
        if (GetCreature().IsPerformingAnyAction())
            GetCreature().FinishCurrentAction();
        if (IS_THING_ALIVE(PTarget))
            AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerChargeSuccess(GetCreature(), *PTarget), true);
        else
            AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerChargeSuccess(GetCreature()), true);
    }
    Terminate();
}
