#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "unit.cpp"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingPhysical.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CSuspendableProcessMicrothread.h"

enum EAIActionReturn { AI_ACTION_STOPPING = 1, AI_ACTION_DONE = 2, AI_ACTION_ABORTED = 3, AI_ACTION_RUNNING = 4 };

class CAIStateGroup_KrakenAttack : public CAIStateGroupBase {   // RTTI : CAIStateGroupBase
protected:
    virtual void Update();
};

void CAIStateGroup_KrakenAttack::Update()
{
    CThingAICreature& creature = GetCreature();
    CTCKraken* kraken;
    creature.GetTC(&kraken);
    creature.SetAsImmuneToAttack(true);
    static bool s_DebugRegistered = false;               // 0x013BB68E
    static bool s_DebugSkipPhase = false;                // 0x013BB68D
    if (!s_DebugRegistered)
        s_DebugRegistered = true;
    while (!kraken->IsTriggered()) {
        if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
            Terminate();
            return;
        }
        if (s_DebugSkipPhase) {
            CTCBoss* boss;
            GetCreature().GetTC(&boss);
            boss->SetNextBossPhase(1, false);
            s_DebugSkipPhase = false;
            break;
        }
    }
    long attacksLeft = kraken->GetKrakenDef().LowStrikesBeforeHigh;
    long phase = 0;
    long startFrame = 0;
    float startHealth = 0.0f;
    bool first = true;
    for (;;) {
        switch (phase) {
        case 0:
            if (kraken->HaveAllTentaclesBeenHit()) {
                long end = GetWorld().GetFrame() + (long)(CMainGameComponent::GetConstantFPS() * kraken->GetKrakenDef().HeadRiseDelay);
                while (GetWorld().GetFrame() < end && !IsStopping())
                    reinterpret_cast<CSuspendableProcessMicrothread*>(PBrain)->SuspendSuspendableProcess();   // RTTI CAIBrain : CSuspendableProcessMicrothread@0 (slot 2)
                CThing* target = kraken->GetPTarget();
                if (target && !target->IsDead()) {
                    if (AIAction_PerformActionAndWait(CCreatureAction_KrakenRiseUp(GetCreature(), *kraken->GetPTarget()), false) != AI_ACTION_DONE) {
                        Terminate();
                        return;
                    }
                }
                phase = 2;
                kraken->StartHeadAttackPhase();
                kraken->SetHeadTracking(true);
                startFrame = CWorld::GetFrame();
                startHealth = GetCreature().GetHealth();
            } else {
                AIAction_DoNothing();
            }
            break;
        case 1:
            if (GetCreature().GetHealth() < startHealth
                || CWorld::GetFrame() - startFrame > (long)(CMainGameComponent::GetConstantFPS() * kraken->GetKrakenDef().HeadIdleTime)) {
                phase = 2;
                break;
            }
            if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            break;
        case 2:
            if (kraken->HeadReadyToStrike()) {
                if (!first && attacksLeft <= 0) {
                    if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenRoarInto(GetCreature()), false) == AI_ACTION_STOPPING) {
                        Terminate();
                        return;
                    }
                    if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenHighAttackInto(GetCreature(), *kraken->GetPTarget()), false) == AI_ACTION_STOPPING) {
                        Terminate();
                        return;
                    }
                    attacksLeft = kraken->GetKrakenDef().LowStrikesBeforeHigh;
                    startFrame = CWorld::GetFrame();
                    phase = 1;
                    startHealth = GetCreature().GetHealth();
                } else {
                    if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenLowPoseInto(GetCreature(), *kraken->GetPTarget()), false) == AI_ACTION_STOPPING) {
                        Terminate();
                        return;
                    }
                    if (kraken->GetHeadHasBeenHit()) {
                        attacksLeft = 0;
                        kraken->SetHeadHasBeenHit(false);
                    } else {
                        startFrame = CWorld::GetFrame();
                        phase = 1;
                        startHealth = GetCreature().GetHealth();
                        --attacksLeft;
                    }
                }
                break;
            }
            if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            break;
        case 3:
            if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            break;
        }
        if (kraken->ShouldReturnHeadToWater()) {
            if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenReturnToWater(GetCreature()), false) == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            first = false;
            phase = 0;
            attacksLeft = 0;
        }
    }
}