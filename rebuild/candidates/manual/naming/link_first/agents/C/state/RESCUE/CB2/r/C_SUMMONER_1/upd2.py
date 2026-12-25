K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SUMMONER_1/'
D='''CTCPHYSICSBASE CTCPHYSICSBASE_RADIUS_ACCESS CTHINGCREATUREBASE_FINISHACTION CTHINGCREATUREBASE_ACTIONQUERY CTHINGCREATUREBASE_ANIMATION CTHINGCREATUREBASE_PEEKPCURRENTACTION_GET CCREATUREACTIONBASE_SETCURRENTACTION CCREATUREACTIONBASE_GETACTIONID IS_THING_ALIVE IS_THING_ALIVE_NOINLINE CINTELLIGENTPOINTER_COMPARE_ITEM_NE CWORLD CMAINGAMECOMPONENT CTCSTEALTH CTCSTEALTH_STATTYPE CTHING_GETTC_EXPANDED NSTEALTH_EDANGERSTATUS C2DVECTOR C2DVECTOR_GFGET2DDISTANCESQUARED'''.split()
head=''.join('#define FABLE_RETAIL_%s\n'%d for d in D)+'#include "engine/fable_ai_action_enums.h"\n#include "unit.cpp"\n'+''.join('#include "engine/%s.h"\n'%x for x in 'CTCPhysicsBase C2DVector CTCStealth CWorld CMainGameComponent ThingAlive'.split())+''
b=r'''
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
'''
open(K+'u/upd2.cpp','w').write(head+b)
