#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_CLASS
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_DTOR_CALLED
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTHINGAICREATURE_ISAISUSPENDED
#include "engine/fable_ai_action_enums.h"
#include "unit.cpp"
#include "engine/CTCStealth.h"
#include "engine/CTCCarrying.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureAction_SummonerSheatheWeapon.h"
#include "engine/CCreatureAction_SummonerLightningOrbInto.h"

static inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CAIStateGroup_SummonerLightningAttack::Update()
{
    if (IsTargetAlive(PTarget) && !GetCreature().IsAISuspended()) {
        CTCStealth* stealth;
        if (PTarget->GetTC(&stealth))
            stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_RANGED_COMBAT);
        const CTCCarrying* carrying;
        if (GetCreature().PeekTC(&carrying)) {
            for (;;) {
                CThing* weapon = carrying->GetThingInPrimarySlot();
                if (!weapon)
                    break;
                if (weapon->IsDead())
                    continue;
                EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerSheatheWeapon(GetCreature()), false);
                if (result != AI_ACTION_TERMINATE_PROCESS)
                    continue;
                Terminate();
                return;
            }
        }
        if (IsTargetAlive(PTarget)) {
            if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PTarget, 1, 0.013888889f) != AI_ACTION_TERMINATE_PROCESS) {
                if (IS_THING_ALIVE(PTarget)) {
                    CThingAICreature& creature = GetCreature();
                    EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerLightningOrbInto(creature, *PTarget), false);
                    if (result == AI_ACTION_TERMINATE_PROCESS) {
                        Terminate();
                        return;
                    }
                }
                while (GetCreature().IsPerformingAnyAction()) {
                    if (AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS) {
                        Terminate();
                        return;
                    }
                }
                EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerLightningIdle(GetCreature()), false);
                if (result != AI_ACTION_TERMINATE_PROCESS) {
                    float delay = PDef->LightningSecondsToWaitBeforeReuse;
                    CWorld* world = &GetWorld();
                    long fps = CMainGameComponent::GetConstantFPS();
                    NextFrameForPreemptiveUse = (long)((float)world->GetFrame() + (float)fps * delay);
                }
            }
        }
    }
    Terminate();
}
